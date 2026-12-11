// rea decompile_all
// name: FUN_0055dadc
// address: 0x55dadc
// body: available
// range: 0x55dadc-0x55de5c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0055dadc(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  HDC pHVar10;
  int iVar11;
  int iVar12;
  int y;
  undefined1 *puVar13;
  DWORD DVar14;
  undefined1 local_34 [16];
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  int local_8;
  
  if (param_2 != 0) {
    local_10 = param_2;
    local_8 = param_1;
    local_c = (int *)FUN_00515d88(0,0);
    FUN_0050b450(local_c,*(undefined4 *)(local_8 + 0x7a80));
    FUN_0050bef4(*(undefined4 *)(local_8 + 0x7a80),&LAB_0050bfe4,local_10,0xff00ff);
    FUN_0055d9fc();
    iVar2 = FUN_00406858(*(undefined4 *)(local_8 + 0x788c));
    if (-1 < iVar2 + -1) {
      local_14 = 0;
      local_1c = iVar2;
      do {
        iVar2 = local_14;
        piVar1 = (int *)(*(int *)(local_8 + 0x788c) + local_14 * 0x38);
        if (*piVar1 != 0) {
          if (*(short *)((int)piVar1 + 0x1e) == 0) {
            FUN_0050bef4(*(undefined4 *)(*(int *)(local_8 + 0x788c) + local_14 * 0x38),&LAB_0050bfe4
                         ,local_10,0xff00ff);
            if (0 < local_10) {
              if ((float10)*(double *)(*(int *)(local_8 + 0x7888) + 0x10) < _DAT_0055de60) {
                FUN_004c17ac(*(undefined4 *)(*(int *)(local_8 + 0x788c) + iVar2 * 0x38));
              }
              else {
                uVar3 = (**(code **)(**(int **)(*(int *)(local_8 + 0x788c) + iVar2 * 0x38) + 0x20))
                                  ();
                puVar13 = local_34;
                uVar4 = (**(code **)(**(int **)(*(int *)(local_8 + 0x788c) + local_14 * 0x38) + 0x2c
                                    ))();
                FUN_00407b64(0,0,uVar4,puVar13,uVar3);
                FUN_00522c78(*(undefined4 *)(*(int *)(local_8 + 0x788c) + iVar2 * 0x38),local_34);
              }
            }
          }
          else {
            uVar3 = FUN_0055aa54(piVar1 + 3,0);
            (**(code **)(*local_c + 0x40))(local_c,uVar3);
            uVar5 = FUN_0055aa68(piVar1 + 3,0);
            iVar11 = (int)uVar5 >> 1;
            if (iVar11 < 0) {
              iVar11 = iVar11 + (uint)((uVar5 & 1) != 0);
            }
            (**(code **)(*local_c + 0x34))(local_c,iVar11);
            DVar14 = 0xcc0020;
            iVar6 = (**(code **)(*local_c + 0x20))();
            iVar6 = iVar6 + piVar1[4];
            iVar11 = piVar1[3];
            FUN_0043b8dc(*piVar1);
            pHVar7 = (HDC)FUN_00436ed0();
            iVar8 = (**(code **)(*local_c + 0x20))();
            iVar9 = (**(code **)(*local_c + 0x2c))();
            y = 0;
            iVar12 = 0;
            FUN_0043b8dc(local_c);
            pHVar10 = (HDC)FUN_00436ed0();
            BitBlt(pHVar10,iVar12,y,iVar9,iVar8,pHVar7,iVar11,iVar6,DVar14);
            FUN_0050bef4(*(undefined4 *)(*(int *)(local_8 + 0x788c) + iVar2 * 0x38),&LAB_0050bfe4,
                         local_10,0xff00ff);
            DVar14 = 0xcc0020;
            iVar12 = 0;
            iVar9 = 0;
            FUN_0043b8dc(local_c);
            pHVar7 = (HDC)FUN_00436ed0();
            iVar11 = (**(code **)(*local_c + 0x20))();
            iVar6 = (**(code **)(*local_c + 0x2c))();
            iVar8 = (**(code **)(*local_c + 0x20))();
            iVar8 = iVar8 + piVar1[4];
            iVar2 = piVar1[3];
            FUN_0043b8dc(*piVar1);
            pHVar10 = (HDC)FUN_00436ed0();
            BitBlt(pHVar10,iVar2,iVar8,iVar6,iVar11,pHVar7,iVar9,iVar12,DVar14);
          }
        }
        local_14 = local_14 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    FUN_004043ac(local_c);
    local_1c = FUN_00406858(*(undefined4 *)(local_8 + 0x7894));
    if (-1 < local_1c + -1) {
      local_14 = 0;
      do {
        local_20 = *(int *)(local_8 + 0x7894) + local_14 * 300;
        local_18 = 0;
        do {
          piVar1 = (int *)(local_20 + 0xc + local_18 * 0x38);
          iVar2 = FUN_00406858(piVar1[8]);
          if (-1 < iVar2 + -1) {
            iVar11 = 0;
            local_24 = iVar2;
            do {
              iVar2 = iVar11 * 0x11;
              uVar3 = FUN_0050c128(*(undefined4 *)(piVar1[8] + iVar2),local_10);
              *(undefined4 *)(piVar1[8] + iVar2) = uVar3;
              uVar3 = FUN_0050c128(*(undefined4 *)(piVar1[8] + 4 + iVar2),local_10);
              *(undefined4 *)(piVar1[8] + 4 + iVar2) = uVar3;
              iVar11 = iVar11 + 1;
              local_24 = local_24 + -1;
            } while (local_24 != 0);
          }
          if (*piVar1 != -1) {
            iVar2 = FUN_0050c128(*piVar1,local_10);
            *piVar1 = iVar2;
          }
          if (piVar1[0xb] != -1) {
            iVar2 = FUN_0050c128(piVar1[0xb],local_10);
            piVar1[0xb] = iVar2;
          }
          if (piVar1[1] != -1) {
            iVar2 = FUN_0050c128(piVar1[1],local_10);
            piVar1[1] = iVar2;
          }
          if (piVar1[2] != -1) {
            iVar2 = FUN_0050c128(piVar1[2],local_10);
            piVar1[2] = iVar2;
          }
          if (piVar1[3] != -1) {
            iVar2 = FUN_0050c128(piVar1[3],local_10);
            piVar1[3] = iVar2;
          }
          if (piVar1[4] != -1) {
            iVar2 = FUN_0050c128(piVar1[4],local_10);
            piVar1[4] = iVar2;
          }
          if (piVar1[5] != -1) {
            iVar2 = FUN_0050c128(piVar1[5],local_10);
            piVar1[5] = iVar2;
          }
          local_18 = local_18 + 1;
        } while (local_18 != 2);
        local_14 = local_14 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  return;
}

