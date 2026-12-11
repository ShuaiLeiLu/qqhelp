// rea decompile_all
// name: FUN_006c9584
// address: 0x6c9584
// body: available
// range: 0x6c9584-0x6c98bd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c95b9 (push 0x6c990a followed by fs-segment stack chaining); handler 0x6c990a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c9675 (push 0x6c98be followed by fs-segment stack chaining); handler 0x6c98be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006c9584(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  unkbyte10 in_ST0;
  unkbyte10 in_ST1;
  unkbyte10 in_ST2;
  unkbyte10 in_ST3;
  unkbyte10 in_ST4;
  unkbyte10 in_ST5;
  unkbyte10 in_ST6;
  unkbyte10 in_ST7;
  unkbyte10 Var5;
  undefined4 *puVar6;
  undefined4 uStack_9c;
  undefined2 uStack_98;
  undefined2 uStack_96;
  undefined4 *puStack_94;
  undefined4 *puStack_90;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  char *local_6c;
  undefined1 local_68;
  undefined4 local_64;
  undefined1 local_60;
  undefined4 local_5c;
  undefined1 local_58;
  undefined4 local_54;
  undefined1 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  char *local_30;
  undefined1 local_2c;
  undefined4 local_28;
  short local_22;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_84 = (undefined1 *)((int)register0x00000010 + -4);
  local_4c = 0;
  local_70 = 0;
  local_78 = 0;
  local_74 = 0;
  local_44 = 0;
  local_48 = 0;
  local_28 = 0;
  local_3c = 0;
  local_8 = 0;
  local_c = 0;
  puStack_88 = &LAB_006c990a;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  iVar4 = 0;
  do {
    iVar4 = iVar4 + 1;
    puStack_90 = &local_8;
    puStack_94 = &local_28;
    uStack_98 = 0x95cc;
    uStack_96 = 0x6c;
    FUN_00403ae8();
    uStack_9c = (undefined4)((unkuint10)in_ST0 >> 0x20);
    uStack_98 = (undefined2)((unkuint10)in_ST0 >> 0x40);
    Var5 = in_ST7;
    FUN_0040f778(&local_3c);
    local_38 = local_3c;
    local_34 = 0xb;
    local_30 = s_https_3A_2F_2Fgraph_qq_com_2Foau_006c9920;
    local_2c = 0xb;
    uStack_98 = 0x9603;
    uStack_96 = 0x6c;
    FUN_0040e878(s_https___ssl_ptlogin2_qq_com_ptqr_006c995c,&local_38,1);
    puStack_94 = (undefined4 *)0x6c9612;
    FUN_006cccb0(PTR_DAT_006cc700,local_28,0);
    if (local_8 != 0) break;
    in_ST0 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
    in_ST3 = in_ST4;
    in_ST4 = in_ST5;
    in_ST5 = in_ST6;
    in_ST6 = in_ST7;
    in_ST7 = Var5;
  } while (iVar4 < 4);
  puStack_94 = (undefined4 *)0x6c962b;
  local_10 = FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  puStack_94 = (undefined4 *)0x6c963a;
  local_14 = (int *)FUN_0061aa00(PTR_PTR_0060e9fc,1);
  puStack_94 = (undefined4 *)0x6c9649;
  local_18 = (int *)FUN_005ee180(PTR_PTR_005edecc,1);
  puStack_94 = (undefined4 *)0x6c9658;
  local_1c = (int *)FUN_0060c140(PTR_LAB_00607ad4,1);
  puStack_94 = (undefined4 *)0x6c9667;
  local_20 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  uStack_98 = 0x98be;
  uStack_96 = 0x6c;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  puStack_94 = (undefined4 *)((int)register0x00000010 + -4);
  FUN_0042c5a0(local_10,local_8);
  FUN_0042bae8(local_10);
  FUN_0042bcf4(local_10,&local_22,2);
  FUN_0042bae8(local_10);
  if (local_22 == 0x4947) {
    (**(code **)(*local_14 + 0x54))(local_14,local_10);
    (**(code **)(*local_20 + 8))(local_20,local_14);
  }
  else if (local_22 == 0x5089) {
    (**(code **)(*local_1c + 0x54))(local_1c,local_10);
    (**(code **)(*local_20 + 8))(local_20,local_1c);
  }
  else if (local_22 == -0x2701) {
    (**(code **)(*local_18 + 0x54))(local_18,local_10);
    (**(code **)(*local_20 + 8))(local_20,local_18);
  }
  uVar2 = (**(code **)(*local_20 + 0x2c))();
  FUN_0045996c(*(undefined4 *)(param_1 + 0x348),uVar2);
  uVar2 = (**(code **)(*local_20 + 0x20))();
  FUN_00459990(*(undefined4 *)(param_1 + 0x348),uVar2);
  iVar4 = *(int *)(param_1 + 0x348);
  local_40 = *(int *)(*(int *)(param_1 + 0x344) + 0x48) - *(int *)(iVar4 + 0x48);
  uVar2 = FUN_004034f4();
  FUN_00459920(iVar4,uVar2);
  piVar1 = *(int **)(*(int *)(param_1 + 0x348) + 0x168);
  (**(code **)(*piVar1 + 8))(piVar1,local_20);
  FUN_006e7914(PTR_DAT_006cc700);
  FUN_006cc9f0(PTR_DAT_006cc700);
  FUN_0040d194(&local_44);
  uVar2 = local_44;
  uVar3 = FUN_00403acc(999);
  FUN_0040d0a8(uVar3,&local_48);
  FUN_004055e8(&local_c,uVar2,local_48);
  puVar6 = &local_4c;
  local_6c = s_https_3A_2F_2Fgraph_qq_com_2Foau_006c9920;
  local_68 = 0xb;
  FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_qrsig_006c99dc,&local_74,puVar6);
  FUN_006c9ad8(param_1,local_74,&local_70);
  local_64 = local_70;
  local_60 = 0xb;
  local_5c = local_c;
  local_58 = 0xb;
  FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_t_login_sig_006c99ec,&local_78);
  local_54 = local_78;
  local_50 = 0xb;
  FUN_0040e878(s_https___ssl_ptlogin2_qq_com_ptqr_006c9a00,&local_6c,3,puVar6);
  FUN_00405330(param_1 + 0x378,local_4c);
  FUN_005828e4();
  if (*(char *)(param_1 + 0x57) != '\0') {
    iVar4 = FUN_0050a034(*(undefined4 *)(param_1 + 0x2f8));
    if ((iVar4 == 2) && ((*PTR_DAT_007866d4 != '\0' || (*PTR_DAT_0078645c == '\0')))) {
      FUN_00582888(1000,1,0,0,0,&LAB_006c9b84,param_1);
    }
  }
  puVar6 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = (undefined4 *)&LAB_006c98c5;
  uStack_98 = 0x989d;
  uStack_96 = 0x6c;
  FUN_004043ac(local_20,uStack_9c,puVar6);
  uStack_98 = 0x98a5;
  uStack_96 = 0x6c;
  FUN_004043ac(local_1c);
  uStack_98 = 0x98ad;
  uStack_96 = 0x6c;
  FUN_004043ac(local_18);
  uStack_98 = 0x98b5;
  uStack_96 = 0x6c;
  FUN_004043ac(local_14);
  uStack_98 = 0x98bd;
  uStack_96 = 0x6c;
  FUN_004043ac(local_10);
  return;
}

