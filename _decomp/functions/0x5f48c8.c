// rea decompile_all
// name: FUN_005f48c8
// address: 0x5f48c8
// body: available
// range: 0x5f48c8-0x5f4c97 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f48c8(int param_1,int *param_2)

{
  int *piVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  
  iVar7 = *(int *)(*(int *)(param_1 + 0x1cc) + 0x18);
  local_4c = *param_2;
  local_48 = param_2[1];
  local_44 = param_2[2];
  local_40 = param_2[3];
  local_3c = param_2[4];
  iVar8 = param_2[5];
  if (local_4c < local_48) {
    piVar1 = (int *)(iVar7 + local_4c * 4);
    for (iVar4 = local_4c; iVar6 = local_44, iVar4 <= local_48; iVar4 = iVar4 + 1) {
      for (; iVar6 <= local_40; iVar6 = iVar6 + 1) {
        psVar5 = (short *)(*piVar1 + iVar6 * 0x40 + local_3c * 2);
        for (iVar3 = local_3c; iVar3 <= iVar8; iVar3 = iVar3 + 1) {
          sVar2 = *psVar5;
          psVar5 = psVar5 + 1;
          if (sVar2 != 0) {
            *param_2 = iVar4;
            local_4c = iVar4;
            goto LAB_005f4993;
          }
        }
      }
      piVar1 = piVar1 + 1;
    }
  }
LAB_005f4993:
  if (local_4c < local_48) {
    piVar1 = (int *)(iVar7 + local_48 * 4);
    for (iVar4 = local_48; iVar6 = local_44, local_4c <= iVar4; iVar4 = iVar4 + -1) {
      for (; iVar6 <= local_40; iVar6 = iVar6 + 1) {
        psVar5 = (short *)(*piVar1 + iVar6 * 0x40 + local_3c * 2);
        for (iVar3 = local_3c; iVar3 <= iVar8; iVar3 = iVar3 + 1) {
          sVar2 = *psVar5;
          psVar5 = psVar5 + 1;
          if (sVar2 != 0) {
            param_2[1] = iVar4;
            local_48 = iVar4;
            goto LAB_005f4a12;
          }
        }
      }
      piVar1 = piVar1 + -1;
    }
  }
LAB_005f4a12:
  iVar4 = local_44;
  if (local_44 < local_40) {
    for (; iVar4 <= local_40; iVar4 = iVar4 + 1) {
      piVar1 = (int *)(iVar7 + local_4c * 4);
      for (iVar6 = local_4c; iVar6 <= local_48; iVar6 = iVar6 + 1) {
        psVar5 = (short *)(*piVar1 + iVar4 * 0x40 + local_3c * 2);
        for (iVar3 = local_3c; iVar3 <= iVar8; iVar3 = iVar3 + 1) {
          sVar2 = *psVar5;
          psVar5 = psVar5 + 1;
          if (sVar2 != 0) {
            param_2[2] = iVar4;
            local_44 = iVar4;
            goto LAB_005f4a87;
          }
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_005f4a87:
  iVar4 = local_40;
  if (local_44 < local_40) {
    for (; local_44 <= iVar4; iVar4 = iVar4 + -1) {
      piVar1 = (int *)(iVar7 + local_4c * 4);
      for (iVar6 = local_4c; iVar6 <= local_48; iVar6 = iVar6 + 1) {
        psVar5 = (short *)(*piVar1 + iVar4 * 0x40 + local_3c * 2);
        for (iVar3 = local_3c; iVar3 <= iVar8; iVar3 = iVar3 + 1) {
          sVar2 = *psVar5;
          psVar5 = psVar5 + 1;
          if (sVar2 != 0) {
            param_2[3] = iVar4;
            local_40 = iVar4;
            goto LAB_005f4afc;
          }
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_005f4afc:
  iVar4 = local_3c;
  if (local_3c < iVar8) {
    for (; iVar4 <= iVar8; iVar4 = iVar4 + 1) {
      piVar1 = (int *)(iVar7 + local_4c * 4);
      for (iVar6 = local_4c; iVar6 <= local_48; iVar6 = iVar6 + 1) {
        psVar5 = (short *)(*piVar1 + local_44 * 0x40 + iVar4 * 2);
        for (iVar3 = local_44; iVar3 <= local_40; iVar3 = iVar3 + 1) {
          if (*psVar5 != 0) {
            param_2[4] = iVar4;
            local_3c = iVar4;
            goto LAB_005f4b6b;
          }
          psVar5 = psVar5 + 0x20;
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_005f4b6b:
  iVar4 = iVar8;
  if (local_3c < iVar8) {
    for (; local_3c <= iVar4; iVar4 = iVar4 + -1) {
      piVar1 = (int *)(iVar7 + local_4c * 4);
      for (iVar6 = local_4c; iVar6 <= local_48; iVar6 = iVar6 + 1) {
        psVar5 = (short *)(*piVar1 + local_44 * 0x40 + iVar4 * 2);
        for (iVar3 = local_44; iVar3 <= local_40; iVar3 = iVar3 + 1) {
          if (*psVar5 != 0) {
            param_2[5] = iVar4;
            iVar8 = iVar4;
            goto LAB_005f4bda;
          }
          psVar5 = psVar5 + 0x20;
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_005f4bda:
  iVar3 = (local_48 - local_4c) * 8;
  iVar4 = (iVar8 - local_3c) * 0x10;
  iVar6 = (local_40 - local_44) * 0xc;
  param_2[6] = iVar3 * iVar3 + iVar6 * iVar6 + iVar4 * iVar4;
  local_38 = 0;
  piVar1 = (int *)(iVar7 + local_4c * 4);
  for (; local_4c <= local_48; local_4c = local_4c + 1) {
    for (iVar7 = local_44; iVar7 <= local_40; iVar7 = iVar7 + 1) {
      psVar5 = (short *)(*piVar1 + iVar7 * 0x40 + local_3c * 2);
      for (iVar4 = local_3c; iVar4 <= iVar8; iVar4 = iVar4 + 1) {
        if (*psVar5 != 0) {
          local_38 = local_38 + 1;
        }
        psVar5 = psVar5 + 1;
      }
    }
    piVar1 = piVar1 + 1;
  }
  param_2[7] = local_38;
  return;
}

