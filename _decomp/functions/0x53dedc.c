// rea decompile_all
// name: FUN_0053dedc
// address: 0x53dedc
// body: available
// range: 0x53dedc-0x53e538 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053dedc(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int *piVar9;
  int *piVar10;
  int *piVar11;
  byte bVar12;
  int aiStackY_17f4 [1500];
  undefined4 uVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined4 uVar16;
  undefined4 *puVar17;
  undefined *puVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  undefined1 local_40 [16];
  undefined1 local_30 [16];
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14 [4];
  
  bVar12 = 0;
  local_18 = *param_1;
  local_14[0] = param_1[1];
  local_14[1] = param_1[2];
  local_14[2] = param_1[3];
  piVar9 = (int *)(param_4 + -0x18);
  iVar2 = FUN_0052cf8c(*piVar9);
  *(int *)(param_4 + -0x1c) =
       iVar2 + *(int *)(*(int *)(*(int *)(param_4 + -0x14) + 0xc4) + 0x40) + local_18;
  local_14[3] = 0x1fffffff;
  if (*(char *)(*piVar9 + 0x14) == '\0') {
LAB_0053df39:
    iVar2 = *(int *)(*piVar9 + 0xa8);
  }
  else {
    cVar1 = (**(code **)(**(int **)(*(int *)(param_4 + -0x14) + 0x264) + 0x50))();
    if (cVar1 == '\0') goto LAB_0053df39;
    iVar2 = FUN_0052ceb0(*piVar9);
    if (iVar2 == 0) {
      iVar2 = *(int *)(*piVar9 + 0x2c);
      iVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0x14) + 0xc0));
      if (*(char *)(*(int *)(iVar3 + 0x80) + 6) != '\0') {
        if (*(int *)(param_4 + -0x20) < 0) {
          iVar3 = FUN_0053d384(*(undefined4 *)(param_4 + -0x14));
          if (iVar3 < 0) {
            local_14[3] = 0xffffff;
          }
          else {
            iVar3 = FUN_0053d384(*(undefined4 *)(param_4 + -0x14));
            iVar5 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0x14) + 0xc0));
            local_14[3] = *(undefined4 *)(*(int *)(iVar5 + 0x7894) + 0xa0 + iVar3 * 300);
          }
        }
        else {
          iVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0x14) + 0xc0));
          local_14[3] = *(undefined4 *)
                         (*(int *)(iVar3 + 0x7894) + 0xa0 + *(int *)(param_4 + -0x20) * 300);
        }
      }
    }
    else if (iVar2 == 1) {
      iVar2 = *(int *)(*piVar9 + 0xa4);
    }
    else {
      iVar2 = *(int *)(*piVar9 + 0xac);
    }
  }
  if (iVar2 < 0) {
    iVar2 = *(int *)(*piVar9 + 0x2c);
  }
  iVar3 = *(int *)(*(int *)(*(int *)(param_4 + -0x14) + 0xc4) + 100);
  if (iVar3 != 0) {
    iVar3 = FUN_00467978(iVar3);
    cVar1 = FUN_0055a91c(iVar2,0,iVar3 + -1);
    if (cVar1 != '\0') {
      uVar4 = *(int *)(*piVar9 + 0x58) -
              *(int *)(*(int *)(*(int *)(*(int *)(param_4 + -0x14) + 0xc4) + 100) + 0x30);
      iVar3 = (int)uVar4 >> 1;
      if (iVar3 < 0) {
        iVar3 = iVar3 + (uint)((uVar4 & 1) != 0);
      }
      *(int *)(param_4 + -0x24) = iVar3 + local_14[0];
      uVar6 = *(undefined4 *)(*(int *)(*(int *)(param_4 + -0x14) + 0xc4) + 100);
      cVar1 = FUN_00404544(uVar6,PTR_PTR_004d274c);
      if (cVar1 == '\0') {
        uVar19 = *(undefined4 *)(param_4 + -0x24);
        uVar16 = 1;
        uVar20 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x28));
        FUN_00467e90(uVar6,uVar20,*(undefined4 *)(param_4 + -0x1c),uVar16,iVar2,uVar19);
      }
      else {
        FUN_004d2928(uVar6,*(undefined4 *)(param_4 + -0x28),*(undefined4 *)(param_4 + -0x1c),
                     &local_20,0,1,0,local_14[3],0,iVar2,*(undefined4 *)(param_4 + -0x24));
      }
      *(int *)(param_4 + -0x1c) =
           *(int *)(param_4 + -0x1c) +
           (uint)(*(int *)(*piVar9 + 0x20) != 0) * *(int *)(*piVar9 + 0x6c) +
           *(int *)(*(int *)(*(int *)(*(int *)(param_4 + -0x14) + 0xc4) + 100) + 0x34);
      goto LAB_0053e262;
    }
  }
  if (*(int **)(*piVar9 + 0x10) != (int *)0x0) {
    cVar1 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x1c))();
    if (cVar1 == '\0') {
      iVar2 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x20))();
      uVar4 = *(int *)(*piVar9 + 0x58) - iVar2;
      iVar2 = (int)uVar4 >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((uVar4 & 1) != 0);
      }
      *(int *)(param_4 + -0x24) = iVar2 + local_14[0];
      (**(code **)(**(int **)(*piVar9 + 0x10) + 0x3c))
                (*(int **)(*piVar9 + 0x10),CONCAT31((int3)((uint)(iVar2 + local_14[0]) >> 8),1));
      uVar6 = *(undefined4 *)(*piVar9 + 0x10);
      uVar19 = FUN_0043b8dc(uVar6);
      uVar19 = FUN_00436e38(uVar19,0,0);
      FUN_0043ca54(uVar6,uVar19);
      cVar1 = FUN_0043b9c8(*(undefined4 *)(*piVar9 + 0x10));
      if (cVar1 == '\a') {
        uVar6 = *(undefined4 *)(*piVar9 + 0x10);
        uVar8 = 0;
        uVar7 = 0;
        uVar16 = 0;
        iVar2 = local_14[3];
        puVar18 = PTR_DAT_00786d20;
        uVar19 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x20))();
        puVar15 = local_30;
        uVar20 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x2c))();
        FUN_00407b64(0,0,uVar20,puVar15,uVar19);
        puVar15 = local_30;
        iVar3 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x20))();
        iVar3 = iVar3 + *(int *)(param_4 + -0x24);
        puVar14 = local_40;
        iVar5 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x2c))();
        FUN_00407b64(*(undefined4 *)(param_4 + -0x1c),*(undefined4 *)(param_4 + -0x24),
                     iVar5 + *(int *)(param_4 + -0x1c),puVar14,iVar3);
        FUN_005135c4(local_40,puVar15,*(undefined4 *)(param_4 + -0x28),uVar16,uVar7,iVar2,uVar8,
                     puVar18,uVar6);
      }
      else {
        uVar6 = *(undefined4 *)(*piVar9 + 0x10);
        uVar19 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x28));
        FUN_00436824(uVar19,*(undefined4 *)(param_4 + -0x1c),*(undefined4 *)(param_4 + -0x24),uVar6)
        ;
      }
      iVar2 = (**(code **)(**(int **)(*piVar9 + 0x10) + 0x2c))();
      *(int *)(param_4 + -0x1c) =
           *(int *)(param_4 + -0x1c) +
           iVar2 + (uint)(*(int *)(*piVar9 + 0x20) != 0) * *(int *)(*piVar9 + 0x6c);
    }
  }
