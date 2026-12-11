// rea decompile_all
// name: FUN_005f2b70
// address: 0x5f2b70
// body: available
// range: 0x5f2b70-0x5f2fd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f2b70(int param_1,int *param_2)

{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int *piVar13;
  byte bVar14;
  int local_58;
  undefined4 local_48;
  undefined4 local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20 [4];
  
  bVar14 = 0;
  iVar1 = *(int *)(param_1 + 0x1bc);
  if (((*(int *)(param_1 + 0x114) == 0) || (*(int *)(iVar1 + 0x24) != 0)) ||
     (iVar6 = FUN_005f2b00(param_1), iVar6 != 0)) {
    if (*(int *)(iVar1 + 8) == 0) {
      local_34 = **(undefined4 **)(param_1 + 0x18);
      local_30 = (*(undefined4 **)(param_1 + 0x18))[1];
      iVar6 = *(int *)(iVar1 + 0xc);
      iVar11 = *(int *)(iVar1 + 0x10);
      piVar12 = (int *)(iVar1 + 0x14);
      piVar13 = local_20;
      for (iVar10 = 4; iVar10 != 0; iVar10 = iVar10 + -1) {
        *piVar13 = *piVar12;
        piVar12 = piVar12 + (uint)bVar14 * -2 + 1;
        piVar13 = piVar13 + (uint)bVar14 * -2 + 1;
      }
      local_38 = (int *)(param_1 + 0x168);
      local_3c = (int *)(iVar1 + 0x48);
      local_40 = param_2;
      local_24 = param_1;
      for (local_58 = 0; local_58 < *(int *)(param_1 + 0x164); local_58 = local_58 + 1) {
        puVar2 = (undefined2 *)*local_40;
        iVar10 = *local_3c;
        iVar3 = local_3c[10];
        if (iVar11 < 8) {
          iVar6 = FUN_005f28bc(&local_34,iVar6,iVar11,0);
          if (iVar6 == 0) {
            return 0;
          }
          iVar11 = local_28;
          iVar6 = local_2c;
          if (7 < local_28) goto LAB_005f2c79;
          uVar7 = 1;
LAB_005f2ca9:
          uVar8 = FUN_005f2a08(&local_34,iVar6,iVar11,uVar7,iVar10);
          if ((int)uVar8 < 0) {
            return 0;
          }
          iVar11 = local_28;
          iVar6 = local_2c;
        }
        else {
LAB_005f2c79:
          uVar8 = iVar6 >> ((char)iVar11 - 8U & 0x1f) & 0xff;
          iVar4 = *(int *)(iVar10 + 0x90 + uVar8 * 4);
          if (iVar4 == 0) {
            uVar7 = 9;
            goto LAB_005f2ca9;
          }
          iVar11 = iVar11 - iVar4;
          uVar8 = (uint)*(byte *)(iVar10 + 0x490 + uVar8);
        }
        uVar9 = 0;
        if (uVar8 != 0) {
          if (iVar11 < (int)uVar8) {
            iVar6 = FUN_005f28bc(&local_34,iVar6,iVar11,uVar8);
            if (iVar6 == 0) {
              return 0;
            }
            iVar11 = local_28;
            iVar6 = local_2c;
          }
          iVar11 = iVar11 - uVar8;
          uVar9 = iVar6 >> ((byte)iVar11 & 0x1f) & (1 << ((byte)uVar8 & 0x1f)) - 1U;
          if ((int)uVar9 < *(int *)(&DAT_00782aac + uVar8 * 4)) {
            uVar9 = *(int *)(&DAT_00782aec + uVar8 * 4) + uVar9;
          }
        }
        if (local_3c[0x14] != 0) {
          iVar10 = local_20[*local_38];
          local_20[*local_38] = uVar9 + iVar10;
          *puVar2 = (short)(uVar9 + iVar10);
        }
        if (local_3c[0x1e] == 0) {
          iVar10 = 1;
          do {
            if (iVar11 < 8) {
              iVar6 = FUN_005f28bc(&local_34,iVar6,iVar11,0);
              if (iVar6 == 0) {
                return 0;
              }
              iVar11 = local_28;
              iVar6 = local_2c;
              if (7 < local_28) goto LAB_005f2eb9;
              local_44 = 1;
LAB_005f2ef2:
              uVar8 = FUN_005f2a08(&local_34,iVar6,iVar11,local_44,iVar3);
              if ((int)uVar8 < 0) {
                return 0;
              }
              iVar11 = local_28;
              iVar6 = local_2c;
            }
            else {
LAB_005f2eb9:
              uVar8 = iVar6 >> ((char)iVar11 - 8U & 0x1f) & 0xff;
              iVar4 = *(int *)(iVar3 + 0x90 + uVar8 * 4);
              if (iVar4 == 0) {
                local_44 = 9;
                goto LAB_005f2ef2;
              }
              iVar11 = iVar11 - iVar4;
              uVar8 = (uint)*(byte *)(iVar3 + 0x490 + uVar8);
            }
            uVar9 = uVar8 & 0xf;
            if (uVar9 == 0) {
              if ((int)uVar8 >> 4 != 0xf) break;
              iVar10 = iVar10 + 0xf;
            }
            else {
              iVar10 = iVar10 + ((int)uVar8 >> 4);
              if (iVar11 < (int)uVar9) {
                iVar6 = FUN_005f28bc(&local_34,iVar6,iVar11,uVar9);
                if (iVar6 == 0) {
                  return 0;
                }
                iVar11 = local_28;
                iVar6 = local_2c;
              }
              iVar11 = iVar11 - uVar9;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < 0x40);
        }
        else {
          iVar10 = 1;
          do {
            if (iVar11 < 8) {
              iVar6 = FUN_005f28bc(&local_34,iVar6,iVar11,0);
              if (iVar6 == 0) {
                return 0;
              }
              iVar11 = local_28;
              iVar6 = local_2c;
              if (7 < local_28) goto LAB_005f2d8e;
              local_48 = 1;
LAB_005f2dc7:
              uVar8 = FUN_005f2a08(&local_34,iVar6,iVar11,local_48,iVar3);
              if ((int)uVar8 < 0) {
                return 0;
              }
              iVar11 = local_28;
              iVar6 = local_2c;
            }
            else {
LAB_005f2d8e:
              uVar8 = iVar6 >> ((char)iVar11 - 8U & 0x1f) & 0xff;
              iVar4 = *(int *)(iVar3 + 0x90 + uVar8 * 4);
              if (iVar4 == 0) {
                local_48 = 9;
                goto LAB_005f2dc7;
              }
              iVar11 = iVar11 - iVar4;
              uVar8 = (uint)*(byte *)(iVar3 + 0x490 + uVar8);
            }
            uVar9 = uVar8 & 0xf;
            if (uVar9 == 0) {
              if ((int)uVar8 >> 4 != 0xf) break;
              iVar10 = iVar10 + 0xf;
            }
            else {
              iVar10 = iVar10 + ((int)uVar8 >> 4);
              if (iVar11 < (int)uVar9) {
                iVar6 = FUN_005f28bc(&local_34,iVar6,iVar11,uVar9);
                if (iVar6 == 0) {
                  return 0;
                }
                iVar11 = local_28;
                iVar6 = local_2c;
              }
              iVar11 = iVar11 - uVar9;
              uVar8 = iVar6 >> ((byte)iVar11 & 0x1f) & (1 << (sbyte)uVar9) - 1U;
              if ((int)uVar8 < *(int *)(&DAT_00782aac + uVar9 * 4)) {
                uVar8 = *(int *)(&DAT_00782aec + uVar9 * 4) + uVar8;
              }
              puVar2[(&DAT_00782cf8)[iVar10]] = (short)uVar8;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < 0x40);
        }
        local_38 = local_38 + 1;
        local_3c = local_3c + 1;
        local_40 = local_40 + 1;
      }
      puVar5 = *(undefined4 **)(param_1 + 0x18);
      *puVar5 = local_34;
      puVar5[1] = local_30;
      *(int *)(iVar1 + 0xc) = iVar6;
      *(int *)(iVar1 + 0x10) = iVar11;
      piVar12 = local_20;
      piVar13 = (int *)(iVar1 + 0x14);
      for (iVar6 = 4; iVar6 != 0; iVar6 = iVar6 + -1) {
        *piVar13 = *piVar12;
        piVar12 = piVar12 + (uint)bVar14 * -2 + 1;
        piVar13 = piVar13 + (uint)bVar14 * -2 + 1;
      }
    }
    *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -1;
    uVar7 = 1;
  }
  else {
    uVar7 = 0;
  }
  return uVar7;
}

