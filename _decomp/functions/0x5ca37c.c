// rea decompile_all
// name: FUN_005ca37c
// address: 0x5ca37c
// body: available
// range: 0x5ca37c-0x5ca6a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ca39b (push 0x5ca6a8 followed by fs-segment stack chaining); handler 0x5ca6a8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005ca37c(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_48;
  undefined4 local_44;
  int local_40;
  undefined *local_3c;
  undefined4 local_38;
  undefined4 *local_34;
  undefined4 local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 8;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_005ca6a8;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined4 *)0x5ca3a6;
  (**(code **)(**(int **)(param_1 + 0xc) + 0x44))();
  local_28 = (undefined4 *)0x5ca3ae;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x14));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca3c2;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Connection_005ca6c0,
                 *(undefined4 *)(param_1 + 0x14));
  }
  local_28 = (undefined4 *)0x5ca3ca;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x50));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca3de;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Version_005ca6d4,
                 *(undefined4 *)(param_1 + 0x50));
  }
  local_28 = (undefined4 *)0x5ca3e6;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x18));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca3fa;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Disposition_005ca6ec,
                 *(undefined4 *)(param_1 + 0x18));
  }
  local_28 = (undefined4 *)0x5ca402;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x1c));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca416;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Encoding_005ca708,
                 *(undefined4 *)(param_1 + 0x1c));
  }
  local_28 = (undefined4 *)0x5ca41e;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x20));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca432;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Language_005ca724,
                 *(undefined4 *)(param_1 + 0x20));
  }
  local_28 = (undefined4 *)0x5ca43a;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x4c));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca44e;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Type_005ca740,
                 *(undefined4 *)(param_1 + 0x4c));
    local_28 = *(undefined4 **)(param_1 + 0x10);
    local_2c = (undefined4 *)0x5ca464;
    FUN_005c4d98(*(undefined4 *)(param_1 + 0xc),s_Content_Type_005ca740,s_charset_005ca758);
  }
  if ((*(int *)(param_1 + 0x2c) == 0) || (-1 < *(int *)(param_1 + 0x2c))) {
    local_28 = *(undefined4 **)(param_1 + 0x2c);
    local_2c = *(undefined4 **)(param_1 + 0x28);
    local_30 = 0x5ca482;
    FUN_0040d194((int)register0x00000010 + -0x14);
    local_28 = (undefined4 *)0x5ca492;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Length_005ca768,unaff_EBX);
  }
  local_28 = (undefined4 *)0x5ca499;
  cVar4 = FUN_005caa40(param_1);
  if (cVar4 == '\0') {
    local_28 = (undefined4 *)0x5ca4a4;
    cVar4 = FUN_005caa54(param_1);
    if (cVar4 == '\0') goto LAB_005ca56f;
  }
  local_28 = &local_8;
  local_2c = (undefined4 *)0x5ca4c4;
  FUN_00597b74(CONCAT31((int3)((uint)local_28 >> 8),*(int *)(param_1 + 0x48) != 0),
               *(undefined4 *)(param_1 + 0x48),s_bytes_005ca780);
  local_2c = (undefined4 *)((int)register0x00000010 + -0x18);
  local_28 = (undefined4 *)(param_1 + 0x38);
  local_24 = CONCAT31(local_24._1_3_,0x10);
  local_20 = (undefined1 *)(param_1 + 0x30);
  local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,0x10);
  local_30 = 0x5ca4f2;
  FUN_00599008(s__d__d_005ca790,&local_28,1);
  local_34 = (undefined4 *)0x5ca4fd;
  local_30 = unaff_ESI;
  uVar6 = FUN_005caa40(param_1);
  uVar7 = local_30;
  local_30 = 0x5ca508;
  FUN_00597b74(uVar6,uVar7,&DAT_005ca7a0);
  local_2c = &local_10;
  local_30 = CONCAT31((int3)((uint)&local_2c >> 8),0x10);
  local_34 = (undefined4 *)0x5ca529;
  FUN_00599008(&DAT_005ca7ac,&local_34,0);
  local_34 = local_2c;
  local_38 = 0x5ca534;
  uVar7 = FUN_005caa54(param_1);
  puVar2 = local_34;
  local_34 = (undefined4 *)0x5ca53f;
  FUN_00597b74(uVar7,puVar2,&DAT_005ca7a0);
  local_30 = local_8;
  local_34 = (undefined4 *)&DAT_005ca7b8;
  local_38 = local_c;
  local_3c = &DAT_005ca7c4;
  local_40 = local_10;
  local_44 = 0x5ca55f;
  FUN_0040565c(&local_38,5);
  local_28 = (undefined4 *)0x5ca56f;
  FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Content_Range_005ca7d0,local_38);
