import { execFileSync } from 'node:child_process';
import { copyFileSync, mkdtempSync, rmdirSync, unlinkSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
const desktopCacheQueries = {
    lands: 'SELECT [uId], [LandID], [CropID], [NowHarvestNum], [IsRed], [Status], [OutPut], [NowNum], [KeepNum], [StolenList], [HarvestTime], [UpdateTime] FROM [Lands] ORDER BY [uId], [LandID]',
    // Multiplication returns the OLE date as a double, retaining subseconds and propagating SQL NULL.
    animals: 'SELECT [uId], [sId], [AnimalID], [NowStatus], [NextStatus], [HouseType], '
        + '[HarvestTime] * 1.0 AS [HarvestDay], [UpdateTime] * 1.0 AS [UpdateDay] FROM [Animals] ORDER BY [uId], [sId]',
};
const readJetRows = String.raw `
$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
$format = 'yyyy-MM-ddTHH:mm:ss.fff'
$culture = [Globalization.CultureInfo]::InvariantCulture
$builder = [Data.Odbc.OdbcConnectionStringBuilder]::new()
$builder.Driver = 'Microsoft Access Driver (*.mdb)'
$builder['Dbq'] = $env:QQHELPER_DESKTOP_CACHE_SOURCE
$builder['ReadOnly'] = '1'
$database = [Data.Odbc.OdbcConnection]::new($builder.ConnectionString)
try {
    $database.Open()
    $query = $database.CreateCommand()
    $query.CommandText = $env:QQHELPER_DESKTOP_CACHE_QUERY
    $reader = $query.ExecuteReader()
    try {
        while ($reader.Read()) {
            $row = [ordered]@{}
            for ($index = 0; $index -lt $reader.FieldCount; $index++) {
                $name = $reader.GetName($index)
                $value = $null
                if (!$reader.IsDBNull($index)) {
                    $value = $reader.GetValue($index)
                    if ($name -eq 'HarvestDay' -or $name -eq 'UpdateDay') {
                        $value = [DateTime]::FromOADate($value)
                    }
                    if ($value -is [DateTime]) { $value = $value.ToString($format, $culture) }
                }
                if ($name -eq 'HarvestDay') { $name = 'HarvestTime' }
                elseif ($name -eq 'UpdateDay') { $name = 'UpdateTime' }
                $row[$name] = $value
            }
            [Console]::WriteLine((ConvertTo-Json -InputObject $row -Compress))
        }
    } finally {
        $reader.Dispose()
        $query.Dispose()
    }
} finally {
    $database.Dispose()
}
`;
export function desktopGameTime(value) {
    if (!value)
        return null;
    const epoch = Date.parse(`${value}+08:00`);
    return Number.isFinite(epoch) && epoch > 0 ? Math.floor(epoch / 1000) : null;
}
export function readDesktopRows(path, table) {
    if (process.platform !== 'win32')
        throw new Error('读取 Jet 4.0 数据库需要安装 32 位 Access 驱动的 Windows。');
    const windows = process.env.WINDIR ?? 'C:\\Windows';
    const system = process.arch === 'ia32' ? 'System32' : 'SysWOW64';
    const powershell = join(windows, system, 'WindowsPowerShell', 'v1.0', 'powershell.exe');
    const directory = mkdtempSync(join(tmpdir(), 'qqhelper-cache-'));
    const temporaryDatabase = join(directory, 'Data.mdb');
    try {
        copyFileSync(path, temporaryDatabase);
        const exported = execFileSync(powershell, ['-NoProfile', '-NonInteractive', '-Command', readJetRows], {
            env: { ...process.env, QQHELPER_DESKTOP_CACHE_SOURCE: temporaryDatabase, QQHELPER_DESKTOP_CACHE_QUERY: desktopCacheQueries[table] },
            encoding: 'utf8', maxBuffer: 128 * 1024 * 1024, timeout: 120_000, windowsHide: true,
        });
        return exported.trim().split(/\r?\n/).filter(Boolean).map(line => JSON.parse(line));
    }
    finally {
        try {
            unlinkSync(temporaryDatabase);
        }
        catch (error) {
            if (error.code !== 'ENOENT')
                throw error;
        }
        rmdirSync(directory);
    }
}
