// rea decompile_all
// name: FUN_00748d70
// address: 0x748d70
// body: available
// range: 0x748d70-0x749451 inclusive
// range: 0x74947e-0x749e22 inclusive
// range: 0x749e2d-0x749e4a inclusive
// range: 0x749e7d-0x749ed4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x748d94 (push 0x749ed5 followed by fs-segment stack chaining); handler 0x749ed5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x748db8 (push 0x749e4b followed by fs-segment stack chaining); handler 0x749e4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x748ddd (push 0x749e23 followed by fs-segment stack chaining); handler 0x749e23 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00748d70(int param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar13;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined *local_90;
  undefined4 local_8c;
  undefined *local_88;
  undefined4 local_84;
  undefined *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int *local_70;
  undefined4 local_6c;
  undefined1 *local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 *local_5c;
  undefined *local_58;
  undefined1 *local_54;
  undefined1 *local_50;
  undefined1 auStack_4c [8];
  undefined1 *puStack_44;
  undefined4 uStack_40;
  uint *local_3c;
  undefined1 *local_38;
  uint local_34;
  undefined4 *local_30;
  undefined1 *local_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined4 uStack_20;
  int local_c;
  undefined1 local_8 [4];
  
  local_2c = local_8 + 4;
  iVar9 = 0x11;
  do {
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  local_24 = &LAB_00749ed5;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_28;
  uStack_20 = (undefined1 *)((uint)(local_8 + 4) & 0xffffff);
  uStack_40 = (uint)(ushort)uStack_40;
  local_50 = (undefined1 *)0x0;
  local_30 = (undefined4 *)&LAB_00749e4b;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_34;
  local_38 = (undefined1 *)0x748dc0;
  local_50 = (undefined1 *)FUN_006ebd64();
  local_38 = (undefined1 *)0x748dcf;
  iVar9 = FUN_006549a0(PTR_DAT_006542d8,1);
  local_3c = (uint *)&LAB_00749e23;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_40;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = uStack_40;
    local_38 = (undefined1 *)0x748e05;
    FUN_00404cfc(0,uStack_40,local_8 + 4);
    uVar3 = (uint)uStack_20;
    *in_FS_OFFSET = uStack_28;
    uStack_20 = &LAB_00749edc;
    local_24 = (undefined1 *)0x749e9a;
    FUN_00405300(&local_90,7,uVar3);
    local_24 = (undefined1 *)0x749ea2;
    FUN_004059e8(&local_74);
    local_24 = (undefined1 *)0x749eaa;
    FUN_00407300(&local_70);
    local_24 = (undefined1 *)0x749eb2;
    FUN_004059e8(&local_6c);
    local_24 = (undefined1 *)0x749ebf;
    FUN_00405300(&local_68,2);
    local_24 = (undefined1 *)0x749ec7;
    FUN_004059e8(&local_60);
    local_24 = (undefined1 *)0x749ed4;
    FUN_00405300(&local_5c,3);
    return;
  }
  puStack_44 = (undefined1 *)0x748e18;
  local_38 = local_8 + 4;
  iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
  if (-1 < iVar5 + -1) {
    local_c = 0;
    do {
      if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\x02') {
        puStack_44 = (undefined1 *)0x748e41;
        FUN_00746c38(param_1);
        uStack_20 = (undefined1 *)CONCAT13(1,(undefined3)uStack_20);
        break;
      }
      local_c = local_c + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if (uStack_20._3_1_ != '\0') {
    puStack_44 = (undefined1 *)0x748e5a;
    FUN_006ff420(param_1);
    if (local_50[5] != '\0') {
      if (*(int *)(param_1 + 0x3c) == 0) {
        if (119999 < *(uint *)(param_1 + 0x38)) goto LAB_00748ea2;
      }
      else if (-1 < *(int *)(param_1 + 0x3c)) goto LAB_00748ea2;
      puStack_44 = (undefined1 *)0x748e86;
      local_3c = (uint *)FUN_007087d8(param_1,0x17c5);
      if (local_3c != (uint *)0x0) {
        puStack_44 = (undefined1 *)0x748ea2;
        FUN_00747164(param_1,0x17c5,local_3c[2]);
      }
    }
  }
LAB_00748ea2:
  puStack_44 = (undefined1 *)0x748eb0;
  iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
  if (-1 < iVar5 + -1) {
    local_c = 0;
    do {
      if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\x03') {
        puStack_44 = (undefined1 *)0x748ed9;
        FUN_00746fa8(param_1);
        break;
      }
      local_c = local_c + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if (local_50[5] != '\0') {
    puStack_44 = (undefined1 *)0x748efc;
    iVar5 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 0x30));
    if (-1 < iVar5 + -1) {
      local_24 = (undefined1 *)0x0;
      do {
        local_30 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 0x30) + (int)local_24 * 4);
        iVar12 = local_30[2];
        if ((iVar12 < 0x1f) && (iVar12 != 0)) {
          puStack_44 = (undefined1 *)0x748f42;
          cVar4 = FUN_007473a8(param_1,*local_30,iVar12 - local_30[3]);
          if (cVar4 != '\0') {
            uStack_40._0_3_ = CONCAT12(1,(ushort)uStack_40);
          }
        }
        local_24 = local_24 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    if (uStack_40._2_1_ != '\0') {
      uStack_40._0_3_ = (uint3)(ushort)uStack_40;
      puStack_44 = (undefined1 *)0x748f62;
      FUN_006fc5f0(param_1);
    }
    iVar12 = 0;
    puStack_44 = (undefined1 *)0x748f72;
    iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < iVar5 + -1) {
      local_c = 0;
      do {
        puStack_44 = (undefined1 *)0x748f97;
        iVar12 = FUN_0043db50(iVar12,*(undefined4 *)
                                      (*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68));
        local_c = local_c + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    local_2c = (undefined1 *)0x0;
    uStack_28 = uStack_28 & 0xffffff;
    if (0 < iVar12) {
      puStack_44 = (undefined1 *)0x748fbd;
      iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
      if (-1 < iVar5 + -1) {
        local_c = 0;
        fVar13 = in_ST1;
        do {
          in_ST1 = fVar13;
          if (iVar12 == *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)) {
            if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) != '\x01') {
              uStack_28 = CONCAT13(1,(undefined3)uStack_28);
              local_2c = *(undefined1 **)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68);
              break;
            }
            puStack_44 = *(undefined1 **)(*(int *)(param_1 + 0xa4) + 0x54 + local_c * 0x68);
            auStack_4c._4_4_ = *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x50 + local_c * 0x68);
            local_50 = (undefined1 *)
                       ((*(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x58)
                        - *(int *)(*(int *)(param_1 + 0xa4) + 0x10 + local_c * 0x68)) *
                       *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x70));
            auStack_4c._0_4_ = (int)local_50 >> 0x1f;
            local_54 = (undefined1 *)0x749066;
            in_ST1 = in_ST3;
            in_ST3 = in_ST5;
            in_ST5 = in_ST7;
            FUN_004ad774();
            auStack_4c = (undefined1  [8])(double)in_ST0;
            puStack_44 = (undefined1 *)0x749074;
            in_ST0 = in_ST2;
            in_ST2 = in_ST4;
            in_ST4 = in_ST6;
            in_ST6 = in_ST5;
            FUN_006cee98(PTR_DAT_006cc754);
            unique0x0000aa00 = (double)fVar13;
            auStack_4c._0_4_ = auStack_4c._4_4_;
            local_50 = (undefined1 *)auStack_4c._4_4_;
            local_54 = (undefined1 *)0x749086;
            in_ST7 = in_ST6;
            cVar4 = FUN_004ad3b4();
            if (cVar4 != '\0') {
              uStack_28 = CONCAT13(1,(undefined3)uStack_28);
              local_2c = *(undefined1 **)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68);
              break;
            }
          }
          local_c = local_c + 1;
          iVar5 = iVar5 + -1;
          fVar13 = in_ST1;
        } while (iVar5 != 0);
      }
      if (uStack_28._3_1_ == '\0') {
        puStack_44 = (undefined1 *)0x7490c4;
        iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
        if (-1 < iVar5 + -1) {
          local_c = 0;
          do {
            fVar13 = in_ST1;
            if (0 < *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)) {
              if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) != '\x01') {
                uStack_28 = CONCAT13(1,(undefined3)uStack_28);
                local_2c = *(undefined1 **)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68);
                break;
              }
              puStack_44 = *(undefined1 **)(*(int *)(param_1 + 0xa4) + 0x54 + local_c * 0x68);
              auStack_4c._4_4_ = *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x50 + local_c * 0x68);
              local_50 = (undefined1 *)
                         ((*(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x58
                                   ) - *(int *)(*(int *)(param_1 + 0xa4) + 0x10 + local_c * 0x68)) *
                         *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x70))
              ;
              auStack_4c._0_4_ = (int)local_50 >> 0x1f;
              local_54 = (undefined1 *)0x74916e;
              fVar13 = in_ST3;
              in_ST3 = in_ST5;
              in_ST5 = in_ST7;
              FUN_004ad774();
              auStack_4c = (undefined1  [8])(double)in_ST0;
              puStack_44 = (undefined1 *)0x74917c;
              in_ST0 = in_ST2;
              in_ST2 = in_ST4;
              in_ST4 = in_ST6;
              in_ST6 = in_ST5;
              FUN_006cee98(PTR_DAT_006cc754);
              unique0x0000aa00 = (double)in_ST1;
              auStack_4c._0_4_ = auStack_4c._4_4_;
              local_50 = (undefined1 *)auStack_4c._4_4_;
              local_54 = (undefined1 *)0x74918e;
              in_ST7 = in_ST6;
              cVar4 = FUN_004ad3b4();
              if (cVar4 != '\0') {
                uStack_28 = CONCAT13(1,(undefined3)uStack_28);
                local_2c = *(undefined1 **)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68);
                break;
              }
            }
            local_c = local_c + 1;
            iVar5 = iVar5 + -1;
            in_ST1 = fVar13;
          } while (iVar5 != 0);
        }
      }
    }
    puStack_44 = (undefined1 *)0x7491c2;
    iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < iVar5 + -1) {
      local_c = 0;
      do {
        if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\0') {
          if ((*(char *)(*(int *)PTR_DAT_00786710 + 0x825) != '\0') &&
             (*(int *)(*(int *)PTR_DAT_00786710 + 0x82c) ==
              *(int *)(*(int *)(param_1 + 0xa4) + local_c * 0x68))) {
            puStack_44 = (undefined1 *)0x749230;
            cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                               u_NCToday_FreshTimeExp_00749eec);
            if (cVar4 == '\0') goto LAB_00749321;
          }
          if (local_50[0xb] == '\0') {
            auStack_4c._4_4_ = (undefined *)0x749256;
            puStack_44 = local_8 + 4;
            cVar4 = FUN_00748cd8(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
            if (cVar4 == '\0') {
              auStack_4c._4_4_ = (undefined *)0x749274;
              puStack_44 = local_8 + 4;
              FUN_00748c8c(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
            }
          }
          else if (uStack_28._3_1_ == '\0') {
            if (0 < iVar12) {
              puStack_44 = (undefined1 *)0x7492f1;
              FUN_006d28f8(PTR_DAT_006cc754,&DAT_00749f20,0);
            }
            auStack_4c._4_4_ = (undefined *)0x749306;
            puStack_44 = local_8 + 4;
            cVar4 = FUN_00748cd8(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
            if (cVar4 == '\0') {
              auStack_4c._4_4_ = (undefined *)0x749320;
              puStack_44 = local_8 + 4;
              FUN_00748c8c(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
            }
          }
          else if (*(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68) < (int)local_2c) {
            auStack_4c._4_4_ = (undefined *)0x7492a7;
            puStack_44 = local_8 + 4;
            FUN_00748c8c(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
          }
          else {
            auStack_4c._4_4_ = (undefined *)0x7492bf;
            puStack_44 = local_8 + 4;
            cVar4 = FUN_00748cd8(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
            if (cVar4 == '\0') {
              auStack_4c._4_4_ = (undefined *)0x7492d9;
              puStack_44 = local_8 + 4;
              FUN_00748c8c(*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68));
            }
          }
        }
LAB_00749321:
        local_c = local_c + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  if (*(char *)(param_1 + 0x155) == '\0') {
    puStack_44 = (undefined1 *)0x749348;
    iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < iVar5 + -1) {
      local_c = 0;
      do {
        *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = 0;
        local_c = local_c + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    puStack_44 = (undefined1 *)0x749375;
    FUN_0074ab88(param_1);
    puStack_44 = (undefined1 *)0x74937d;
    FUN_0071ea80(param_1);
    puStack_44 = (undefined1 *)0x749385;
    FUN_0071f188(param_1);
    puStack_44 = (undefined1 *)0x749393;
    FUN_00406858(*(undefined4 *)(param_1 + 0x284));
    puStack_44 = (undefined1 *)0x749398;
    iVar12 = FUN_00403acc();
    iVar5 = 0;
    puStack_44 = (undefined1 *)0x7493ae;
    iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < iVar6 + -1) {
      local_c = 0;
      do {
        iVar10 = *(int *)(*(int *)(param_1 + 0xa4) + local_c * 0x68);
        if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\0') {
          puStack_44 = (undefined1 *)0x7493f1;
          FUN_006ebd88(iVar9,iVar10);
          if (*(char *)(iVar9 + 5) != '\0') {
            if ((*(char *)(*(int *)PTR_DAT_00786710 + 0x825) != '\0') &&
               (*(int *)(*(int *)PTR_DAT_00786710 + 0x82c) == iVar10)) {
              puStack_44 = (undefined1 *)0x749434;
              cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                                 u_NCToday_FreshTimeExp_00749eec);
              if (cVar4 == '\0') goto LAB_007499b2;
            }
            switch(*(undefined4 *)(iVar9 + 8)) {
            case 0:
              auStack_4c._4_4_ = 0x7494c0;
              puStack_44 = local_8 + 4;
              uVar7 = FUN_00747c6c(*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                                  );
              *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              auStack_4c._4_4_ = (undefined *)0x7494d7;
              puStack_44 = local_8 + 4;
              FUN_00748628();
              break;
            case 1:
              puStack_44 = (undefined1 *)0x7494ef;
              uVar7 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(iVar9 + 0xc));
              *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              auStack_4c._4_4_ = (undefined *)0x749505;
              puStack_44 = local_8 + 4;
              FUN_00748628();
              break;
            case 2:
              puStack_44 = (undefined1 *)0x749523;
              FUN_0071fb28(param_1,*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                          );
              puStack_44 = (undefined1 *)0x749531;
              iVar11 = FUN_00406858(*(undefined4 *)(param_1 + 0x284));
              iVar10 = iVar12;
              if (0 < iVar11) {
                do {
                  local_3c = (uint *)(*(int *)(param_1 + 0x284) + iVar10 * 0xc);
                  local_34 = *local_3c;
                  iVar10 = (iVar10 + 1) % iVar11;
                  if (((*(char *)(local_34 + 0x25) == '\0') ||
                      (*(int *)(local_34 + 0x18) <=
                       *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68))) &&
                     (0 < (int)local_3c[2])) break;
                } while (iVar12 != iVar10);
                if ((local_34 != 0) &&
                   (((*(char *)(local_34 + 0x25) == '\0' ||
                     (*(int *)(local_34 + 0x18) <=
                      *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68))) &&
                    (0 < (int)local_3c[2])))) {
                  *(uint *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = local_34;
                  local_3c[2] = local_3c[2] -
                                (*(int *)(local_34 + 0x58) * *(int *)(local_34 + 0x5c) * 3) / 5;
                }
              }
              iVar11 = *(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68);
              iVar12 = iVar10;
              if ((((iVar11 == 0) || (*(char *)(iVar11 + 0x7d) == '\0')) ||
                  ((*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x25) !=
                    '\0' && (*(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68) <
                             *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x18
                                     ))))) ||
                 (*(int *)(DAT_0078dc08 + 100) <
                  *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x14))) {
                puStack_44 = (undefined1 *)0x749680;
                uVar7 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                     *(undefined4 *)(param_1 + 0x294));
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              }
              break;
            case 3:
              puStack_44 = (undefined1 *)0x7496ad;
              FUN_0071fb28(param_1,*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                          );
              puStack_44 = (undefined1 *)0x7496bb;
              iVar8 = FUN_00406858(*(undefined4 *)(param_1 + 0x28c));
              iVar10 = iVar5;
              iVar11 = iVar12;
              if (iVar8 < 1) {
                puStack_44 = (undefined1 *)0x7497aa;
                iVar10 = FUN_00406858(*(undefined4 *)(param_1 + 0x284));
                if (0 < iVar10) {
                  do {
                    local_3c = (uint *)(*(int *)(param_1 + 0x284) + iVar11 * 0xc);
                    local_34 = *local_3c;
                    iVar11 = (iVar11 + 1) % iVar10;
                    if (((*(char *)(local_34 + 0x25) == '\0') ||
                        (*(int *)(local_34 + 0x18) <=
                         *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68))) &&
                       (0 < (int)local_3c[2])) break;
                  } while (iVar12 != iVar11);
                  if (((local_34 != 0) &&
                      ((*(char *)(local_34 + 0x25) == '\0' ||
                       (*(int *)(local_34 + 0x18) <=
                        *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68))))) &&
                     (0 < (int)local_3c[2])) {
                    *(uint *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = local_34;
                    local_3c[2] = local_3c[2] -
                                  (*(int *)(local_34 + 0x58) * *(int *)(local_34 + 0x5c) * 3) / 5;
                  }
                }
              }
              else {
                do {
                  local_3c = (uint *)(*(int *)(param_1 + 0x28c) + iVar10 * 0xc);
                  local_34 = *(uint *)(*(int *)(param_1 + 0x28c) + iVar10 * 0xc);
                  iVar10 = (iVar10 + 1) % iVar8;
                  if (((*(char *)(local_34 + 0x25) == '\0') ||
                      (*(int *)(local_34 + 0x18) <=
                       *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68))) &&
                     (0 < (int)local_3c[2])) break;
                } while (iVar5 != iVar10);
                iVar5 = iVar10;
                if ((local_34 != 0) &&
                   (((*(char *)(local_34 + 0x25) == '\0' ||
                     (*(int *)(local_34 + 0x18) <=
                      *(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68))) &&
                    (0 < (int)local_3c[2])))) {
                  *(uint *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = local_34;
                  local_3c[2] = local_3c[2] -
                                (*(int *)(local_34 + 0x58) * *(int *)(local_34 + 0x5c) * 3) / 5;
                }
              }
              iVar10 = *(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68);
              iVar12 = iVar11;
              if ((((iVar10 == 0) || (*(char *)(iVar10 + 0x7d) == '\0')) ||
                  ((*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x25) !=
                    '\0' && (*(int *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68) <
                             *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x18
                                     ))))) ||
                 (*(int *)(DAT_0078dc08 + 100) <
                  *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x14))) {
                puStack_44 = (undefined1 *)0x7498f9;
                uVar7 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                     *(undefined4 *)(param_1 + 0x294));
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              }
              break;
            case 4:
              auStack_4c._4_4_ = (undefined *)0x749926;
              puStack_44 = local_8 + 4;
              uVar7 = FUN_00747ecc(*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                                   ,CONCAT31((int3)((uint)*(int *)(param_1 + 0xa4) >> 8),1));
              *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              break;
            case 5:
              auStack_4c._4_4_ = (undefined *)0x749951;
              puStack_44 = local_8 + 4;
              uVar7 = FUN_00747ecc(*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                                   ,0);
              *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              break;
            case 6:
              auStack_4c._4_4_ = (undefined *)0x74997a;
              puStack_44 = local_8 + 4;
              uVar7 = FUN_00748350(*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                                  );
              *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              break;
            case 7:
              auStack_4c._4_4_ = (undefined *)0x749993;
              puStack_44 = local_8 + 4;
              FUN_00748628();
              break;
            case 8:
              auStack_4c._4_4_ = (undefined *)0x74999c;
              puStack_44 = local_8 + 4;
              FUN_00748628();
              break;
            case 9:
              auStack_4c._4_4_ = (undefined *)0x7499a5;
              puStack_44 = local_8 + 4;
              FUN_00748628();
              break;
            case 10:
              auStack_4c._4_4_ = (undefined *)0x749494;
              puStack_44 = local_8 + 4;
              uVar7 = FUN_0074792c(*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14 + local_c * 0x68)
                                  );
              *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) = uVar7;
              break;
            default:
              *(undefined4 *)(iVar9 + 8) = 2;
            }
          }
        }
