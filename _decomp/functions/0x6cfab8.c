// rea decompile_all
// name: FUN_006cfab8
// address: 0x6cfab8
// body: available
// range: 0x6cfab8-0x6cfc05 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cfad1 (push 0x6cfc71 followed by fs-segment stack chaining); handler 0x6cfc71 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cfadf (push 0x6cfc17 followed by fs-segment stack chaining); handler 0x6cfc17 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cfafe (push 0x6cfc06 followed by fs-segment stack chaining); handler 0x6cfc06 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006cfab8(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  HWND hWnd;
  int *in_FS_OFFSET;
  UINT Msg;
  undefined4 *puVar5;
  WPARAM wParam;
  LPARAM lParam;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  int iStack_44;
  int iStack_40;
  undefined1 *puStack_3c;
  int iStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_2c = (int)register0x00000010 + -4;
  iStack_38 = (int)register0x00000010 + -4;
  local_8 = (int *)0x0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_30 = &LAB_006cfc71;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  puStack_3c = &LAB_006cfc17;
  iStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_40;
  iStack_44 = 0x6cfaf0;
  local_8 = (int *)FUN_0058eef8(PTR_PTR_00588bb0,1,0);
  puStack_48 = &LAB_006cfc06;
  puStack_4c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_4c;
  iStack_44 = (int)register0x00000010 + -4;
  FUN_004055e8(&local_c,DAT_0078db9c,s_xml_NCload_main_xml_006cfc88);
  (**(code **)(*local_8 + 0x54))(local_8,local_c);
  uVar2 = FUN_0058f038(local_8);
  uVar2 = FUN_00589780(uVar2,s_loading_006cfca4);
  uVar2 = FUN_00589434(uVar2,&PTR_DAT_006cfcb4);
  FUN_00589674(uVar2,&local_10);
  FUN_00405564(&DAT_0078dae0,local_10);
  uVar2 = FUN_0058f038(local_8);
  piVar3 = (int *)FUN_00589780(uVar2,s_moduleList_006cfcc0);
  piVar3 = (int *)(**(code **)(*piVar3 + 0x38))(piVar3,0);
  iVar4 = (**(code **)(*piVar3 + 0x34))();
  iVar4 = iVar4 + -1;
  uVar2 = FUN_0058f038(local_8);
  piVar3 = (int *)FUN_00589780(uVar2,s_moduleList_006cfcc0);
  piVar3 = (int *)(**(code **)(*piVar3 + 0x38))(piVar3,0);
  uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar4);
  uVar2 = FUN_00589434(uVar2,&PTR_DAT_006cfcb4);
  FUN_00589674(uVar2,&local_14);
  FUN_00405564(&DAT_0078dab0,local_14);
  puVar5 = &local_18;
  FUN_00582b5c(DAT_0078dab0,&DAT_006cfce4,&DAT_006cfcd4,puVar5,1);
  FUN_00405330(&DAT_0078dadc,local_18);
  puVar1 = puStack_4c;
  *in_FS_OFFSET = (int)puVar5;
  puStack_4c = &LAB_006cfc0d;
  FUN_004043ac(local_8,puVar5,puVar1);
  lParam = 0;
  wParam = 0;
  Msg = 0x7f0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

