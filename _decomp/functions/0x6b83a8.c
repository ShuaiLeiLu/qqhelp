// rea decompile_all
// name: FUN_006b83a8
// address: 0x6b83a8
// body: available
// range: 0x6b83a8-0x6b8be0 inclusive
// range: 0x6b8beb-0x6b8c3b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b83d4 (push 0x6b8c3c followed by fs-segment stack chaining); handler 0x6b8c3c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b83e2 (push 0x6b8be1 followed by fs-segment stack chaining); handler 0x6b8be1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b83a8(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_44;
  int local_40;
  undefined8 local_3c;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int iVar10;
  int local_10;
  int *local_c;
  int local_8;
  
  iVar8 = 0xb;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_20 = (int *)0x6b83c9;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  local_24 = &DAT_006b8c3c;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = (int *)&LAB_006b8be1;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_3c = (double)CONCAT44(0x6b83f2,(undefined4)local_3c);
  local_2c = (int *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  iVar8 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
  if (iVar8 == 0) {
    *in_FS_OFFSET = local_34;
  }
  else {
    local_3c = (double)CONCAT44(0x6b8410,(undefined4)local_3c);
    iVar8 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
    iVar8 = *(int *)(iVar8 + 8);
    if (-1 < iVar8 + -1) {
      local_10 = 0;
      do {
        local_3c = (double)CONCAT44(0x6b8434,(undefined4)local_3c);
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
        local_3c = (double)CONCAT44(0x6b843f,(undefined4)local_3c);
        FUN_005ecadc(uVar3,local_10,&local_20);
        local_3c = (double)CONCAT44(0x6b844c,(undefined4)local_3c);
        iVar4 = (**(code **)(*local_20 + 0x34))(local_20,u_type_006b8c60);
        if ((extraout_EDX != 0) || (iVar4 != 0)) {
          local_3c = 4.94065645841247e-322;
          local_40 = 0x6b846b;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
          local_40 = 0x6b8476;
          FUN_005ecadc(uVar3,local_10,&local_24);
          local_40 = 0x6b8483;
          (**(code **)(*local_24 + 0x34))(local_24,&DAT_006b8c70);
          local_40 = 0x6b8488;
          iVar4 = FUN_00406420();
          local_3c = 4.94065645841247e-322;
          local_40 = 0x6b849b;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
          local_40 = 0x6b84a6;
          FUN_005ecadc(uVar3,local_10,&local_28);
          local_40 = 0x6b84b3;
          (**(code **)(*local_28 + 0x34))(local_28,&DAT_006b8c70);
          local_40 = 0x6b84b8;
          iVar5 = FUN_0040649c();
          local_3c = (double)CONCAT44(0x6b84c8,(undefined4)local_3c);
          iVar6 = FUN_00406858(*(undefined4 *)(local_8 + 0x118));
          if ((iVar5 == 0) && (0 < iVar4)) {
            if (iVar6 < iVar4) {
              local_3c = (double)CONCAT44(iVar4,0x6b8517);
              FUN_00406a34(local_8 + 0x118,PTR_DAT_00699ff4,1);
            }
          }
          else if (iVar6 < iVar4 + 1) {
            local_3c = (double)CONCAT44(iVar4 + 1,0x6b84f4);
            FUN_00406a34(local_8 + 0x118,PTR_DAT_00699ff4,1);
          }
          if ((iVar5 == 0) && (0 < iVar4)) {
            iVar4 = iVar4 + -1;
            iVar5 = 100;
          }
          local_3c = (double)CONCAT44(0x6b8539,(undefined4)local_3c);
          iVar6 = FUN_00406858(*(undefined4 *)(*(int *)(local_8 + 0x118) + iVar4 * 4));
          if (iVar6 < iVar5) {
            local_3c = (double)CONCAT44(iVar5,0x6b855c);
            FUN_00406a34(*(int *)(local_8 + 0x118) + iVar4 * 4,PTR_DAT_00699ed8,1);
          }
          iVar5 = iVar5 + -1;
          local_3c = (double)CONCAT44(0x6b856d,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
          local_3c = (double)CONCAT44(0x6b8578,(undefined4)local_3c);
          FUN_005ecadc(uVar3,local_10,&local_2c);
          local_3c = (double)CONCAT44(0x6b8585,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_2c + 0x34))(local_2c,&DAT_006b8c70);
          *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + iVar5 * 0x28) = uVar3;
          local_3c = (double)CONCAT44(0x6b85a4,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
          local_3c = (double)CONCAT44(0x6b85af,(undefined4)local_3c);
          FUN_005ecadc(uVar3,local_10,&local_30);
          local_3c = (double)CONCAT44(0x6b85bc,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_30 + 0x34))(local_30,u_status_006b8c7c);
          *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 4 + iVar5 * 0x28) =
               uVar3;
          local_3c = (double)CONCAT44(0x6b85dc,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
          local_3c = (double)CONCAT44(0x6b85e7,(undefined4)local_3c);
          FUN_005ecadc(uVar3,local_10,&local_34);
          local_3c = (double)CONCAT44(0x6b85f4,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_34 + 0x34))(local_34,u_type_006b8c60);
          *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x10 + iVar5 * 0x28) =
               uVar3;
          iVar6 = *(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x10 + iVar5 * 0x28);
          if (iVar6 - 1U < 4) {
            *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x14 + iVar5 * 0x28) =
                 *(undefined4 *)
                  (*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x10 + iVar5 * 0x28);
          }
          else if (iVar6 == 5) {
            *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x18 + iVar5 * 0x28) =
                 1;
          }
          else if (iVar6 == 6) {
            *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x18 + iVar5 * 0x28) =
                 2;
          }
          else if (iVar6 == 7) {
            *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x18 + iVar5 * 0x28) =
                 3;
          }
          iVar6 = *(int *)(local_8 + 0x124);
          if ((0 < iVar6) &&
             (*(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 4 + iVar5 * 0x28) == 0)) {
            iVar10 = *(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x18 + iVar5 * 0x28)
            ;
            if (iVar10 == 1) {
              local_3c._4_4_ = (int)&local_3c + 4;
              local_48 = *(undefined4 *)
                          (*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + iVar5 * 0x28);
              local_44 = (uint)local_44._1_3_ << 8;
              local_3c._0_4_ = 0x6b8721;
              local_40 = iVar6;
              FUN_0040e878(&LAB_006b8c94,&local_48,1);
              iVar6 = local_3c._4_4_;
              local_3c = (double)CONCAT44(0x6b8733,(undefined4)local_3c);
              FUN_006e23a0(PTR_DAT_006cc7a8,iVar6,0xff);
            }
            else if (iVar10 == 2) {
              local_48 = *(undefined4 *)
                          (*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + iVar5 * 0x28);
              local_44 = (uint)local_44._1_3_ << 8;
              local_3c = (double)CONCAT44(&local_4c,0x6b876e);
              local_40 = iVar6;
              FUN_0040e878(&LAB_006b8cc0,&local_48,1);
              local_3c = (double)CONCAT44(0x6b8780,(undefined4)local_3c);
              FUN_006e23a0(PTR_DAT_006cc7a8,local_4c,0xff);
            }
            else if (iVar10 == 3) {
              local_48 = *(undefined4 *)
                          (*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + iVar5 * 0x28);
              local_44 = (uint)local_44._1_3_ << 8;
              local_3c = (double)CONCAT44(&local_50,0x6b87b8);
              local_40 = iVar6;
              FUN_0040e878(&LAB_006b8cec,&local_48,1);
              local_3c = (double)CONCAT44(0x6b87ca,(undefined4)local_3c);
              FUN_006e23a0(PTR_DAT_006cc7a8,local_50,0xff);
            }
          }
          local_3c = (double)CONCAT44(0x6b87d7,(undefined4)local_3c);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
          local_3c = (double)CONCAT44(0x6b87e2,(undefined4)local_3c);
          FUN_005ecadc(uVar3,local_10,&local_54);
          local_3c = (double)CONCAT44(0x6b87ef,(undefined4)local_3c);
          iVar6 = (**(code **)(*local_54 + 0x34))(local_54,u_stamp_006b8d14);
          if (extraout_EDX_00 == 0 && iVar6 == 0) {
            iVar6 = *(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4);
            *(undefined4 *)(iVar6 + 8 + iVar5 * 0x28) = 0;
            *(undefined4 *)(iVar6 + 0xc + iVar5 * 0x28) = 0;
          }
          else {
            iVar6 = *(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x18 + iVar5 * 0x28);
            if (iVar6 == 1) {
              local_3c = (double)CONCAT44(0x6b882f,(undefined4)local_3c);
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
              local_3c = (double)CONCAT44(0x6b883a,(undefined4)local_3c);
              FUN_005ecadc(uVar3,local_10,&local_58);
              local_3c = (double)CONCAT44(0x6b8847,(undefined4)local_3c);
              uVar3 = (**(code **)(*local_58 + 0x34))(local_58,u_stamp_006b8d14);
              local_3c = (double)CONCAT44(extraout_EDX_01,uVar3);
              local_40 = 0x6b8853;
              FUN_006cdb5c(PTR_DAT_006cc700);
              local_3c = (double)in_ST0;
              local_40 = 0;
              local_44 = 0x3d;
              local_48 = 0x6b8863;
              in_ST0 = in_ST2;
              in_ST2 = in_ST4;
              in_ST4 = in_ST6;
              in_ST6 = in_ST7;
              FUN_004ad774();
              *(double *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 8 + iVar5 * 0x28) =
                   (double)in_ST1;
              in_ST1 = in_ST3;
              in_ST3 = in_ST5;
              in_ST5 = in_ST7;
              in_ST7 = in_ST6;
            }
            else if (iVar6 == 2) {
              local_3c = (double)CONCAT44(0x6b8889,(undefined4)local_3c);
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
              local_3c = (double)CONCAT44(0x6b8894,(undefined4)local_3c);
              FUN_005ecadc(uVar3,local_10,&local_5c);
              local_3c = (double)CONCAT44(0x6b88a1,(undefined4)local_3c);
              uVar3 = (**(code **)(*local_5c + 0x34))(local_5c,u_stamp_006b8d14);
              local_3c = (double)CONCAT44(extraout_EDX_02,uVar3);
              local_40 = 0x6b88ad;
              FUN_006cdb5c(PTR_DAT_006cc700);
              local_3c = (double)in_ST0;
              local_40 = 0;
              local_44 = 0x97;
              local_48 = 0x6b88c0;
              in_ST0 = in_ST2;
              in_ST2 = in_ST4;
              in_ST4 = in_ST6;
              in_ST6 = in_ST7;
              FUN_004ad774();
              *(double *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 8 + iVar5 * 0x28) =
                   (double)in_ST1;
              in_ST1 = in_ST3;
              in_ST3 = in_ST5;
              in_ST5 = in_ST7;
              in_ST7 = in_ST6;
            }
            else if (iVar6 == 3) {
              local_3c = (double)CONCAT44(0x6b88e3,(undefined4)local_3c);
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_land_006b8c50);
              local_3c = (double)CONCAT44(0x6b88ee,(undefined4)local_3c);
              FUN_005ecadc(uVar3,local_10,&local_60);
              local_3c = (double)CONCAT44(0x6b88fb,(undefined4)local_3c);
              uVar3 = (**(code **)(*local_60 + 0x34))(local_60,u_stamp_006b8d14);
              local_3c = (double)CONCAT44(extraout_EDX_03,uVar3);
              local_40 = 0x6b8907;
              FUN_006cdb5c(PTR_DAT_006cc700);
              local_3c = (double)in_ST0;
              local_40 = 0;
              local_44 = 0x259;
              local_48 = 0x6b891a;
              in_ST0 = in_ST2;
              in_ST2 = in_ST4;
              in_ST4 = in_ST6;
              in_ST6 = in_ST7;
              FUN_004ad774();
              *(double *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 8 + iVar5 * 0x28) =
                   (double)in_ST1;
              in_ST1 = in_ST3;
              in_ST3 = in_ST5;
              in_ST5 = in_ST7;
              in_ST7 = in_ST6;
            }
          }
          *(undefined1 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar4 * 4) + 0x1c + iVar5 * 0x28) = 1
          ;
        }
        local_10 = local_10 + 1;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
    local_3c = (double)CONCAT44(0x6b8977,(undefined4)local_3c);
    iVar8 = FUN_00406858(*(undefined4 *)(local_8 + 0x118));
    if (-1 < iVar8 + -1) {
      iVar5 = 0;
      iVar4 = iVar8;
      do {
        local_3c = (double)CONCAT44(0x6b899d,(undefined4)local_3c);
        iVar6 = FUN_00406858(*(undefined4 *)(*(int *)(local_8 + 0x118) + iVar5 * 4));
        if (-1 < iVar6 + -1) {
          iVar9 = 0;
          iVar10 = iVar6;
          do {
            *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x20 + iVar9 * 0x28) =
                 0;
            if ((*(char *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x1c + iVar9 * 0x28) !=
                 '\0') &&
               (*(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x10 + iVar9 * 0x28) != 0
               )) {
              iVar7 = *(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 4 + iVar9 * 0x28);
              if (iVar7 == 0) {
                iVar7 = -2;
                do {
                  if (iVar7 != 0) {
                    if ((iVar7 + iVar5 < 0) || (iVar8 <= iVar7 + iVar5)) {
                      if (iVar8 <= iVar7 + iVar5) {
                        piVar1 = (int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x20 +
                                        iVar9 * 0x28);
                        *piVar1 = *piVar1 + 1;
                      }
                    }
                    else if (*(char *)(*(int *)(*(int *)(local_8 + 0x118) + (iVar7 + iVar5) * 4) +
                                       0x1c + iVar9 * 0x28) == '\0') {
                      piVar1 = (int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x20 +
                                      iVar9 * 0x28);
                      *piVar1 = *piVar1 + 1;
                    }
                    if ((iVar7 + iVar9 < 0) || (iVar6 <= iVar7 + iVar9)) {
                      if (iVar6 <= iVar7 + iVar9) {
                        piVar1 = (int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x20 +
                                        iVar9 * 0x28);
                        *piVar1 = *piVar1 + 1;
                      }
                    }
                    else if (*(char *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x1c +
                                      (iVar7 + iVar9) * 0x28) == '\0') {
                      piVar1 = (int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x20 +
                                      iVar9 * 0x28);
                      *piVar1 = *piVar1 + 1;
                    }
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 != 3);
              }
              else if (iVar7 - 1U < 2) {
                iVar7 = -1;
                do {
                  if (iVar7 != 0) {
                    if ((-1 < iVar7 + iVar5) && (iVar7 + iVar5 < iVar8)) {
                      if ((*(int *)(*(int *)(*(int *)(local_8 + 0x118) + (iVar7 + iVar5) * 4) + 4 +
                                   iVar9 * 0x28) == 0) &&
                         (iVar2 = *(int *)(*(int *)(*(int *)(local_8 + 0x118) + (iVar7 + iVar5) * 4)
                                           + 0x14 + iVar9 * 0x28),
                         iVar2 <= *(int *)(local_8 + 0x120))) {
                        uVar3 = CONCAT31((int3)((uint)iVar2 >> 8),1);
                      }
                      else {
                        uVar3 = 0;
                      }
                      local_3c = (double)CONCAT44(uVar3,(undefined4)local_3c);
                      *(char *)(*(int *)(*(int *)(local_8 + 0x118) + (iVar7 + iVar5) * 4) + 0x1d +
                               iVar9 * 0x28) = (char)uVar3;
                    }
                    if ((-1 < iVar7 + iVar9) && (iVar7 + iVar9 < iVar6)) {
                      if ((*(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 4 +
                                   (iVar7 + iVar9) * 0x28) == 0) &&
                         (iVar2 = *(int *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x14 +
                                          (iVar7 + iVar9) * 0x28),
                         iVar2 <= *(int *)(local_8 + 0x120))) {
                        uVar3 = CONCAT31((int3)((uint)iVar2 >> 8),1);
                      }
                      else {
                        uVar3 = 0;
                      }
                      local_3c = (double)CONCAT44(uVar3,(undefined4)local_3c);
                      *(char *)(*(int *)(*(int *)(local_8 + 0x118) + iVar5 * 4) + 0x1d +
                               (iVar7 + iVar9) * 0x28) = (char)uVar3;
                    }
                  }
                  iVar7 = iVar7 + 1;
                } while (iVar7 != 2);
              }
            }
            iVar9 = iVar9 + 1;
            iVar10 = iVar10 + -1;
          } while (iVar10 != 0);
        }
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *in_FS_OFFSET = local_34;
  }
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006b8c43;
  local_24 = (int *)0x6b8c0b;
  FUN_00405f54(&local_60,PTR_DAT_005e53f8,4);
  local_24 = (int *)0x6b8c18;
  FUN_00405300(&local_50,2);
  local_24 = (int *)0x6b8c20;
  FUN_004052dc((int)&local_3c + 4);
  local_24 = (int *)0x6b8c33;
  FUN_00405f54(&local_34,PTR_DAT_005e53f8,6);
  local_24 = (int *)0x6b8c3b;
  FUN_00407300(&local_c);
  return;
}