LAB_007499b2:
        local_c = local_c + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    puStack_44 = (undefined1 *)0x7499c9;
    iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < iVar5 + -1) {
      local_c = 0;
      do {
        iVar12 = *(int *)(*(int *)(param_1 + 0xa4) + local_c * 0x68);
        puStack_44 = (undefined1 *)0x7499fa;
        FUN_006ebd88(iVar9,iVar12);
        if (*(char *)(param_1 + 0x154) != '\0') break;
        if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\0') {
          if (*(char *)(iVar9 + 5) == '\0') {
            puStack_44 = &LAB_00749f60;
            auStack_4c._4_4_ = 0x749a4d;
            FUN_0040d0a8(iVar12 % *(int *)PTR_DAT_007869e0,&local_58);
            auStack_4c._4_4_ = local_58;
            auStack_4c._0_4_ = &LAB_00749f74;
            local_50 = (undefined1 *)0x749a62;
            FUN_0040565c(&local_54,3);
            local_50 = (undefined1 *)0x749a71;
            FUN_006d28f8(PTR_DAT_006cc754,local_54,0);
            local_50 = &LAB_00749f9c;
            local_54 = (undefined1 *)0x749a81;
            FUN_0040d0a8(iVar12,&local_68);
            local_54 = local_68;
            local_58 = &DAT_00749fc4;
            local_5c = (undefined4 *)0x749a96;
            FUN_0040565c(&local_64,3);
            local_5c = (undefined4 *)0x749aa1;
            FUN_00405b74(&local_60,local_64);
            local_5c = &local_60;
            local_60 = 0x749ab0;
            FUN_0040d0a8(iVar12,&local_78);
            local_60 = 0x749abb;
            FUN_00405b74(&local_74,local_78);
            local_60 = 0x749ad0;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_74,&local_70);
            local_60 = 0x749ade;
            (**(code **)(*local_70 + 0x8c))(local_70,&local_6c);
            puVar2 = puStack_44;
            puStack_44 = (undefined1 *)0x749ae7;
            FUN_00405ba0(puVar2,local_6c);
            puStack_44 = (undefined1 *)0x749af2;
            FUN_00405564(&local_5c,local_60);
            puStack_44 = (undefined1 *)0x749b01;
            FUN_006d28f8(PTR_DAT_006cc754,local_5c,0);
          }
          else {
            if ((*(char *)(*(int *)PTR_DAT_00786710 + 0x825) != '\0') &&
               (*(int *)(*(int *)PTR_DAT_00786710 + 0x82c) == iVar12)) {
              puStack_44 = (undefined1 *)0x749b3c;
              cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                                 u_NCToday_FreshTimeExp_00749eec);
              if (cVar4 == '\0') goto LAB_00749d8e;
            }
            puStack_44 = (undefined1 *)0x749b58;
            cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                               u_NCToday_FreshTimeExp_00749eec);
            if (((cVar4 == '\0') && (local_50[6] != '\0')) &&
               (*(char *)(*(int *)PTR_DAT_00786710 + 0x825) == '\0')) {
              puStack_44 = &LAB_00749f60;
              auStack_4c._4_4_ = 0x749b94;
              FUN_0040d0a8(iVar12 % *(int *)PTR_DAT_007869e0,&local_80);
              auStack_4c._4_4_ = local_80;
              auStack_4c._0_4_ = &DAT_00749fd0;
              local_50 = (undefined1 *)0x749ba9;
              FUN_0040565c(&local_7c,3);
              puStack_44 = (undefined1 *)0x749bb8;
              FUN_006d28f8(PTR_DAT_006cc754,local_7c,0);
              puStack_44 = (undefined1 *)0x749bc3;
              FUN_0074b304(param_1,iVar12);
            }
            else {
              if (*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) == 0) {
                if (*(int *)(iVar9 + 8) == 10) {
                  *(undefined1 *)(param_1 + 0x24c) = 1;
                  goto LAB_00749d8e;
                }
                puStack_44 = &LAB_00749f60;
                auStack_4c._4_4_ = 0x749c15;
                FUN_0040d0a8(iVar12 % *(int *)PTR_DAT_007869e0,&local_88);
                auStack_4c._4_4_ = local_88;
                auStack_4c._0_4_ = &LAB_00749fe4;
                local_50 = (undefined1 *)0x749c2d;
                FUN_0040565c(&local_84,3);
                puStack_44 = (undefined1 *)0x749c3f;
                FUN_006d28f8(PTR_DAT_006cc754,local_84,0xff);
                puStack_44 = (undefined1 *)0x749c49;
                FUN_0072bc60(param_1,1);
              }
              puVar1 = *(undefined4 **)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68);
              if (puVar1 != (undefined4 *)0x0) {
                puStack_44 = (undefined1 *)0x749c6e;
                cVar4 = FUN_006fe88c(param_1,*puVar1,0xffffffff);
                if (cVar4 == '\0') {
                  puVar1 = *(undefined4 **)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68);
                  if (*(char *)((int)puVar1 + 0x7d) == '\0') {
                    if (*(char *)(param_1 + 0x24c) == '\0') {
                      puStack_44 = &LAB_00749f60;
                      auStack_4c._4_4_ = 0x749d3c;
                      FUN_0040d0a8(iVar12 % *(int *)PTR_DAT_007869e0,&local_90);
                      auStack_4c._4_4_ = local_90;
                      auStack_4c._0_4_ = &LAB_0074a018;
                      local_50 = *(undefined1 **)
                                  (*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68) + 0x10);
                      local_54 = &LAB_0074a038;
                      local_58 = (undefined *)0x749d6f;
                      FUN_0040565c(&local_8c,5);
                      puStack_44 = (undefined1 *)0x749d84;
                      FUN_006d28f8(PTR_DAT_006cc754,local_8c,0xff);
                      puStack_44 = (undefined1 *)0x749d8e;
                      FUN_0072bc60(param_1,1);
                    }
                  }
                  else {
                    uStack_40._0_3_ = CONCAT12(1,(ushort)uStack_40);
                    uStack_40 = CONCAT13(1,(uint3)uStack_40);
                    puStack_44 = (undefined1 *)0x749cec;
                    FUN_006f94d8(param_1,*puVar1,1);
                    puStack_44 = (undefined1 *)0x749d09;
                    FUN_007469a4(param_1,iVar12,
                                 **(undefined4 **)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68));
                  }
                }
                else {
                  uStack_40._0_3_ = CONCAT12(1,(ushort)uStack_40);
                  uStack_40 = CONCAT13(1,(uint3)uStack_40);
                  puStack_44 = (undefined1 *)0x749c97;
                  FUN_007469a4(param_1,iVar12,
                               **(undefined4 **)(*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68));
                  puStack_44 = (undefined1 *)0x749cb1;
                  local_38 = (undefined1 *)
                             FUN_007003e0(param_1,**(undefined4 **)
                                                    (*(int *)(param_1 + 0xa4) + 8 + local_c * 0x68))
                  ;
                  *(int *)(local_38 + 4) = *(int *)(local_38 + 4) + -1;
                }
              }
            }
          }
        }
LAB_00749d8e:
        local_c = local_c + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  if (local_50[5] != '\0') {
    puStack_44 = (undefined1 *)0x749dae;
    iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < iVar5 + -1) {
      local_c = 0;
      do {
        if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\0') {
          puStack_44 = (undefined1 *)0x749ddc;
          local_38 = (undefined1 *)FUN_007003e0(param_1,0x17c5);
          if ((local_38 != (undefined1 *)0x0) && (0 < *(int *)(local_38 + 4))) {
            puStack_44 = (undefined1 *)0x749e0a;
            cVar4 = FUN_007469a4(param_1,*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68),
                                 0x17c5);
            if (cVar4 != '\0') {
              *(int *)(local_38 + 4) = *(int *)(local_38 + 4) + -1;
            }
          }
        }
        local_c = local_c + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  puVar2 = local_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = local_34;
  local_2c = &DAT_00749e52;
  local_30 = (undefined4 *)0x749e42;
  FUN_004043ac(iVar9,local_34,puVar2);
  local_30 = (undefined4 *)0x749e4a;
  FUN_004043ac(local_50);
  return;
}

