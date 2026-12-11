// rea decompile_all
// name: FUN_0049000c
// address: 0x49000c
// body: available
// range: 0x49000c-0x4900f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x49002d (push 0x4900f7 followed by fs-segment stack chaining); handler 0x4900f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049000c(int *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  HWND hWnd;
  LRESULT LVar3;
  WPARAM WVar4;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  WPARAM local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24 [5];
  undefined4 local_10;
  int local_8;
  
  puStack_50 = (undefined1 *)(local_24 + 8);
  local_28 = 0;
  local_3c = 0;
  local_40 = 0;
  puStack_54 = &LAB_004900f7;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_24[0] = 2;
  iVar2 = (**(code **)(*(int *)param_1[0x8a] + 0x14))();
  if (-1 < iVar2 + -1) {
    WVar4 = 0;
    local_8 = iVar2;
    do {
      local_10 = (**(code **)(*param_1 + 0xd0))(param_1,WVar4);
      puVar6 = local_24;
      Msg = 0x1306;
      wParam = WVar4;
      hWnd = (HWND)FUN_00460b1c(param_1);
      LVar3 = SendMessageA(hWnd,Msg,wParam,(LPARAM)puVar6);
      if (LVar3 == 0) {
        puVar6 = &local_28;
        (**(code **)(*(int *)param_1[0x8a] + 0xc))((int *)param_1[0x8a],WVar4,&local_3c,puVar6);
        local_38 = local_3c;
        local_34 = 0xb;
        local_2c = 0;
        puVar5 = &local_38;
        local_30 = WVar4;
        FUN_004077e0(PTR_PTR_00787380,&local_40);
        FUN_0040e878(local_40,puVar5,1,puVar6);
        FUN_0048f1e0(local_28);
      }
      WVar4 = WVar4 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  FUN_0048ffa4(param_1);
  puVar1 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_004900fe;
  puStack_54 = (undefined1 *)0x4900ee;
  FUN_00405300(&local_40,2,puVar1);
  puStack_54 = (undefined1 *)0x4900f6;
  FUN_004052dc(&local_28);
  return;
}

