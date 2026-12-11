// rea decompile_all
// name: FUN_00453f38
// address: 0x453f38
// body: available
// range: 0x453f38-0x45402f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x453f5a (push 0x454030 followed by fs-segment stack chaining); handler 0x454030 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00453f38(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  UINT uCommand;
  HWND hWndMain;
  undefined4 *in_FS_OFFSET;
  LPCSTR lpszHelp;
  undefined4 *puVar3;
  ULONG_PTR dwData;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
  int local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined1 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_30 = &LAB_00454030;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == 0) {
    FUN_0041259c(PTR_DAT_0043f1ec,1,&LAB_00453ad8);
    FUN_00404c50();
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  puVar3 = &local_8;
  local_18 = 0xb;
  local_1c = param_2;
  FUN_00453c84(param_1,0,&local_20,puVar3);
  local_14 = local_20;
  local_10 = 0xb;
  FUN_0040e878(s_IE_AL___s__4___AL____0_s___3_____00454048,&local_1c,1,puVar3);
  cVar2 = FUN_004545c8(param_1);
  if (cVar2 != '\0') {
    FUN_00453c84(param_1,0,&local_c);
    dwData = 0;
    cVar2 = FUN_00454520(param_1,1,local_8);
    if ((cVar2 != '\0') && (local_c != 0)) {
      *(undefined1 *)(param_1 + 0x10) = 1;
      FUN_00405330(param_1 + 0x14,local_8);
      uCommand = FUN_0040579c(local_8);
      lpszHelp = (LPCSTR)0x102;
      FUN_0040579c(local_c);
      hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
      WinHelpA(hWndMain,lpszHelp,uCommand,dwData);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00454037;
  puStack_30 = (undefined1 *)0x454022;
  FUN_004052dc(&local_20,uStack_34,puVar1);
  puStack_30 = (undefined1 *)0x45402f;
  FUN_00405300(&local_c,2);
  return;
}

