// rea decompile_all
// name: FUN_004f9234
// address: 0x4f9234
// body: available
// range: 0x4f9234-0x4f92ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f9256 (push 0x4f92ee followed by fs-segment stack chaining); handler 0x4f92ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f9234(HWND param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  LPWSTR lpString;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_408;
  undefined1 *puStack_404;
  undefined1 *puStack_400;
  undefined4 local_3f4;
  undefined1 local_3ed [1001];
  
  puStack_400 = local_3ed + 0x3e9;
  local_3f4 = 0;
  puStack_404 = &LAB_004f92ee;
  uStack_408 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_408;
  FUN_004059e8(param_2);
  if (*(int *)PTR_DAT_0078773c == 2) {
    iVar2 = GetWindowTextLengthW(param_1);
    FUN_00405dd0(param_2,iVar2 + 1);
    iVar2 = FUN_00405b94(*param_2);
    lpString = (LPWSTR)FUN_00405b84(*param_2);
    GetWindowTextW(param_1,lpString,iVar2);
    iVar2 = FUN_00405b94(*param_2);
    FUN_00405dd0(param_2,iVar2 + -1);
  }
  else {
    SendMessageA(param_1,0xd,1000,(LPARAM)local_3ed);
    FUN_0040dfc4(local_3ed,&local_3f4);
    FUN_00405b74(param_2,local_3f4);
  }
  puVar1 = puStack_400;
  *in_FS_OFFSET = uStack_408;
  puStack_400 = &LAB_004f92f5;
  puStack_404 = (undefined1 *)0x4f92ed;
  FUN_004052dc(&local_3f4,uStack_408,puVar1);
  return;
}