LAB_0053e262:
  piVar10 = (int *)(param_4 + -0xc + (uint)bVar12 * -8);
  *(int *)(param_4 + -0x10) = local_18;
  piVar11 = piVar10 + (uint)bVar12 * -2 + 1;
  *piVar10 = local_14[(uint)bVar12 * -2];
  *piVar11 = local_14[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
  piVar11[(uint)bVar12 * -2 + 1] =
       (local_14 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
  *(undefined4 *)(param_4 + -0x10) = *(undefined4 *)(param_4 + -0x1c);
  *(undefined4 *)(param_4 + -0x2c) = 0x8020;
  if (*(int *)(*piVar9 + 0x20) == 0) {
    *(undefined4 *)(param_4 + -0x38) = 0;
    *(undefined4 *)(param_4 + -0x34) = 0;
  }
  else {
    FUN_00405374(param_4 + -0x30,*(undefined4 *)(*piVar9 + 0x20));
    uVar20 = 0;
    uVar19 = 0x7fffffff;
    puVar17 = &local_20;
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x28));
    uVar6 = FUN_00435d74(*(undefined4 *)(iVar2 + 0xc));
    FUN_0051706c(uVar6,*(undefined4 *)(param_4 + -0x30),0,puVar17,uVar19,uVar20);
    *(undefined4 *)(param_4 + -0x38) = local_20;
    *(undefined4 *)(param_4 + -0x34) = local_1c;
    *(int *)(param_4 + -0x24) = *(int *)(*piVar9 + 0x58) - *(int *)(param_4 + -0x34);
    iVar2 = (int)*(uint *)(param_4 + -0x24) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((*(uint *)(param_4 + -0x24) & 1) != 0);
    }
    *(int *)(param_4 + -0xc) = iVar2 + local_14[0];
    *(int *)(param_4 + -4) = *(int *)(param_4 + -4) + *(int *)(param_4 + -0x34);
    if (*(int *)(param_4 + -0x3c) != 0) {
      uVar6 = FUN_0040579c(*(undefined4 *)(param_4 + -0x30),param_4,param_4,
                           *(int *)(*piVar9 + 0x70) + 0x20,*(undefined4 *)(param_4 + -0x40),
                           *(undefined4 *)(param_4 + -0x3c),0xf,*(undefined4 *)(param_4 + -0x2c));
      FUN_00510e70(*(undefined4 *)(param_4 + -0x28),uVar6,param_4 + -0x10);
    }
    uVar6 = (**(code **)(**(int **)(*(int *)(param_4 + -0x14) + 0x264) + 0x50))();
    uVar19 = FUN_0040579c(*(undefined4 *)(param_4 + -0x30));
    FUN_005234e0(*(undefined4 *)(param_4 + -0x28),uVar19,uVar6);
  }
  if ((*(byte *)(*piVar9 + 0x30) < 2) && (*(int *)(*piVar9 + 100) != 0)) {
    *(uint *)(param_4 + -0x10) =
         *(int *)(param_4 + -0x10) + *(int *)(param_4 + -0x38) + 1 +
         (uint)(*(byte *)(*piVar9 + 0x30) == 1) * 3;
    FUN_00405374(param_4 + -0x30,&DAT_0053e544);
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x28));
    FUN_00435f88(*(undefined4 *)(iVar2 + 0xc),s_Marlett_0053e550);
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x28));
    FUN_00436090(*(undefined4 *)(iVar2 + 0xc),1);
    uVar20 = 0;
    uVar19 = 0x7fffffff;
    puVar17 = &local_20;
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x28));
    uVar6 = FUN_00435d74(*(undefined4 *)(iVar2 + 0xc));
    FUN_0051706c(uVar6,*(undefined4 *)(param_4 + -0x30),0,puVar17,uVar19,uVar20);
    *(undefined4 *)(param_4 + -0x38) = local_20;
    *(undefined4 *)(param_4 + -0x34) = local_1c;
    *(int *)(param_4 + -0x24) = *(int *)(*piVar9 + 0x58) - *(int *)(param_4 + -0x34);
    iVar2 = (int)*(uint *)(param_4 + -0x24) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((*(uint *)(param_4 + -0x24) & 1) != 0);
    }
    *(int *)(param_4 + -0xc) = iVar2 + local_14[0];
    *(int *)(param_4 + -4) = *(int *)(param_4 + -4) + *(int *)(param_4 + -0x34);
    if (*(int *)(param_4 + -0x3c) != 0) {
      uVar6 = FUN_0040579c(*(undefined4 *)(param_4 + -0x30),param_4,param_4,
                           *(int *)(*piVar9 + 0x70) + 0x20,*(undefined4 *)(param_4 + -0x40),
                           *(undefined4 *)(param_4 + -0x3c),0xf,*(undefined4 *)(param_4 + -0x2c));
      FUN_00510e70(*(undefined4 *)(param_4 + -0x28),uVar6,param_4 + -0x10);
    }
    iVar2 = param_4 + -0x10;
    uVar6 = *(undefined4 *)(param_4 + -0x2c);
    uVar19 = *(undefined4 *)(param_4 + -0x20);
    uVar20 = *(undefined4 *)(param_4 + -0x44);
    uVar16 = *(undefined4 *)(param_4 + -0x48);
    uVar13 = 0;
    uVar7 = (**(code **)(**(int **)(*(int *)(param_4 + -0x14) + 0x264) + 0x50))();
    uVar8 = FUN_0040579c(*(undefined4 *)(param_4 + -0x30));
    FUN_005234e0(*(undefined4 *)(param_4 + -0x28),uVar8,uVar7,uVar13,uVar16,uVar20,uVar19,uVar6,
                 iVar2);
  }
  return;
}

