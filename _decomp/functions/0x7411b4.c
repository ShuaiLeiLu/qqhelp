// rea decompile_all
// name: FUN_007411b4
// address: 0x7411b4
// body: available
// range: 0x7411b4-0x7415a0 inclusive
// range: 0x7415ab-0x741616 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7411e1 (push 0x741617 followed by fs-segment stack chaining); handler 0x741617 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7411fc (push 0x7415a1 followed by fs-segment stack chaining); handler 0x7415a1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007411b4(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined *local_58;
  undefined4 uStack_54;
  undefined *puStack_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  undefined *puStack_44;
  undefined *puStack_40;
  int iStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  uint uVar7;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 0x12;
  do {
    local_8 = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  uStack_1c = (undefined1 *)0x7411d6;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00741617;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar7 = 0;
  *(undefined4 *)(param_1 + 0x230) = 0;
  uVar6 = 1;
  puStack_2c = &LAB_007415a1;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x741215;
  puStack_28 = local_6c + 0x68;
  uStack_1c = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBHome_0074166c,
               s_http___nc__s_qq_com_cgi_bin_cgi__00741630);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = (undefined *)0x0;
  uStack_34 = 1;
  puStack_38 = &local_8;
  iStack_3c = 0x741245;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x8d),local_6c);
  iStack_3c = 0x741250;
  FUN_00405b74(&local_70,local_8);
  iStack_3c = 0x74125b;
  FUN_005e5b04(local_70,&local_c);
  iStack_3c = 0x74126b;
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0074167c,&local_74);
  iStack_3c = 0x741278;
  FUN_00405cb0(local_74,&DAT_0074168c);
  if ((bool)uVar6) {
    iStack_3c = 0x74128b;
    puStack_40 = (undefined *)(**(code **)(*local_c + 0x34))(local_c,u_beginTime_00741694);
    puStack_44 = (undefined *)0x741297;
    FUN_006cdb5c(PTR_DAT_006cc700);
    *(double *)(param_1 + 0x208) = (double)in_ST0;
    iStack_3c = *(undefined4 *)(param_1 + 0x20c);
    puStack_40 = *(undefined **)(param_1 + 0x208);
    puStack_44 = (undefined *)0x7412b4;
    FUN_004ad6dc(1);
    *(double *)(param_1 + 0x218) = (double)in_ST1;
    iStack_3c = 0x7412c8;
    puStack_40 = (undefined *)(**(code **)(*local_c + 0x34))(local_c,u_endTime_007416ac);
    puStack_44 = (undefined *)0x7412d4;
    FUN_006cdb5c(PTR_DAT_006cc700);
    *(double *)(param_1 + 0x210) = (double)in_ST2;
    iStack_3c = 0x7412e8;
    uVar2 = (**(code **)(*local_c + 0x34))(local_c,u_score_007416c0);
    *(undefined4 *)(param_1 + 0x244) = uVar2;
    iStack_3c = 0x7412fb;
    uVar2 = (**(code **)(*local_c + 0x34))(local_c,u_score_gift_ex_007416d0);
    *(undefined4 *)(param_1 + 0x248) = uVar2;
    iStack_3c = 0x74130e;
    iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_seedList_007416f0);
    iVar4 = *(int *)(iVar4 + 8);
    puStack_40 = (undefined *)0x741328;
    iStack_3c = iVar4;
    FUN_00406a34(param_1 + 0x220,PTR_DAT_006eb938,1);
    iStack_3c = 0x741338;
    FUN_00405374(local_6c + 0x58,&DAT_0074170c);
    if (-1 < iVar4 + -1) {
      iVar5 = 0;
      do {
        iStack_3c = 0x741354;
        uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_seedList_007416f0);
        iStack_3c = 0x74135e;
        FUN_005ecadc(uVar2,iVar5,&local_78);
        iStack_3c = 0x74136b;
        uVar2 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_00741720);
        *(undefined4 *)(*(int *)(param_1 + 0x220) + iVar5 * 4) = uVar2;
        iStack_3c = 0x741381;
        uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_seedList_007416f0);
        iStack_3c = 0x74138b;
        FUN_005ecadc(uVar2,iVar5,&local_7c);
        iStack_3c = 0x741398;
        puStack_40 = (undefined *)(**(code **)(*local_7c + 0x34))(local_7c,u_count_0074172c);
        if ((int)uVar7 >> 0x1f == extraout_EDX) {
          if (uVar7 < puStack_40) {
LAB_007413b1:
            *(undefined4 *)(param_1 + 0x230) =
                 *(undefined4 *)(*(int *)(param_1 + 0x220) + iVar5 * 4);
            iStack_3c = 0x7413cd;
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_seedList_007416f0);
            iStack_3c = 0x7413d7;
            FUN_005ecadc(uVar2,iVar5,&local_80);
            iStack_3c = 0x7413e4;
            uVar7 = (**(code **)(*local_80 + 0x34))(local_80,u_count_0074172c);
          }
        }
        else if ((int)uVar7 >> 0x1f < extraout_EDX) goto LAB_007413b1;
        puStack_40 = (undefined *)0x7413ff;
        iVar3 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                             *(undefined4 *)(*(int *)(param_1 + 0x220) + iVar5 * 4));
        puStack_40 = *(undefined **)(iVar3 + 0x10);
        puStack_44 = &DAT_00741740;
        puStack_48 = (undefined *)0x741414;
        FUN_0040565c(local_6c + 0x58,3);
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    puStack_40 = &DAT_0074174c;
    puStack_44 = *(undefined **)(param_1 + 0x20c);
    puStack_48 = *(undefined **)(param_1 + 0x208);
    uStack_4c = 0x74143d;
    FUN_00410c54(&local_88);
    puStack_44 = (undefined *)local_88;
    puStack_48 = &DAT_0074175c;
    uStack_4c = *(undefined4 *)(param_1 + 0x214);
    puStack_50 = *(undefined **)(param_1 + 0x210);
    uStack_54 = 0x74145f;
    FUN_00410c54(&local_8c);
    uStack_4c = local_8c;
    puStack_50 = &DAT_00741768;
    uStack_54 = 0x74147b;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x244),&local_90);
    uStack_54 = local_90;
    local_58 = &DAT_0074177c;
    local_5c = 0x741497;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x23c),&local_94);
    local_5c = local_94;
    local_60 = 0x7414aa;
    FUN_0040565c(&local_84,9);
    local_60 = 0x7414bc;
    FUN_006d28f8(PTR_DAT_006cc754,local_84,0xff);
    local_60 = 0x7414c3;
    FUN_00743cfc(param_1);
    local_60 = 0x7414ca;
    FUN_00744814(param_1);
    if (7999 < *(int *)(param_1 + 0x244)) {
      local_60 = 0x7414e2;
      FUN_00743860(param_1,7);
    }
    if (4999 < *(int *)(param_1 + 0x244)) {
      local_60 = 0x7414fa;
      FUN_00743860(param_1,6);
    }
    if (0x9c3 < *(int *)(param_1 + 0x244)) {
      local_60 = 0x741512;
      FUN_00743860(param_1,5);
    }
    if (0x5db < *(int *)(param_1 + 0x244)) {
      local_60 = 0x74152a;
      FUN_00743860(param_1,4);
    }
    if (999 < *(int *)(param_1 + 0x244)) {
      local_60 = 0x741542;
      FUN_00743860(param_1,3);
    }
    if (599 < *(int *)(param_1 + 0x244)) {
      local_60 = 0x74155a;
      FUN_00743860(param_1,2);
    }
    if (199 < *(int *)(param_1 + 0x244)) {
      local_60 = 0x741572;
      FUN_00743860(param_1,1);
    }
    local_60 = 0x74157f;
    iVar4 = (**(code **)(*local_c + 0x34))(local_c,u_l_seed_ex_00741788);
    if ((extraout_EDX_00 == 0) && (iVar4 == 0)) {
      iStack_3c = 0x741590;
      FUN_007418e4(param_1);
    }
    iStack_3c = 0x741597;
    FUN_00741be4(param_1);
  }
  iVar4 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x7415b3;
  FUN_00407300(&local_c,puStack_38,iVar4);
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0074161e;
  puStack_28 = (undefined1 *)0x7415d0;
  FUN_00405300(&local_94,5,puVar1);
  puStack_28 = (undefined1 *)0x7415e3;
  FUN_00405f54(&local_80,PTR_DAT_005e53f8,3);
  puStack_28 = (undefined1 *)0x7415f0;
  FUN_00405a00(&local_74,2);
  puStack_28 = (undefined1 *)0x7415fe;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x741606;
  FUN_004052dc(local_6c + 0x58);
  puStack_28 = (undefined1 *)0x74160e;
  FUN_00407300(&local_c);
  puStack_28 = (undefined1 *)0x741616;
  FUN_004052dc(&local_8);
  return;
}