LAB_005ca56f:
  local_28 = (undefined4 *)0x5ca577;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 8));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca58b;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Cache_control_005ca7e8,
                 *(undefined4 *)(param_1 + 8));
  }
  if ((double)_DAT_005ca7f8 < *(double *)(param_1 + 0x58)) {
    local_28 = *(undefined4 **)(param_1 + 0x5c);
    local_2c = *(undefined4 **)(param_1 + 0x58);
    local_30 = 0x5ca5a7;
    FUN_005992dc(&local_3c);
    local_28 = (undefined4 *)0x5ca5b7;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),&DAT_005ca804,local_3c);
  }
  local_28 = (undefined4 *)0x5ca5bf;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x68));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca5d3;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),&DAT_005ca814,*(undefined4 *)(param_1 + 0x68));
  }
  if ((double)_DAT_005ca7f8 < *(double *)(param_1 + 0x60)) {
    local_28 = *(undefined4 **)(param_1 + 100);
    local_2c = *(undefined4 **)(param_1 + 0x60);
    local_30 = 0x5ca5ef;
    FUN_005992dc(&local_40);
    local_28 = (undefined4 *)0x5ca5ff;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Expires_005ca824,local_40);
  }
  local_28 = (undefined4 *)0x5ca607;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x78));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca61b;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Pragma_005ca834,*(undefined4 *)(param_1 + 0x78));
  }
  local_28 = (undefined4 *)0x5ca626;
  iVar5 = FUN_0040559c(*(undefined4 *)(param_1 + 0x80));
  if (0 < iVar5) {
    local_28 = (undefined4 *)0x5ca63d;
    FUN_005c4cbc(*(undefined4 *)(param_1 + 0xc),s_Transfer_Encoding_005ca844,
                 *(undefined4 *)(param_1 + 0x80));
  }
  local_28 = (undefined4 *)0x5ca645;
  iVar5 = (**(code **)(**(int **)(param_1 + 0x54) + 0x14))();
  if (0 < iVar5) {
    piVar1 = *(int **)(param_1 + 0xc);
    local_28 = (undefined4 *)0x5ca656;
    (**(code **)(*piVar1 + 0x1c))(piVar1,&local_44);
    local_28 = &local_44;
    local_2c = (undefined4 *)0x5ca665;
    (**(code **)(**(int **)(param_1 + 0x54) + 0x1c))(*(int **)(param_1 + 0x54),&local_48);
    puVar2 = local_28;
    local_28 = (undefined4 *)0x5ca66e;
    FUN_004055a4(puVar2,local_48);
    local_28 = (undefined4 *)0x5ca678;
    (**(code **)(*piVar1 + 0x2c))(piVar1,local_44);
  }
  puVar3 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_005ca6af;
  local_20 = (undefined1 *)0x5ca692;
  FUN_00405300(&local_48,5,puVar3);
  local_20 = (undefined1 *)0x5ca69a;
  FUN_004052dc(&local_2c);
  local_20 = (undefined1 *)0x5ca6a7;
  FUN_00405300((int)register0x00000010 + -0x18,5);
  return;
}

