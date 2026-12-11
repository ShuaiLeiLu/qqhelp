// rea decompile_all
// name: FUN_0056dba8
// address: 0x56dba8
// body: available
// range: 0x56dba8-0x56df78 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056dba8(int param_1,int *param_2,ushort param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  int *piVar12;
  int *piVar13;
  int *piVar14;
  byte bVar15;
  int aiStackY_1858 [1511];
  int iVar16;
  int iVar17;
  undefined1 *puVar18;
  DWORD DVar19;
  undefined1 local_8c [16];
  int local_7c;
  int local_78 [7];
  int local_5c [2];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_24;
  ushort local_1e;
  int *local_1c;
  int local_18;
  int local_14 [4];
  
  bVar15 = 0;
  piVar13 = local_14 + 3;
  local_1e = param_3;
  local_1c = param_2;
  local_14[3] = param_1;
  if (((*(char *)(*(int *)(param_1 + 0x14) + 8) != '\0') ||
      (cVar1 = FUN_0056e41c(param_1,0), cVar1 == '\0')) &&
     (cVar1 = FUN_0056e41c(local_14[3],0), cVar1 != '\0')) {
    iVar2 = FUN_0056d940(local_14[3]);
    iVar2 = FUN_00406858(*(undefined4 *)(iVar2 + 0x7894));
    if (*(int *)(local_14[3] + 0x34) < iVar2) {
      iVar2 = FUN_0056d940(local_14[3]);
      iVar2 = *(int *)(*(int *)(iVar2 + 0x7894) + 0x124 + *(int *)(local_14[3] + 0x34) * 300);
      if (iVar2 < 0) {
        iVar2 = FUN_0056d940(local_14[3]);
        if (*(int *)(*(int *)(iVar2 + 0x7894) + 0x110 + *(int *)(local_14[3] + 0x34) * 300) < 1) {
          return;
        }
        iVar2 = FUN_0056d940(local_14[3]);
        iVar10 = *(int *)(*(int *)(iVar2 + 0x7894) + 0x110 + *(int *)(local_14[3] + 0x34) * 300) +
                 -1;
        iVar2 = FUN_0056d940(local_14[3]);
        if (*(int *)(*(int *)(iVar2 + 0x7898) + 0x34 + iVar10 * 0x3c) == 0) {
          return;
        }
        iVar2 = FUN_0056d940(local_14[3]);
        iVar10 = *(int *)(iVar2 + 0x7898) + iVar10 * 0x3c;
        iVar2 = *(int *)(iVar10 + 0x38);
        FUN_00407b64(*(undefined4 *)(iVar10 + 0x10),*(undefined4 *)(iVar10 + 0x14),
                     *(undefined4 *)(iVar10 + 0x18),&local_18,*(undefined4 *)(iVar10 + 0x1c));
        uVar11 = *(undefined4 *)(iVar10 + 0x30);
        if (iVar2 < 0) {
          return;
        }
      }
      else {
        iVar10 = FUN_0056d940(local_14[3]);
        piVar12 = (int *)(*(int *)(iVar10 + 0x7894) + 0x114 + *(int *)(local_14[3] + 0x34) * 300);
        piVar14 = piVar12 + (uint)bVar15 * -2 + 1;
        local_18 = *piVar12;
        local_14[(uint)bVar15 * -2] = *piVar14;
        local_14[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1] = piVar14[(uint)bVar15 * -2 + 1];
        (local_14 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1] =
             (piVar14 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1];
        iVar10 = FUN_0056d940(*piVar13);
        uVar11 = *(undefined4 *)
                  (*(int *)(iVar10 + 0x7894) + 0x128 + *(int *)(*piVar13 + 0x34) * 300);
      }
      piVar12 = local_1c;
      piVar14 = local_78 + 7;
      for (iVar10 = 0xe; iVar10 != 0; iVar10 = iVar10 + -1) {
        *piVar14 = *piVar12;
        piVar12 = piVar12 + (uint)bVar15 * -2 + 1;
        piVar14 = piVar14 + (uint)bVar15 * -2 + 1;
      }
      if ((local_5c[0] != 0) && (*(int *)(*piVar13 + 0x44) != 0)) {
        if (*(int *)(*piVar13 + 0x44) == 0) {
          cVar1 = FUN_00404544(*(undefined4 *)(*piVar13 + 0x48),PTR_PTR_0052e690);
          if (cVar1 == '\0') {
            return;
          }
          FUN_00459b50(*(undefined4 *)(*(int *)(*piVar13 + 0x48) + 0x264),local_78 + 3);
        }
        else {
          FUN_0051ca00(*(int *)(*piVar13 + 0x44),0x46,local_78 + 3);
        }
        FUN_00407c24(local_78 + 3,local_54,local_50);
        local_7c = local_78[3];
        local_78[(uint)bVar15 * -2] = local_78[(uint)bVar15 * -2 + 4];
        local_78[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1] =
             local_78[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 5];
        (local_78 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1] =
             (local_78 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 5)[(uint)bVar15 * -2 + 1];
        local_7c = local_7c - local_18;
        local_78[0] = local_78[0] - local_14[0];
        local_78[1] = local_78[1] + local_14[1];
        local_78[2] = local_78[2] + local_14[2];
        if (((local_1e & 0x100) == 0x100) && (*(int *)(*piVar13 + 4) != 0)) {
          local_24 = *(undefined4 *)(*piVar13 + 4);
          uVar3 = FUN_0055aa68(&local_7c,0);
          uVar4 = FUN_0055aa54(&local_7c,0);
          uVar3 = FUN_00515d88(uVar4,uVar3);
          *(undefined4 *)(*piVar13 + 4) = uVar3;
          DVar19 = 0xcc0020;
          iVar10 = local_7c;
          iVar9 = local_78[0];
          FUN_0043b8dc(local_5c[0]);
          pHVar5 = (HDC)FUN_00436ed0();
          iVar6 = (**(code **)(**(int **)(*piVar13 + 4) + 0x20))();
          iVar7 = (**(code **)(**(int **)(*piVar13 + 4) + 0x2c))();
          iVar17 = 0;
          iVar16 = 0;
          FUN_0043b8dc(*(undefined4 *)(*piVar13 + 4));
          pHVar8 = (HDC)FUN_00436ed0();
          BitBlt(pHVar8,iVar16,iVar17,iVar7,iVar6,pHVar5,iVar10,iVar9,DVar19);
          uVar3 = (**(code **)(**(int **)(*piVar13 + 4) + 0x20))();
          puVar18 = local_8c;
          uVar4 = (**(code **)(**(int **)(*piVar13 + 4) + 0x2c))();
          FUN_00407b64(0,0,uVar4,puVar18,uVar3);
          FUN_0056db4c(local_24,local_8c,&local_18,uVar11,iVar2);
          DVar19 = 0xcc0020;
          iVar16 = 0;
          iVar7 = 0;
          FUN_0043b8dc(local_24);
          pHVar5 = (HDC)FUN_00436ed0();
          iVar9 = (**(code **)(**(int **)(*piVar13 + 4) + 0x20))();
          iVar6 = (**(code **)(**(int **)(*piVar13 + 4) + 0x2c))();
          iVar2 = local_7c;
          iVar10 = local_78[0];
          FUN_0043b8dc(local_5c[0]);
          pHVar8 = (HDC)FUN_00436ed0();
          BitBlt(pHVar8,iVar2,iVar10,iVar6,iVar9,pHVar5,iVar7,iVar16,DVar19);
          FUN_004043ac(local_24);
        }
        else {
          if (*(int *)(*piVar13 + 4) == 0) {
            uVar3 = FUN_0055aa68(&local_7c,0);
            uVar4 = FUN_0055aa54(&local_7c,0);
            uVar3 = FUN_00515d88(uVar4,uVar3);
            *(undefined4 *)(*piVar13 + 4) = uVar3;
          }
          else {
            uVar3 = FUN_0055aa54(&local_7c,0);
            (**(code **)(**(int **)(*piVar13 + 4) + 0x40))(*(int **)(*piVar13 + 4),uVar3);
            uVar3 = FUN_0055aa68(&local_7c,0);
            (**(code **)(**(int **)(*piVar13 + 4) + 0x34))(*(int **)(*piVar13 + 4),uVar3);
          }
          DVar19 = 0xcc0020;
          iVar10 = local_7c;
          iVar9 = local_78[0];
          FUN_0043b8dc(local_5c[0]);
          pHVar5 = (HDC)FUN_00436ed0();
          iVar6 = (**(code **)(**(int **)(*piVar13 + 4) + 0x20))();
          iVar7 = (**(code **)(**(int **)(*piVar13 + 4) + 0x2c))();
          iVar17 = 0;
          iVar16 = 0;
          FUN_0043b8dc(*(undefined4 *)(*piVar13 + 4));
          pHVar8 = (HDC)FUN_00436ed0();
          BitBlt(pHVar8,iVar16,iVar17,iVar7,iVar6,pHVar5,iVar10,iVar9,DVar19);
          FUN_0056db4c(local_5c[0],&local_7c,&local_18,uVar11,iVar2);
        }
      }
    }
  }
  return;
}

