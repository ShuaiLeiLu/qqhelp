# Forced OpenSSH command on the Windows Docker Desktop host for QQ Helper.
# Receives GHCR credentials on stdin, pulls the release image, and deploys it
# as the standalone container "qqhelp" (no Compose project grouping/prefix).
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'

if ($env:USERNAME -ine 'coco') { throw 'Unexpected deployment account.' }
$command = $env:SSH_ORIGINAL_COMMAND
if ($command -cmatch '^deploy ([0-9a-f]{40})\z') {
    $revision = $Matches[1]
    $image = "qqhelper:$revision"
} else {
    throw 'Expected deploy followed by a full Git revision.'
}

$base = Join-Path $env:USERPROFILE 'zhisuan-services\apps\qqhelp'
$deployDir = Join-Path $base 'deploy'
$stateFile = Join-Path $deployDir 'current-release'
$authMarker = Join-Path $deployDir 'web-auth-required'
$deployEnv = Join-Path $deployDir '.env'
$containerName = 'qqhelp'
$backupName = 'qqhelp.before-deploy'
$volumeName = 'zhisuan_qqhelp_data'
$networkName = 'zhisuan-local'
$healthUrl = 'http://127.0.0.1:18080/api/health'

function Invoke-Docker {
    & docker.exe @args
    if ($LASTEXITCODE -ne 0) { throw "Docker command failed ($LASTEXITCODE)." }
}

function Get-DockerOutput {
    $output = & docker.exe @args
    if ($LASTEXITCODE -ne 0) { throw "Docker command failed ($LASTEXITCODE)." }
    return (($output | Out-String).Trim())
}

function Get-Container([string]$name) {
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        $raw = & docker.exe container inspect $name 2>$null
        $code = $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $previous
    }
    if ($code -ne 0 -or -not $raw) { return $null }
    return @(($raw | Out-String) | ConvertFrom-Json)[0]
}

function Get-Image([string]$ref) {
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        $raw = & docker.exe image inspect $ref 2>$null
        $code = $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $previous
    }
    if ($code -ne 0 -or -not $raw) { return $null }
    return @(($raw | Out-String) | ConvertFrom-Json)[0]
}

function Test-WebAuthImage([string]$sha) {
    $detail = Get-Image "qqhelper:$sha"
    if (-not $detail -or -not $detail.Config.Labels) { return $false }
    return ($detail.Config.Labels.'io.qqhelp.web-auth' -ceq '1')
}

function Wait-Healthy {
    for ($attempt = 0; $attempt -lt 60; $attempt++) {
        $state = Get-Container $containerName
        if (-not $state) {
            throw 'Container disappeared during the health check.'
        }
        if (-not $state.State.Running) {
            throw "Container did not stay running ($($state.State.Status))."
        }
        try {
            $health = Invoke-RestMethod -Uri $healthUrl -TimeoutSec 2
            if ($health.ok -eq $true) { return }
        } catch {}
        Start-Sleep -Seconds 1
    }
    throw 'The release failed its health check.'
}

