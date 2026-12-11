// rea decompile_all
// name: FUN_006e9c00
// address: 0x6e9c00
// body: available
// range: 0x6e9c00-0x6e9da5 inclusive
// range: 0x6e9db0-0x6e9deb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9c58 (push 0x6e9dec followed by fs-segment stack chaining); handler 0x6e9dec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9c66 (push 0x6e9da6 followed by fs-segment stack chaining); handler 0x6e9da6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e9c00(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  LPCSTR pCVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  DWORD DVar5;
  undefined4 uStack_19c;
  undefined1 *puStack_198;
  undefined1 *puStack_194;
  undefined4 local_190;
  undefined1 *puStack_18c;
  undefined1 *puStack_188;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined1 local_164 [8];
  uint local_15c;
  undefined4 local_158;
  undefined4 local_c;
  undefined4 local_8;
  
  local_178 = 0;
  local_174 = 0;
  local_170 = 0;
  local_16c = 0;
  local_168 = 0;
  local_c = 0;
  puStack_188 = (undefined1 *)0x6e9c3c;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_188 = (undefined1 *)0x6e9c4d;
  FUN_00405e38(local_164,PTR_DAT_0040ba18);
  puStack_18c = &LAB_006e9dec;
  local_190 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_190;
  uVar4 = 1;
  puStack_198 = &LAB_006e9da6;
  uStack_19c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_19c;
  puStack_194 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_188 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040dac8(local_8,&local_168);
  FUN_004056e8(local_168,local_8);
  if ((bool)uVar4) {
    DVar5 = 0x80;
    FUN_0040dac8(local_8,&local_16c);
    pCVar2 = (LPCSTR)FUN_0040579c(local_16c);
    SetFileAttributesA(pCVar2,DVar5);
  }
  FUN_004055e8(&local_170,local_8,&DAT_006e9e04);
  iVar3 = FUN_0040d974(local_170,0x3f,local_164);
  if (iVar3 == 0) {
    do {
      uVar4 = 1;
      FUN_0040ca88(local_158,&local_c);
      FUN_004056e8(local_c,&DAT_006e9e10);
      if (!(bool)uVar4) {
        FUN_004056e8(local_c,&DAT_006e9e1c);
        if (!(bool)uVar4) {
          FUN_0040dac8(local_8,&local_174);
          FUN_004055e8(&local_c,local_174,local_158);
          if ((local_15c & 0x10) == local_15c) {
            FUN_004055e8(&local_178,local_c,&LAB_006e9e28);
            FUN_006e9c00(param_1,local_178);
          }
          else if (local_15c != (local_15c & 0x80)) {
            DVar5 = 0x80;
            pCVar2 = (LPCSTR)FUN_0040579c(local_c);
            SetFileAttributesA(pCVar2,DVar5);
          }
        }
      }
      iVar3 = FUN_0040d9c4(local_164);
    } while (iVar3 == 0);
    FUN_0040d9e8(local_164);
  }
  puVar1 = puStack_188;
  *in_FS_OFFSET = uStack_19c;
  *in_FS_OFFSET = local_190;
  puStack_188 = &LAB_006e9df3;
  puStack_18c = (undefined1 *)0x6e9dcd;
  FUN_00405300(&local_178,5,puVar1);
  puStack_18c = (undefined1 *)0x6e9dde;
  FUN_00405f08(local_164,PTR_DAT_0040ba18);
  puStack_18c = (undefined1 *)0x6e9deb;
  FUN_00405300(&local_c,2);
  return;
}

