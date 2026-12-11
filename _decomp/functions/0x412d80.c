// rea decompile_all
// name: FUN_00412d80
// address: 0x412d80
// body: available
// range: 0x412d80-0x412e38 inclusive
// range: 0x412e40-0x412e55 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x412d99 (push 0x412e56 followed by fs-segment stack chaining); handler 0x412e56 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x412de2 (push 0x412e39 followed by fs-segment stack chaining); handler 0x412e39 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00412d80(undefined4 param_1)

{
  undefined1 *puVar1;
  LPCSTR pCVar2;
  DWORD dwLen;
  LPVOID lpData;
  BOOL BVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  DWORD *lpdwHandle;
  undefined1 *puVar4;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  uint local_1c;
  LPVOID local_18;
  LPVOID local_14;
  DWORD local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_28 = &LAB_00412e56;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_8 = 0xffffffff;
  FUN_00405374(&local_c,param_1);
  thunk_FUN_004057a8(&local_c);
  lpdwHandle = &local_10;
  pCVar2 = (LPCSTR)FUN_0040579c(local_c);
  uStack_38 = 0x412dc7;
  dwLen = GetFileVersionInfoSizeA(pCVar2,lpdwHandle);
  puVar1 = puStack_24;
  if (dwLen == 0) {
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = &LAB_00412e5d;
    puStack_28 = (undefined1 *)0x412e55;
    FUN_004052dc(&local_c,uStack_2c,puVar1);
    return;
  }
  lpData = (LPVOID)FUN_00402ee0(dwLen);
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_14 = lpData;
  pCVar2 = (LPCSTR)FUN_0040579c(local_c);
  BVar3 = GetFileVersionInfoA(pCVar2,local_10,dwLen,lpData);
  if (BVar3 != 0) {
    BVar3 = VerQueryValueA(local_14,&LAB_00412e68,&local_18,&local_1c);
    if (BVar3 != 0) {
      local_8 = *(undefined4 *)((int)local_18 + 8);
    }
  }
  *in_FS_OFFSET = uStack_38;
  FUN_00402f10(local_14,uStack_38,puVar4);
  return;
}

