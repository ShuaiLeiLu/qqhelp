// rea decompile_all
// name: FUN_005f1fe8
// address: 0x5f1fe8
// body: available
// range: 0x5f1fe8-0x5f2413 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f1fe8(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  short *psVar10;
  int *piVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  short local_14c;
  short local_148;
  int local_144;
  int local_140;
  int local_130;
  int *local_12c;
  int *local_128;
  undefined4 local_124;
  undefined4 local_120;
  int local_11c;
  int local_118;
  int *local_114;
  int aiStack_110 [64];
  
  iVar1 = param_1[0x6f];
  iVar2 = param_1[0x65];
  uVar12 = 1 << ((byte)param_1[0x67] & 0x1f);
  uVar6 = -1 << ((byte)param_1[0x67] & 0x1f);
  if (((param_1[0x45] == 0) || (*(int *)(iVar1 + 0x28) != 0)) ||
     (iVar7 = FUN_005f19b4(param_1), iVar7 != 0)) {
    if (*(int *)(iVar1 + 8) == 0) {
      local_124 = *(undefined4 *)param_1[6];
      local_120 = ((undefined4 *)param_1[6])[1];
      iVar7 = *(int *)(iVar1 + 0xc);
      iVar13 = *(int *)(iVar1 + 0x10);
      local_140 = *(int *)(iVar1 + 0x14);
      iVar3 = *param_2;
      iVar4 = *(int *)(iVar1 + 0x3c);
      local_130 = 0;
      local_144 = param_1[100];
      local_14c = (short)uVar12;
      local_148 = (short)uVar6;
      local_114 = param_1;
      if (local_140 == 0) {
        local_128 = aiStack_110;
        local_12c = &DAT_00782cf8 + local_144;
        for (; local_144 <= iVar2; local_144 = local_144 + 1) {
          if (iVar13 < 8) {
            iVar7 = FUN_005f28bc(&local_124,iVar7,iVar13,0);
            if (iVar7 == 0) goto LAB_005f23de;
            iVar13 = local_118;
            iVar7 = local_11c;
            if (7 < local_118) goto LAB_005f2124;
            uVar8 = 1;
LAB_005f2154:
            uVar9 = FUN_005f2a08(&local_124,iVar7,iVar13,uVar8,iVar4);
            if ((int)uVar9 < 0) goto LAB_005f23de;
            iVar13 = local_118;
            iVar7 = local_11c;
          }
          else {
LAB_005f2124:
            uVar9 = iVar7 >> ((char)iVar13 - 8U & 0x1f) & 0xff;
            iVar14 = *(int *)(iVar4 + 0x90 + uVar9 * 4);
            if (iVar14 == 0) {
              uVar8 = 9;
              goto LAB_005f2154;
            }
            iVar13 = iVar13 - iVar14;
            uVar9 = (uint)*(byte *)(iVar4 + 0x490 + uVar9);
          }
          iVar14 = (int)uVar9 >> 4;
          if ((uVar9 & 0xf) == 0) {
            uVar9 = 0;
            if (iVar14 != 0xf) {
              local_140 = 1 << ((byte)iVar14 & 0x1f);
              if (iVar14 != 0) {
                if (iVar13 < iVar14) {
                  iVar7 = FUN_005f28bc(&local_124,iVar7,iVar13,iVar14);
                  if (iVar7 == 0) goto LAB_005f23de;
                  iVar13 = local_118;
                  iVar7 = local_11c;
                }
                iVar13 = iVar13 - iVar14;
                local_140 = local_140 + (iVar7 >> ((byte)iVar13 & 0x1f) & local_140 - 1U);
              }
              break;
            }
          }
          else {
            if ((uVar9 & 0xf) != 1) {
              *(undefined4 *)(*param_1 + 0x14) = 0x76;
              (**(code **)(*param_1 + 4))(param_1,0xffffffff);
            }
            if (iVar13 < 1) {
              iVar7 = FUN_005f28bc(&local_124,iVar7,iVar13,1);
              if (iVar7 == 0) goto LAB_005f23de;
              iVar13 = local_118;
              iVar7 = local_11c;
            }
            iVar13 = iVar13 + -1;
            if ((iVar7 >> ((byte)iVar13 & 0x1f) & 1U) == 0) {
              uVar9 = uVar6;
            }
            else {
              uVar9 = uVar12;
            }
          }
          do {
            psVar10 = (short *)(*local_12c * 2 + iVar3);
            if (*psVar10 == 0) {
              iVar14 = iVar14 + -1;
              if (iVar14 < 0) break;
            }
            else {
              if (iVar13 < 1) {
                iVar7 = FUN_005f28bc(&local_124,iVar7,iVar13,1);
                if (iVar7 == 0) goto LAB_005f23de;
                iVar13 = local_118;
                iVar7 = local_11c;
              }
              iVar13 = iVar13 + -1;
              if (((iVar7 >> ((byte)iVar13 & 0x1f) & 1U) != 0) && (((int)*psVar10 & uVar12) == 0)) {
                if (*psVar10 < 0) {
                  *psVar10 = *psVar10 + local_148;
                }
                else {
                  *psVar10 = *psVar10 + local_14c;
                }
              }
            }
            local_144 = local_144 + 1;
            local_12c = local_12c + 1;
          } while (local_144 <= iVar2);
          if (uVar9 != 0) {
            iVar14 = *local_12c;
            *(short *)(iVar3 + iVar14 * 2) = (short)uVar9;
            *local_128 = iVar14;
            local_130 = local_130 + 1;
            local_128 = local_128 + 1;
          }
          local_12c = local_12c + 1;
        }
      }
      if (local_140 != 0) {
        for (; local_144 <= iVar2; local_144 = local_144 + 1) {
          psVar10 = (short *)((&DAT_00782cf8)[local_144] * 2 + iVar3);
          if (*psVar10 != 0) {
            if (iVar13 < 1) {
              iVar7 = FUN_005f28bc(&local_124,iVar7,iVar13,1);
              if (iVar7 == 0) {
LAB_005f23de:
                piVar11 = aiStack_110 + local_130;
                for (; 0 < local_130; local_130 = local_130 + -1) {
                  piVar11 = piVar11 + -1;
                  *(undefined2 *)(iVar3 + *piVar11 * 2) = 0;
                }
                return 0;
              }
              iVar13 = local_118;
              iVar7 = local_11c;
            }
            iVar13 = iVar13 + -1;
            if (((iVar7 >> ((byte)iVar13 & 0x1f) & 1U) != 0) && (((int)*psVar10 & uVar12) == 0)) {
              if (*psVar10 < 0) {
                *psVar10 = *psVar10 + local_148;
              }
              else {
                *psVar10 = *psVar10 + local_14c;
              }
            }
          }
        }
        local_140 = local_140 + -1;
      }
      puVar5 = (undefined4 *)param_1[6];
      *puVar5 = local_124;
      puVar5[1] = local_120;
      *(int *)(iVar1 + 0xc) = iVar7;
      *(int *)(iVar1 + 0x10) = iVar13;
      *(int *)(iVar1 + 0x14) = local_140;
    }
    uVar8 = 1;
    *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + -1;
  }
  else {
    uVar8 = 0;
  }
  return uVar8;
}

