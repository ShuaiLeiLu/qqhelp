// rea decompile_all
// name: FUN_006e5410
// address: 0x6e5410
// body: available
// range: 0x6e5410-0x6e5689 inclusive
// range: 0x6e5694-0x6e572c inclusive
// range: 0x6e5737-0x6e57b8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e542d (push 0x6e58b0 followed by fs-segment stack chaining); handler 0x6e58b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e543b (push 0x6e5871 followed by fs-segment stack chaining); handler 0x6e5871 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e5449 (push 0x6e568a followed by fs-segment stack chaining); handler 0x6e568a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e569f (push 0x6e572d followed by fs-segment stack chaining); handler 0x6e572d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e5742 (push 0x6e5843 followed by fs-segment stack chaining); handler 0x6e5843 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e5766 (push 0x6e57b9 followed by fs-segment stack chaining); handler 0x6e57b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e5410(void)

{
  undefined1 *puVar1;
  HWND hWnd;
  undefined4 uVar2;
  int iVar3;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  unkbyte10 in_ST0;
  unkbyte10 in_ST1;
  float10 in_ST2;
  undefined1 auStackY_f4 [128];
  char **ppcVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  WPARAM wParam;
  LPARAM lParam;
  undefined2 uStack_60;
  undefined2 uStack_5e;
  undefined *puStack_5c;
  undefined1 *puStack_58;
  char *pcStack_54;
  undefined4 uStack_50;
  char *local_4c;
  char *local_48;
  undefined4 local_44;
  char *local_40;
  int local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  int local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 local_c [4];
  undefined4 local_8;
  
  local_1c = local_c + 8;
  uStack_28 = local_c + 8;
  local_34 = local_c + 8;
  iVar3 = 9;
  do {
    local_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_20 = &LAB_006e58b0;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  puStack_2c = &LAB_006e5871;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_38 = &LAB_006e568a;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_3c;
  local_40 = s_http____006e58c8;
  local_44 = 0x6e545e;
  FUN_00433a84(DAT_0078da30,local_c + -8);
  local_48 = s__login_php_id_v_006e58d8;
  local_4c = (char *)0x6e5473;
  local_44 = unaff_ESI;
  FUN_0040565c(&local_8,3);
  local_4c = s_http____006e58c8;
  uStack_50 = 0x6e5485;
  FUN_00433a84(DAT_0078da30,local_c + -0xc);
  pcStack_54 = s__login_php_id_b_006e58f0;
  puStack_58 = (undefined1 *)0x6e549a;
  FUN_0040565c(local_c,3);
  puStack_58 = (undefined1 *)local_8;
  puStack_5c = &DAT_006e5908;
  uStack_60 = 0x54a7;
  uStack_5e = 0x6e;
  FUN_00403ae8();
  uStack_60 = (undefined2)((unkuint10)in_ST0 >> 0x40);
  FUN_0040f778(&local_1c);
  uStack_60 = SUB42(local_1c,0);
  uStack_5e = (undefined2)((uint)local_1c >> 0x10);
  FUN_0040565c(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178,3);
  FUN_0061ceac(DAT_0078da80,DAT_0078db70,&local_20);
  if (local_20 != (undefined1 *)0x0) {
    FUN_0061ceac(DAT_0078da80,DAT_0078db70,&local_24);
    FUN_0040f978(local_24);
    local_30 = (int)in_ST1;
    puStack_2c = (undefined1 *)((unkuint10)in_ST1 >> 0x20);
    uStack_28._0_2_ = (undefined2)((unkuint10)in_ST1 >> 0x40);
    FUN_0040f978(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x188));
    if ((float10)CONCAT28((undefined2)uStack_28,CONCAT44(puStack_2c,local_30)) < in_ST2) {
      FUN_00403ae8();
      FUN_0040f778(&local_34);
      FUN_0040565c(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178,3);
    }
    FUN_0061ceac(DAT_0078da80,DAT_0078db70,&local_38);
    iVar3 = *(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x188;
    uVar4 = iVar3 == 0;
    FUN_00405330(iVar3,local_38);
    FUN_004055e8(PTR_DAT_00786860,&DAT_006e5914,
                 *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x188));
    FUN_0061ceac(DAT_0078da80,&DAT_006e5920,&local_3c);
    FUN_004056e8(local_3c,DAT_0078db70);
    if ((bool)uVar4) {
      FUN_00433a84(s_1KTAwLDm_006e593c,&local_40);
      FUN_0040565c(PTR_DAT_00786860,3);
    }
  }
  lParam = 0;
  wParam = 0;
  uVar6 = 0x7f3;
  uVar7 = 0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,CONCAT22(uVar7,uVar6),wParam,lParam);
  if (DAT_0078dad0 != '\0') {
    FUN_00413aa4(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178),&DAT_006e5964,
                 s_bakad_006e5954);
    FUN_00405330(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178,local_44);
  }
  *in_FS_OFFSET = CONCAT22(uStack_5e,uStack_60);
  puStack_5c = &LAB_006e572d;
  uStack_60 = (undefined2)*in_FS_OFFSET;
  uStack_5e = (undefined2)((uint)*in_FS_OFFSET >> 0x10);
  *in_FS_OFFSET = (int)&uStack_60;
  puStack_58 = local_c + 8;
  if (*(int *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178) == 0) {
    puStack_58 = local_c + 8;
    if (DAT_0078dad0 != '\0') {
      puStack_58 = local_c + 8;
      FUN_00413aa4(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178),&DAT_006e5964
                   ,s_bakad_006e5954);
      FUN_00405330(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178,local_48);
    }
    FUN_00405330(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x188,&DAT_006e5970);
  }
  puVar1 = puStack_58;
  iVar3 = CONCAT22(uStack_5e,uStack_60);
  *in_FS_OFFSET = iVar3;
  puStack_5c = &LAB_006e5843;
  uStack_60 = (undefined2)*in_FS_OFFSET;
  uStack_5e = (undefined2)((uint)*in_FS_OFFSET >> 0x10);
  *in_FS_OFFSET = (int)&uStack_60;
  DAT_0078db90 = 0;
  puStack_58 = local_c + 8;
  uVar2 = FUN_0040437c(PTR_PTR_00426744,CONCAT31((int3)((uint)iVar3 >> 8),1),puVar1);
  uVar6 = (undefined2)*in_FS_OFFSET;
  uVar7 = (undefined2)((uint)*in_FS_OFFSET >> 0x10);
  *in_FS_OFFSET = (int)(auStackY_f4 + 0x88);
  ppcVar5 = &local_4c;
  FUN_006cd3e4(PTR_DAT_006cc700,*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x308) + 0x178),
               uVar2,ppcVar5,0);
  DAT_0078db90 = FUN_0042c48c(PTR_PTR_00426ab0,1,local_4c);
  *in_FS_OFFSET = (int)ppcVar5;
  FUN_004043ac(uVar2,ppcVar5,CONCAT22(uVar7,uVar6));
  return;
}

