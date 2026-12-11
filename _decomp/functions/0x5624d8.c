// rea decompile_all
// name: FUN_005624d8
// address: 0x5624d8
// body: available
// range: 0x5624d8-0x562a3b inclusive
// range: 0x562a43-0x562cc3 inclusive
// range: 0x562d08-0x562d51 inclusive
// range: 0x562d59-0x562d8b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5624f8 (push 0x562d8c followed by fs-segment stack chaining); handler 0x562d8c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x562555 (push 0x562a3c followed by fs-segment stack chaining); handler 0x562a3c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x562abf (push 0x562d52 followed by fs-segment stack chaining); handler 0x562d52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x562c30 (push 0x562cc4 followed by fs-segment stack chaining); handler 0x562cc4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005624d8(int param_1)

{
  int *piVar1;
  undefined1 **ppuVar2;
  char cVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int *piVar11;
  int *in_FS_OFFSET;
  undefined1 uVar12;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined1 **local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 *local_54 [4];
  undefined4 local_44;
  undefined4 local_40;
  undefined1 **local_3c;
  undefined1 **local_38;
  undefined1 *local_34;
  undefined4 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int *local_c;
  undefined1 *local_8;
  
  local_1c = (undefined1 *)(local_54 + 0x14);
  iVar10 = 0x12;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_20 = &LAB_00562d8c;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = (undefined1 *)0x562503;
  local_8 = (undefined1 *)param_1;
  FUN_00562e74(param_1);
  if (DAT_0078cd44 == (int *)0x0) {
    local_28 = (undefined1 *)0x562a4e;
    iVar10 = (**(code **)(**(int **)((int)local_8 + 0x5c) + 0x14))();
    puVar6 = local_1c;
    if (iVar10 < 1) {
      *in_FS_OFFSET = (int)local_24;
      local_1c = &LAB_00562d93;
      local_20 = (undefined1 *)0x562d76;
      FUN_00405300(&local_94,0x10,puVar6);
      local_20 = (undefined1 *)0x562d83;
      FUN_00405300(&local_44,5);
      local_20 = (undefined1 *)0x562d8b;
      FUN_004052dc(&local_20);
      return;
    }
    local_28 = (undefined1 *)0x562a67;
    local_c = (int *)FUN_0047dac0(PTR_LAB_0047cc00,1,s_2_tmp_00562ddc);
    local_28 = (undefined1 *)0x562a74;
    FUN_0047e018(local_c,1);
    local_28 = (undefined1 *)0x562a82;
    FUN_0047e07c(local_c,*(undefined4 *)((int)local_8 + 0x5c));
    local_28 = (undefined1 *)0x562a8e;
    piVar4 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_28 = (undefined1 *)0x562a9b;
    FUN_0042bab0(piVar4,1);
    local_28 = (undefined1 *)0x562aa7;
    piVar5 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_28 = (undefined1 *)0x562ab4;
    FUN_0042bab0(piVar5,1);
    local_2c = &LAB_00562d52;
    local_30 = (undefined4 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_30;
    local_34 = (undefined1 *)0x562acd;
    local_28 = (undefined1 *)(local_54 + 0x14);
    (**(code **)(*local_c + 0x44))(local_c,piVar4);
    local_34 = (undefined1 *)0x562ad5;
    puVar6 = (undefined1 *)(**(code **)(*piVar4 + 0x14))();
    if (-1 < (int)(puVar6 + -1)) {
      iVar10 = 0;
      local_28 = puVar6;
      do {
        local_34 = (undefined1 *)0x562af7;
        (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_78);
        local_34 = (undefined1 *)0x562b05;
        (**(code **)(*local_c + 0x40))(local_c,local_78,piVar5);
        local_34 = (undefined1 *)0x562b0d;
        puVar6 = (undefined1 *)(**(code **)(*piVar5 + 0x14))();
        if (-1 < (int)(puVar6 + -1)) {
          local_1c = (undefined1 *)0x0;
          local_2c = puVar6;
          do {
            local_34 = &DAT_00562da4;
            local_38 = &local_20;
            local_3c = (undefined1 **)0x562b38;
            (**(code **)(*piVar5 + 0xc))(piVar5,local_1c,&local_7c);
            local_3c = local_7c;
            local_40 = 0x562b4a;
            (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_80);
            ppuVar2 = local_3c;
            local_3c = (undefined1 **)0x562b55;
            (**(code **)*local_c)(local_c,local_80,ppuVar2);
            local_34 = (undefined1 *)0x562b60;
            FUN_0040c978(local_20,&local_84);
            local_34 = (undefined1 *)0x562b6b;
            FUN_00405374(&local_20,local_84);
            local_34 = (undefined1 *)0x562b78;
            iVar7 = FUN_004058e0(&DAT_00562db0,local_20);
            if (iVar7 < 1) {
              local_34 = (undefined1 *)0x562b89;
              iVar7 = FUN_004058e0(s__JPEG_00562dc0,local_20);
              if (0 < iVar7) goto LAB_00562b91;
            }
            else {
LAB_00562b91:
              local_34 = (undefined1 *)0x562b9e;
              iVar7 = FUN_004058e0(&DAT_00562dd0,local_20);
              if (iVar7 < 1) {
                local_34 = (undefined1 *)0x562bb8;
                FUN_004055e8(&local_20,*(undefined4 *)(*(int *)((int)local_8 + 0x7888) + 8),local_20
                            );
              }
              local_34 = (undefined1 *)0x562bc0;
              cVar3 = FUN_0040d7ec(local_20);
              if (cVar3 != '\0') {
                local_34 = (undefined1 *)0x562bd6;
                iVar7 = FUN_00406858(*(undefined4 *)((int)local_8 + 0x7890));
                local_34 = (undefined1 *)(iVar7 + 1);
                local_38 = (undefined1 **)0x562bf6;
                local_24 = local_34;
                FUN_00406a34((int)local_8 + 0x7890,PTR_DAT_004b5edc,1);
                local_30 = (undefined4 *)
                           (*(int *)((int)local_8 + 0x7890) + -0xc + (int)local_24 * 0xc);
                local_34 = (undefined1 *)0x562c1a;
                FUN_004052dc(local_30 + 2);
                local_34 = (undefined1 *)0x562c25;
                FUN_004052dc(local_30 + 1);
                local_38 = (undefined1 **)&LAB_00562cc4;
                local_3c = (undefined1 **)*in_FS_OFFSET;
                *in_FS_OFFSET = (int)&local_3c;
                local_40 = 0x562c3f;
                local_34 = (undefined1 *)(local_54 + 0x14);
                piVar11 = (int *)FUN_00438478(PTR_PTR_004b5bfc,1);
                *local_30 = piVar11;
                local_40 = 0x562c50;
                (**(code **)(*piVar11 + 0x4c))(piVar11,local_20);
                *in_FS_OFFSET = (int)local_3c;
                local_34 = &DAT_00562ccb;
                local_38 = (undefined1 **)0x562c6e;
                (**(code **)(*piVar5 + 0xc))(piVar5,local_1c,&local_8c);
                local_38 = (undefined1 **)0x562c7f;
                FUN_0040c810(local_8c,&local_88);
                local_38 = (undefined1 **)0x562c90;
                FUN_00405330(local_30 + 2,local_88);
                local_38 = (undefined1 **)0x562ca1;
                (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_94);
                local_38 = (undefined1 **)0x562cb2;
                FUN_0040c810(local_94,&local_90);
                local_38 = (undefined1 **)0x562cc3;
                FUN_00405330(local_30 + 1,local_90);
                return;
              }
            }
            local_1c = local_1c + 1;
            local_2c = local_2c + -1;
          } while (local_2c != (undefined1 *)0x0);
        }
        iVar10 = iVar10 + 1;
        local_28 = local_28 + -1;
      } while (local_28 != (undefined1 *)0x0);
    }
    puVar6 = local_28;
    *in_FS_OFFSET = (int)local_30;
    local_28 = (undefined1 *)0x562d59;
    if (piVar5 != (int *)0x0) {
      local_2c = (undefined1 *)0x562d3b;
      FUN_00414340(local_54 + 0x10,local_30,puVar6);
    }
    if (piVar4 != (int *)0x0) {
      local_2c = (undefined1 *)0x562d49;
      FUN_00414340(local_54 + 0x11);
    }
    local_2c = (undefined1 *)0x562d51;
    FUN_00414340(&local_c);
    return;
  }
  local_c = DAT_0078cd44;
  local_28 = (undefined1 *)0x562524;
  piVar4 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_28 = (undefined1 *)0x562531;
  FUN_0042bab0(piVar4,1);
  local_28 = (undefined1 *)0x56253d;
  piVar5 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_28 = (undefined1 *)0x56254a;
  FUN_0042bab0(piVar5,1);
  local_2c = &LAB_00562a3c;
  local_30 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_34 = (undefined1 *)0x562563;
  local_28 = (undefined1 *)(local_54 + 0x14);
  (**(code **)(*local_c + 0x44))(local_c,piVar4);
  local_34 = (undefined1 *)0x56256b;
  puVar6 = (undefined1 *)(**(code **)(*piVar4 + 0x14))();
  if (-1 < (int)(puVar6 + -1)) {
    iVar10 = 0;
    local_28 = puVar6;
    do {
      local_34 = (undefined1 *)0x56258d;
      (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_34);
      puVar6 = local_34;
      local_34 = (undefined1 *)0x56259b;
      (**(code **)(*local_c + 0x40))(local_c,puVar6,piVar5);
      local_34 = (undefined1 *)0x5625a3;
      puVar6 = (undefined1 *)(**(code **)(*piVar5 + 0x14))();
      if (-1 < (int)(puVar6 + -1)) {
        local_1c = (undefined1 *)0x0;
        local_2c = puVar6;
        do {
          local_34 = &DAT_00562da4;
          local_38 = &local_20;
          local_3c = (undefined1 **)0x5625ce;
          (**(code **)(*piVar5 + 0xc))(piVar5,local_1c,&local_38);
          local_3c = local_38;
          local_40 = 0x5625e0;
          (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_3c);
          ppuVar2 = local_3c;
          local_3c = (undefined1 **)0x5625eb;
          (**(code **)*local_c)(local_c,ppuVar2,ppuVar2);
          local_34 = (undefined1 *)0x5625f6;
          FUN_0040c978(local_20,&local_40);
          local_34 = (undefined1 *)0x562601;
          FUN_00405374(&local_20,local_40);
          local_34 = (undefined1 *)0x56260e;
          iVar7 = FUN_004058e0(&DAT_00562db0,local_20);
          if (iVar7 < 1) {
            local_34 = (undefined1 *)0x56261f;
            iVar7 = FUN_004058e0(s__JPEG_00562dc0,local_20);
            if (0 < iVar7) goto LAB_00562627;
          }
          else {
LAB_00562627:
            piVar11 = (int *)0x0;
            if (*(char *)((int)local_8 + 0x7a84) == '\0') {
              local_34 = (undefined1 *)0x5626c1;
              iVar7 = FUN_004058e0(&DAT_00562dd0,local_20);
              if (iVar7 < 1) {
                local_34 = (undefined1 *)0x5626db;
                FUN_004055e8(&local_20,*(undefined4 *)(*(int *)((int)local_8 + 0x7888) + 8),local_20
                            );
              }
              local_34 = (undefined1 *)0x5626e3;
              cVar3 = FUN_0040d7ec(local_20);
              if (cVar3 != '\0') {
                local_34 = (undefined1 *)0x5626f3;
                piVar11 = (int *)FUN_00438478(PTR_PTR_004b5bfc,1);
                local_34 = (undefined1 *)0x5626ff;
                (**(code **)(*piVar11 + 0x4c))(piVar11,local_20);
              }
            }
            else {
              iVar7 = *(int *)(DAT_0078cde8 + 4);
              if (-1 < iVar7 + -1) {
                uVar12 = iVar7 == 0;
                local_24 = (undefined1 *)0x0;
                do {
                  puVar6 = local_24;
                  local_34 = (undefined1 *)0x562667;
                  FUN_0040c810(*(undefined4 *)(*(int *)(DAT_0078cde8 + 8) + (int)local_24 * 0xc),
                               &local_44);
                  local_34 = (undefined1 *)0x562672;
                  FUN_004056e8(local_44,local_20);
                  if ((bool)uVar12) {
                    local_34 = (undefined1 *)0x562680;
                    piVar11 = (int *)FUN_00438478(PTR_PTR_004b5bfc,1);
                    piVar1 = *(int **)(*(int *)(DAT_0078cde8 + 8) + 8 + (int)puVar6 * 0xc);
                    local_34 = (undefined1 *)0x562697;
                    (**(code **)(*piVar1 + 0x14))(piVar1,0,0);
                    local_34 = (undefined1 *)0x5626aa;
                    (**(code **)(*piVar11 + 0x54))
                              (piVar11,*(undefined4 *)
                                        (*(int *)(DAT_0078cde8 + 8) + 8 + (int)puVar6 * 0xc));
                    break;
                  }
                  local_24 = local_24 + 1;
                  iVar7 = iVar7 + -1;
                  uVar12 = iVar7 == 0;
                } while (!(bool)uVar12);
              }
            }
            if (piVar11 != (int *)0x0) {
              local_34 = (undefined1 *)0x56270e;
              iVar7 = (**(code **)(*piVar11 + 0x2c))();
              if (0 < iVar7) {
                local_34 = (undefined1 *)0x562724;
                iVar7 = FUN_00406858(*(undefined4 *)((int)local_8 + 0x7890));
                local_34 = (undefined1 *)(iVar7 + 1);
                local_38 = (undefined1 **)0x562744;
                local_24 = local_34;
                FUN_00406a34((int)local_8 + 0x7890,PTR_DAT_004b5edc,1);
                piVar1 = (int *)(*(int *)((int)local_8 + 0x7890) + -0xc + (int)local_24 * 0xc);
                local_34 = (undefined1 *)0x562762;
                FUN_004052dc(piVar1 + 2);
                local_34 = (undefined1 *)0x56276a;
                FUN_004052dc(piVar1 + 1);
                *piVar1 = (int)piVar11;
                local_34 = (undefined1 *)0x562775;
                iVar7 = (**(code **)(*piVar11 + 0x2c))();
                local_34 = (undefined1 *)0x56277e;
                iVar8 = (**(code **)(*(int *)*piVar1 + 0x20))();
                if (iVar7 * iVar8 < 900000) {
                  local_34 = (undefined1 *)0x56279b;
                  iVar7 = FUN_00406858(*(undefined4 *)((int)local_8 + 0x788c));
                  puVar6 = (undefined1 *)(iVar7 + 1);
                  local_38 = (undefined1 **)0x5627b7;
                  local_34 = puVar6;
                  FUN_00406a34((int)local_8 + 0x788c,PTR_DAT_004b5eb0,1);
                  local_34 = (undefined1 *)0x5627c6;
                  piVar11 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
                  *(int **)(*(int *)((int)local_8 + 0x788c) + -0x38 + (int)puVar6 * 0x38) = piVar11;
                  local_34 = (undefined1 *)0x5627e3;
                  uVar9 = (**(code **)(*(int *)*piVar1 + 0x2c))();
                  local_34 = (undefined1 *)0x5627ec;
                  (**(code **)(*piVar11 + 0x40))(piVar11,uVar9);
                  local_34 = (undefined1 *)0x5627f3;
                  uVar9 = (**(code **)(*(int *)*piVar1 + 0x20))();
                  piVar11 = *(int **)(*(int *)((int)local_8 + 0x788c) + -0x38 + (int)puVar6 * 0x38);
                  local_34 = (undefined1 *)0x56280e;
                  (**(code **)(*piVar11 + 0x34))(piVar11,uVar9);
                  local_34 = (undefined1 *)*piVar1;
                  local_38 = (undefined1 **)0x56282a;
                  uVar9 = FUN_0043b8dc(*(undefined4 *)
                                        (*(int *)((int)local_8 + 0x788c) + -0x38 +
                                        (int)puVar6 * 0x38));
                  local_38 = (undefined1 **)0x562833;
                  FUN_00436824(uVar9,0,0);
                  local_34 = (undefined1 *)0x56284c;
                  cVar3 = FUN_0043b9c8(*(undefined4 *)
                                        (*(int *)((int)local_8 + 0x788c) + -0x38 +
                                        (int)puVar6 * 0x38));
                  if (cVar3 != '\a') {
                    local_34 = (undefined1 *)0x56286f;
                    FUN_0043c8ec(*(undefined4 *)
                                  (*(int *)((int)local_8 + 0x788c) + -0x38 + (int)puVar6 * 0x38),
                                 CONCAT31((int3)((uint)*(int *)((int)local_8 + 0x788c) >> 8),7));
                    local_34 = (undefined1 *)0xff00ff;
                    local_38 = (undefined1 **)0x56288d;
                    local_38 = (undefined1 **)
                               (**(code **)(**(int **)(*(int *)((int)local_8 + 0x788c) + -0x38 +
                                                      (int)puVar6 * 0x38) + 0x20))();
                    local_3c = local_54;
                    local_40 = 0x5628ab;
                    uVar9 = (**(code **)(**(int **)(*(int *)((int)local_8 + 0x788c) + -0x38 +
                                                   (int)puVar6 * 0x38) + 0x2c))();
                    local_40 = 0x5628b6;
                    FUN_00407b64(0,0,uVar9);
                    local_38 = (undefined1 **)0x5628d4;
                    FUN_00523bc4(*(undefined4 *)
                                  (*(int *)((int)local_8 + 0x788c) + -0x38 + (int)puVar6 * 0x38),
                                 local_54,CONCAT31((int3)((uint)*(int *)((int)local_8 + 0x788c) >> 8
                                                         ),0xff));
                  }
                  local_34 = (undefined1 *)0x5628e2;
                  (**(code **)(*piVar5 + 0xc))(piVar5,local_1c,&local_5c);
                  local_34 = (undefined1 *)0x5628ed;
                  FUN_0040c810(local_5c,&local_58);
                  local_34 = (undefined1 *)0x562909;
                  FUN_00405330(*(int *)((int)local_8 + 0x788c) + -0x30 + (int)puVar6 * 0x38,local_58
                              );
                  local_34 = (undefined1 *)0x562917;
                  (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_64);
                  local_34 = (undefined1 *)0x562922;
                  FUN_0040c810(local_64,&local_60);
                  local_34 = (undefined1 *)0x56293e;
                  FUN_00405330(*(int *)((int)local_8 + 0x788c) + -0x34 + (int)puVar6 * 0x38,local_60
                              );
                  *(undefined1 *)(*(int *)((int)local_8 + 0x788c) + -0x14 + (int)puVar6 * 0x38) = 1;
                  *(undefined2 *)(*(int *)((int)local_8 + 0x788c) + -0x1c + (int)puVar6 * 0x38) = 1;
                  *(undefined1 **)(*(int *)((int)local_8 + 0x788c) + -0x10 + (int)local_24 * 0x38) =
                       local_8;
                  if (*piVar1 != 0) {
                    local_34 = (undefined1 *)0x562990;
                    FUN_00414340(piVar1);
                  }
                  local_34 = local_24 + -1;
                  local_38 = (undefined1 **)0x5629ad;
                  FUN_00406a34((int)local_8 + 0x7890,PTR_DAT_004b5edc,1);
                }
                else {
                  local_34 = (undefined1 *)0x5629c0;
                  (**(code **)(*piVar5 + 0xc))(piVar5,local_1c,&local_6c);
                  local_34 = (undefined1 *)0x5629cb;
                  FUN_0040c810(local_6c,&local_68);
                  local_34 = (undefined1 *)0x5629d6;
                  FUN_00405330(piVar1 + 2,local_68);
                  local_34 = (undefined1 *)0x5629e4;
                  (**(code **)(*piVar4 + 0xc))(piVar4,iVar10,&local_74);
                  local_34 = (undefined1 *)0x5629ef;
                  FUN_0040c810(local_74,&local_70);
                  local_34 = (undefined1 *)0x5629fa;
                  FUN_00405330(piVar1 + 1,local_70);
                }
              }
            }
          }
          local_1c = local_1c + 1;
          local_2c = local_2c + -1;
        } while (local_2c != (undefined1 *)0x0);
      }
      iVar10 = iVar10 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != (undefined1 *)0x0);
  }
  puVar6 = local_28;
  *in_FS_OFFSET = (int)local_30;
  local_28 = (undefined1 *)0x562a43;
  if (piVar5 != (int *)0x0) {
    local_2c = (undefined1 *)0x562a2d;
    FUN_00414340(local_54 + 0x10,local_30,puVar6);
  }
  if (piVar4 != (int *)0x0) {
    local_2c = (undefined1 *)0x562a3b;
    FUN_00414340(local_54 + 0x11);
  }
  return;
}