$lock = [IO.File]::Open((Join-Path $deployDir 'deploy.lock'), 'OpenOrCreate', 'Write', 'None')
try {
    $registryUser = [Console]::ReadLine()
    $registryToken = [Console]::ReadLine()
    if ($registryUser -cnotmatch '^[a-zA-Z0-9_\[\]-]{1,80}\z' -or
        $registryToken -cnotmatch '^[!-~]{20,512}\z') {
        throw 'Expected GitHub Container Registry credentials on stdin.'
    }

    $reference = "ghcr.io/shuaileilu/qqhelp:$revision"
    $endpoint = Get-DockerOutput context inspect --format '{{.Endpoints.docker.Host}}'
    $directory = Join-Path $env:TEMP ('qqhelp-docker-' + [guid]::NewGuid().ToString('N'))
    [IO.Directory]::CreateDirectory($directory) | Out-Null
    try {
        $auth = [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes("${registryUser}:$registryToken"))
        $configJson = @{ auths = @{'ghcr.io' = @{ auth = $auth } } } | ConvertTo-Json -Depth 4
        [IO.File]::WriteAllText((Join-Path $directory 'config.json'), $configJson)
        $null = Invoke-Docker --config $directory --host $endpoint image pull $reference
    } finally {
        Remove-Item -LiteralPath $directory -Recurse -Force -ErrorAction SilentlyContinue
    }

    $imageInfo = Get-Image $reference
    $revisionLabel = $null
    if ($imageInfo -and $imageInfo.Config.Labels) {
        $revisionLabel = $imageInfo.Config.Labels.'org.opencontainers.image.revision'
    }
    if ($revisionLabel -cne $revision) {
        throw 'Registry image label does not match the requested Git revision.'
    }
    $null = Invoke-Docker image tag $reference $image

    $existing = Get-Container $containerName
    $previousRevision = $null
    if ($existing) {
        $previousRevision = $existing.Config.Labels.'org.opencontainers.image.revision'
        if (-not $previousRevision -and $existing.Config.Image -cmatch '^qqhelper:([0-9a-f]{40})\z') {
            $previousRevision = $Matches[1]
        }
        if ($previousRevision -cnotmatch '^[0-9a-f]{40}\z') {
            $previousRevision = $null
        }
    }

    $previousSupportsAuth = $false
    if ($previousRevision) {
        $previousSupportsAuth = Test-WebAuthImage $previousRevision
    }
    $releaseSupportsAuth = Test-WebAuthImage $revision

    # Once an authentication-aware release can access the volume, older images may expose migrated data.
    if (-not $releaseSupportsAuth -and ((Test-Path -LiteralPath $authMarker) -or $previousSupportsAuth)) {
        throw 'Release does not support Web authentication.'
    }
    if ($releaseSupportsAuth -or $previousSupportsAuth) {
        if (-not (Test-Path -LiteralPath $authMarker)) {
            New-Item -ItemType File -Path $authMarker | Out-Null
        }
    }

    if ($existing -and $previousRevision -ceq $revision) {
        Wait-Healthy
        Write-Output "qqhelper:$revision is healthy."
        exit 0
    }

    $backupPattern = '^/' + [regex]::Escape($backupName) + '$'
    $backups = Get-DockerOutput container ls --all --quiet --filter "name=$backupPattern"
    if ($backups) {
        throw 'There is a backup container from an earlier deployment.'
    }

    $envArgs = @()
    $tempEnv = $null
    if (Test-Path -LiteralPath $deployEnv -PathType Leaf) {
        $envArgs = @('--env-file', $deployEnv)
    } elseif ($existing -and $existing.Config.Env) {
        $lines = @()
        foreach ($entry in @($existing.Config.Env)) {
            if ($entry -cmatch '^(QQHELP_[A-Z0-9_]+)=(.*)$') {
                $lines += $entry
            }
        }
        if ($lines.Count -gt 0) {
            $tempEnv = Join-Path $env:TEMP ('qqhelp-env-' + [guid]::NewGuid().ToString('N'))
            [IO.File]::WriteAllLines($tempEnv, [string[]]$lines)
            $envArgs = @('--env-file', $tempEnv)
        }
    }

    $createArgs = @(
        'create', '--pull', 'never', '--name', $containerName, '--restart', 'unless-stopped',
        '--publish', '127.0.0.1:18080:8080',
        '--mount', "type=volume,source=$volumeName,target=/data",
        '--network', $networkName,
        '--cap-drop', 'ALL', '--security-opt', 'no-new-privileges:true',
        '--log-driver', 'json-file', '--log-opt', 'max-file=3', '--log-opt', 'max-size=10m'
    )
    if ($envArgs.Count -gt 0) {
        $createArgs += $envArgs
    }
    $createArgs += $image

    $created = $null
    try {
        if ($existing) {
            $null = Invoke-Docker stop $existing.Id
            $null = Invoke-Docker rename $existing.Id $backupName
        }
        try {
            $created = Get-DockerOutput create @createArgs
        } finally {
            if ($tempEnv) {
                Remove-Item -LiteralPath $tempEnv -Force -ErrorAction SilentlyContinue
            }
        }
        $null = Invoke-Docker start $created
        Wait-Healthy
    } catch {
        $failure = $_
        $rolledBack = $false
        if ($created) {
            $previous = $ErrorActionPreference
            $ErrorActionPreference = 'Continue'
            try {
                & docker.exe rm --force $created 2>$null | Out-Null
            } finally {
                $ErrorActionPreference = $previous
            }
        }
        if ($existing) {
            try {
                $null = Invoke-Docker rename $existing.Id $containerName
                $null = Invoke-Docker start $existing.Id
                Wait-Healthy
                $rolledBack = $true
            } catch {
                throw "Deployment failed and rollback also failed: $failure; $_"
            }
        }
        if ($rolledBack) {
            throw "Deployment failed and qqhelper:$previousRevision was restored. $failure"
        }
        throw "Deployment failed. $failure"
    }

    if ($existing) {
        $null = Invoke-Docker rm $existing.Id
    }
    [IO.File]::WriteAllText($stateFile, "$revision`n")
    Write-Output "Deployed qqhelper:$revision to $containerName. Health check passed."
} finally {
    $lock.Dispose()
}
