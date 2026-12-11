// rea decompile_all
// name: FUN_0070cbac
// address: 0x70cbac
// body: available
// range: 0x70cbac-0x70cfbe inclusive
// range: 0x70cfc9-0x70d1a1 inclusive
// range: 0x70d1ac-0x70d1ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70cbed (push 0x70d200 followed by fs-segment stack chaining); handler 0x70d200 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70cbfb (push 0x70d1a2 followed by fs-segment stack chaining); handler 0x70d1a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70cd08 (push 0x70cfbf followed by fs-segment stack chaining); handler 0x70cfbf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070cbac(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  int iVar8;
  uint *in_FS_OFFSET;
  undefined1 uVar9;
  float10 in_ST0;
  float10 fVar10;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  double dStack_c0;
  uint uStack_bc;
  undefined8 uStack_b8;
  undefined4 *puStack_b0;
  undefined4 uStack_ac;
  uint uStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_84 = (int *)0x0;
  local_80 = (int *)0x0;
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_74 = 0;
  local_70 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_94 = (undefined1 *)0x70cbe2;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_98 = &LAB_0070d200;
  puStack_9c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&puStack_9c;
  uVar9 = 1;
  puStack_a4 = &LAB_0070d1a2;
  uStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_a8;
  uStack_ac = 0x70cc14;
  puStack_a0 = local_6c + 0x68;
  puStack_94 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHiveHome_0070d254,
               s_http___nc_qzone_qq_com_cgi_bin_c_0070d218);
  local_64 = *(undefined4 *)(local_8 + 0x20);
  local_60 = *(undefined4 *)(local_8 + 0x24);
  local_5c = 0;
  local_58 = 0;
  local_48 = param_2 >> 0x1f;
  uStack_ac = 1;
  puStack_b0 = &local_c;
  uStack_b8 = (double)CONCAT44(0x70cc4f,(uint)uStack_b8);
  local_4c = param_2;
  FUN_006ebda4(local_8,CONCAT22((short)(param_2 >> 0x1f),0xdf),local_6c);
  uStack_b8 = (double)CONCAT44(0x70cc5a,(uint)uStack_b8);
  FUN_00405b74(&local_70,local_c);
  uStack_b8 = (double)CONCAT44(0x70cc65,(uint)uStack_b8);
  FUN_005e5b04(local_70,&local_10);
  uStack_b8 = (double)CONCAT44(0x70cc75,(uint)uStack_b8);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0070d264,&local_74);
  uStack_b8._4_4_ = 0x70cc82;
  FUN_00405cb0(local_74,&DAT_0070d274);
  if (!(bool)uVar9) goto LAB_0070d190;
  if (-1 < *(int *)(*(int *)PTR_DAT_00787580 + 8) + -1) {
    iVar8 = 0;
    local_18 = *(int *)(*(int *)PTR_DAT_00787580 + 8);
    do {
      uStack_b8 = (double)CONCAT44(0x70ccaa,(uint)uStack_b8);
      uStack_b8._0_4_ = (**(code **)(*local_10 + 0x34))(local_10,u_level_0070d27c);
      dStack_c0 = (double)CONCAT44(0x70ccba,uVar5);
      uStack_b8._4_4_ = extraout_EDX;
      iVar2 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00787580,iVar8);
      if (*(int *)(iVar2 + 4) >> 0x1f == uStack_b8._4_4_ && *(int *)(iVar2 + 4) == (uint)uStack_b8)
      {
        uStack_b8._4_4_ = 0x70ccd9;
        uVar3 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00787580,iVar8);
        *(undefined4 *)(local_8 + 0x1c8) = uVar3;
        break;
      }
      iVar8 = iVar8 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  uStack_b8 = (double)CONCAT44(0x70ccfd,(uint)uStack_b8);
  FUN_00406b60(local_8 + 0x1cc,PTR_DAT_006eb914);
  uStack_b8 = (double)CONCAT44(local_6c + 0x68,&LAB_0070cfbf);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_bc;
  dStack_c0 = (double)((ulonglong)uVar7 << 0x20);
  (**(code **)(*local_10 + 0x34))(local_10,u_level_0070d27c,*local_10,5,0);
  uVar3 = FUN_00406420();
  FUN_00406a34(local_8 + 0x1cc,PTR_DAT_006eb914,1,uVar3);
  iVar8 = FUN_00406858(*(undefined4 *)(local_8 + 0x1cc));
  if (-1 < iVar8 + -1) {
    iVar2 = 0;
    local_18 = iVar8;
    do {
      *(int *)(*(int *)(local_8 + 0x1cc) + iVar2 * 0x10) = iVar2 + 1;
      *(undefined4 *)(*(int *)(local_8 + 0x1cc) + 4 + iVar2 * 0x10) = 0;
      *(undefined4 *)(*(int *)(local_8 + 0x1cc) + 8 + iVar2 * 0x10) = 1;
      if (-1 < *(int *)(*(int *)PTR_DAT_0078666c + 8) + -1) {
        iVar8 = 0;
        local_1c = *(int *)(*(int *)PTR_DAT_0078666c + 8);
        do {
          iVar4 = FUN_00428d5c(*(undefined4 *)PTR_DAT_0078666c,iVar8);
          if (*(int *)(iVar4 + 4) == 1) {
            uVar5 = FUN_00428d5c(*(undefined4 *)PTR_DAT_0078666c,iVar8);
            *(undefined4 *)(*(int *)(local_8 + 0x1cc) + 0xc + iVar2 * 0x10) = uVar5;
            break;
          }
          iVar8 = iVar8 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != 0);
      }
      iVar2 = iVar2 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  *(undefined4 *)(local_8 + 0x1d0) = 0;
  dStack_c0 = (double)CONCAT44(uStack_bc,0x70ce00);
  iVar8 = FUN_00406858(*(undefined4 *)(local_8 + 0x1cc));
  if (-1 < iVar8 + -1) {
    iVar2 = 0;
    local_18 = iVar8;
    do {
      dStack_c0 = (double)CONCAT44(uStack_bc,0x70ce1c);
      iVar8 = (**(code **)(*local_10 + 0x5c))(local_10,u_beelevel_0070d28c);
      if (-1 < *(int *)(iVar8 + 8) + -1) {
        local_14 = 0;
        local_1c = *(int *)(iVar8 + 8);
        do {
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_beelevel_0070d28c);
          FUN_005ecadc(uVar5,local_14,&local_78);
          iVar4 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_0070d2a4);
          dStack_c0 = (double)CONCAT44(uStack_bc,extraout_EDX_00);
          iVar8 = *(int *)(*(int *)(local_8 + 0x1cc) + iVar2 * 0x10);
          if (iVar8 >> 0x1f == extraout_EDX_00 && iVar8 == iVar4) {
            uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_beelevel_0070d28c);
            FUN_005ecadc(uVar5,local_14,&local_7c);
            uVar5 = (**(code **)(*local_7c + 0x34))(local_7c,&DAT_0070d2a4);
            *(undefined4 *)(*(int *)(local_8 + 0x1cc) + iVar2 * 0x10) = uVar5;
            uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_beelevel_0070d28c);
            FUN_005ecadc(uVar5,local_14,&local_80);
            uVar5 = (**(code **)(*local_80 + 0x34))(local_80,u_jinhua_0070d2b0);
            *(undefined4 *)(*(int *)(local_8 + 0x1cc) + 4 + iVar2 * 0x10) = uVar5;
            uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_beelevel_0070d28c);
            FUN_005ecadc(uVar5,local_14,&local_84);
            dStack_c0 = (double)CONCAT44(uStack_bc,0x70cf04);
            uVar3 = (**(code **)(*local_84 + 0x34))(local_84,&PTR_LAB_0070d2c4);
            *(undefined4 *)(*(int *)(local_8 + 0x1cc) + 8 + iVar2 * 0x10) = uVar3;
            iVar8 = *(int *)(*(int *)PTR_DAT_0078666c + 8);
            if (-1 < iVar8 + -1) {
              iVar4 = 0;
              do {
                dStack_c0 = (double)CONCAT44(uStack_bc,0x70cf31);
                iVar6 = FUN_00428d5c(*(undefined4 *)PTR_DAT_0078666c,iVar4);
                if (*(int *)(iVar6 + 4) == *(int *)(*(int *)(local_8 + 0x1cc) + 8 + iVar2 * 0x10)) {
                  dStack_c0 = (double)CONCAT44(uStack_bc,0x70cf55);
                  uVar3 = FUN_00428d5c(*(undefined4 *)PTR_DAT_0078666c,iVar4);
                  *(undefined4 *)(*(int *)(local_8 + 0x1cc) + 0xc + iVar2 * 0x10) = uVar3;
                  break;
                }
                iVar4 = iVar4 + 1;
                iVar8 = iVar8 + -1;
              } while (iVar8 != 0);
            }
            uVar7 = *(uint *)(*(int *)(local_8 + 0x1cc) + 8 + iVar2 * 0x10);
            if (10 < uVar7) {
              if (uVar7 - 0xb < 0xf) {
                *(int *)(local_8 + 0x1d0) = *(int *)(local_8 + 0x1d0) + 5;
              }
              else {
                *(int *)(local_8 + 0x1d0) = *(int *)(local_8 + 0x1d0) + 10;
              }
            }
          }
          local_14 = local_14 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != 0);
      }
      iVar2 = iVar2 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  *in_FS_OFFSET = uStack_bc;
  uStack_b8 = (double)CONCAT44(0x70cfd6,(uint)uStack_b8);
  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_honey_0070d2d0);
  *(undefined4 *)(local_8 + 0x200) = uVar3;
  uStack_b8 = (double)CONCAT44(0x70cfec,(uint)uStack_b8);
  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_freeCD_0070d2e0);
  *(undefined4 *)(local_8 + 0x1e4) = uVar3;
  uStack_b8 = (double)CONCAT44(0x70d002,(uint)uStack_b8);
  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_payCD_0070d2f4);
  *(undefined4 *)(local_8 + 0x1e8) = uVar3;
  uStack_b8._4_4_ = 0x70d018;
  iVar8 = (**(code **)(*local_10 + 0x34))(local_10,u_helperWorktime_0070d304);
  fVar10 = in_ST0;
  if (extraout_EDX_01 == 0) {
    if (iVar8 == 0) goto LAB_0070d063;
LAB_0070d026:
    uStack_b8 = (double)CONCAT44(0x70d033,(uint)uStack_b8);
    uStack_b8._0_4_ = (**(code **)(*local_10 + 0x34))(local_10,u_helperVaildTime_0070d328);
    dStack_c0 = (double)CONCAT44(0x70d03f,uVar5);
    fVar10 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
    uStack_b8._4_4_ = extraout_EDX_02;
    FUN_006cee98(PTR_DAT_006cc754);
    dStack_c0 = (double)in_ST0;
    uVar7 = FUN_006cc9f0(PTR_DAT_006cc700);
    if (extraout_EDX_03 == uStack_b8._4_4_) {
      if ((uint)uStack_b8 <= uVar7) goto LAB_0070d063;
    }
    else if (uStack_b8._4_4_ <= extraout_EDX_03) goto LAB_0070d063;
    uVar9 = 1;
  }
  else {
    if (0 < extraout_EDX_01) goto LAB_0070d026;
LAB_0070d063:
    uVar9 = 0;
  }
  *(undefined1 *)(local_8 + 0x1ec) = uVar9;
  uStack_b8 = (double)CONCAT44(0x70d086,(uint)uStack_b8);
  FUN_0070d36c(local_8,*(undefined4 *)(local_8 + 0x200),0xffffffff);
  uStack_b8 = (double)CONCAT44(0x70d08e,(uint)uStack_b8);
  FUN_00723dd8(local_8);
  uStack_b8._4_4_ = 0x70d09b;
  iVar8 = (**(code **)(*local_10 + 0x34))(local_10,u_status_0070d34c);
  *(int *)(local_8 + 0x1e0) = iVar8;
  if (iVar8 == 1) {
    uStack_b8 = (double)CONCAT44(0x70d0be,(uint)uStack_b8);
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_stamp_0070d360);
    uStack_b8 = (double)CONCAT44(extraout_EDX_04,uVar3);
    dStack_c0 = (double)CONCAT44(0x70d0ca,uVar5);
    FUN_006cdb5c(PTR_DAT_006cc700);
    uStack_b8 = (double)fVar10;
    dStack_c0 = (double)(longlong)*(int *)(*(int *)(local_8 + 0x1c8) + 0x14);
    FUN_004ad774();
    *(double *)(local_8 + 0x1d8) = (double)in_ST1;
    uStack_b8._4_4_ = 0x70d0f9;
    FUN_006cee98(PTR_DAT_006cc754);
    if (in_ST2 < (float10)*(double *)(local_8 + 0x1d8)) {
      uStack_b8._4_4_ = 0x70d116;
      FUN_0070d6a8(local_8,0xffffffff);
    }
  }
  else if (iVar8 == 2) {
    uStack_b8 = (double)CONCAT44(0x70d125,(uint)uStack_b8);
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_stamp_0070d360);
    uStack_b8 = (double)CONCAT44(extraout_EDX_05,uVar3);
    dStack_c0 = (double)CONCAT44(0x70d131,uVar5);
    FUN_006cdb5c(PTR_DAT_006cc700);
    uStack_b8 = (double)fVar10;
    dStack_c0 = (double)(longlong)*(int *)(*(int *)(local_8 + 0x1c8) + 0x10);
    FUN_004ad774();
    *(double *)(local_8 + 0x1d8) = (double)in_ST1;
    uStack_b8._4_4_ = 0x70d15e;
    cVar1 = FUN_00724158(local_8);
    if ((cVar1 != '\0') && (3 < *(int *)(local_8 + 0x158))) {
      uStack_b8._4_4_ = *(undefined4 *)(local_8 + 0x1dc);
      uStack_b8._0_4_ = *(int *)(local_8 + 0x1d8);
      dStack_c0 = -NAN;
      FUN_004ad71c();
      *(double *)(local_8 + 0x1d8) = (double)in_ST2;
    }
  }
LAB_0070d190:
  uStack_b8 = (double)CONCAT44(0x70d198,(uint)uStack_b8);
  FUN_0070dd54(local_8);
  uVar7 = uStack_a8;
  *in_FS_OFFSET = (uint)puStack_b0;
  uStack_a8 = 0x70d1b4;
  FUN_00407300(&local_10,puStack_b0,uVar7);
  *in_FS_OFFSET = (uint)puStack_a4;
  puStack_9c = &LAB_0070d207;
  puStack_a0 = (undefined1 *)0x70d1d4;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,4);
  puStack_a0 = (undefined1 *)0x70d1e1;
  FUN_00405a00(&local_74,2);
  puStack_a0 = (undefined1 *)0x70d1ef;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_a0 = (undefined1 *)0x70d1f7;
  FUN_00407300(&local_10);
  puStack_a0 = (undefined1 *)0x70d1ff;
  FUN_004052dc(&local_c);
  return;
}

