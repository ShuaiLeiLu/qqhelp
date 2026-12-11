// rea decompile_all
// name: FUN_006e04ac
// address: 0x6e04ac
// body: available
// range: 0x6e04ac-0x6e0534 inclusive
// range: 0x6e053f-0x6e055d inclusive
// range: 0x6e0568-0x6e0586 inclusive
// range: 0x6e0591-0x6e05af inclusive
// range: 0x6e05ba-0x6e05d8 inclusive
// range: 0x6e05e3-0x6e0601 inclusive
// range: 0x6e060c-0x6e062a inclusive
// range: 0x6e0635-0x6e0653 inclusive
// range: 0x6e065e-0x6e067c inclusive
// range: 0x6e0687-0x6e06a5 inclusive
// range: 0x6e06b0-0x6e06e0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e04c8 (push 0x6e0737 followed by fs-segment stack chaining); handler 0x6e0737 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e04d6 (push 0x6e06f2 followed by fs-segment stack chaining); handler 0x6e06f2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e04f5 (push 0x6e06e1 followed by fs-segment stack chaining); handler 0x6e06e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0521 (push 0x6e0535 followed by fs-segment stack chaining); handler 0x6e0535 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e054a (push 0x6e055e followed by fs-segment stack chaining); handler 0x6e055e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0573 (push 0x6e0587 followed by fs-segment stack chaining); handler 0x6e0587 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e059c (push 0x6e05b0 followed by fs-segment stack chaining); handler 0x6e05b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e05c5 (push 0x6e05d9 followed by fs-segment stack chaining); handler 0x6e05d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e05ee (push 0x6e0602 followed by fs-segment stack chaining); handler 0x6e0602 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0617 (push 0x6e062b followed by fs-segment stack chaining); handler 0x6e062b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0640 (push 0x6e0654 followed by fs-segment stack chaining); handler 0x6e0654 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0669 (push 0x6e067d followed by fs-segment stack chaining); handler 0x6e067d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0692 (push 0x6e06a6 followed by fs-segment stack chaining);
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


void FUN_006e04ac(void)

{
  undefined4 uVar1;
  HWND hWnd;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  UINT Msg;
  undefined4 uVar11;
  WPARAM wParam;
  LPARAM lParam;
  undefined1 auStack_3a [2];
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_10 [2];
  int *local_8;
  
  puStack_24 = (undefined1 *)(local_10 + 3);
  puStack_30 = (undefined1 *)(local_10 + 3);
  puVar2 = local_10 + 3;
  puVar3 = local_10 + 3;
  puVar4 = local_10 + 3;
  puVar5 = local_10 + 3;
  puVar6 = local_10 + 3;
  puVar7 = local_10 + 3;
  puVar8 = local_10 + 3;
  puVar9 = local_10 + 3;
  puVar10 = local_10 + 3;
  local_10[0] = 0;
  puStack_28 = &LAB_006e0737;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_34 = &LAB_006e06f2;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = (int *)FUN_0058eef8(PTR_PTR_00588bb0,1,0);
  uVar11 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_3a + -10;
  FUN_004055e8(local_10,DAT_0078db9c,s_xml_mcini_qzone_xml_006e0750);
  (**(code **)(*local_8 + 0x54))(local_8,local_10[0]);
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006dd324();
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006dd488(0,uVar1,puVar2,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006dd81c(0,uVar1,puVar3,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006ddb84(0,uVar1,puVar4,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006ddc70(0,uVar1,puVar5,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006dec90(0,uVar1,puVar6,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006de4b8(0,uVar1,puVar7,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006de818(0,uVar1,puVar8,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006ddef8(0,uVar1,puVar9,local_10 + 3);
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  FUN_006de3dc(0,uVar1,puVar10,local_10 + 3);
  *in_FS_OFFSET = uStack_50;
  *in_FS_OFFSET = uVar11;
  FUN_004043ac(local_8,uVar11,local_10 + 3);
  lParam = 0;
  wParam = 0;
  Msg = 0x7f0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  uStack_50 = 0x6e06e0;
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

