// rea decompile_all
// name: FUN_005159b4
// address: 0x5159b4
// body: available
// range: 0x5159b4-0x515c21 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005159b4(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,ushort param_4,
                 int param_5)

{
  undefined1 *puVar1;
  byte *pbVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_44;
  int local_3c;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24 [4];
  int local_14;
  int local_10;
  int local_c;
  undefined4 *local_8;
  
  local_8 = param_1;
  iVar4 = (**(code **)(*(int *)*param_2 + 0x2c))();
  iVar5 = (**(code **)(*(int *)*param_3 + 0x2c))();
  if (iVar4 == iVar5) {
    iVar4 = (**(code **)(*(int *)*param_2 + 0x20))();
    iVar5 = (**(code **)(*(int *)*param_3 + 0x20))();
    if (iVar4 == iVar5) {
      iVar4 = (**(code **)(*(int *)*param_2 + 0x2c))();
      local_44 = (**(code **)(*(int *)*param_2 + 0x20))();
      cVar3 = FUN_0050b4d0(*param_2,&local_c,local_24);
      if (((cVar3 != '\0') && (cVar3 = FUN_0050b4d0(*param_3,&local_10,&local_28), cVar3 != '\0'))
         && (cVar3 = FUN_0050b4d0(*local_8,&local_34,&local_2c), cVar3 != '\0')) {
        if (param_5 == 0) {
          if (-1 < local_44 + -1) {
            local_3c = 0;
            do {
              iVar5 = local_24[0] * local_3c + local_c;
              if (-1 < iVar4 + -1) {
                iVar6 = 0;
                iVar8 = iVar4;
                do {
                  puVar1 = (undefined1 *)(local_2c * local_3c + local_34 + iVar6 * 4);
                  pbVar2 = (byte *)(local_28 * local_3c + local_10 + iVar6 * 4);
                  puVar1[2] = (char)(((uint)*(byte *)(iVar5 + 2 + iVar6 * 4) - (uint)pbVar2[2]) *
                                     (uint)param_4 + (uint)pbVar2[2] * 0x100 >> 8);
                  puVar1[1] = (char)(((uint)*(byte *)(iVar5 + 1 + iVar6 * 4) - (uint)pbVar2[1]) *
                                     (uint)param_4 + (uint)pbVar2[1] * 0x100 >> 8);
                  *puVar1 = (char)(((uint)*(byte *)(iVar5 + iVar6 * 4) - (uint)*pbVar2) *
                                   (uint)param_4 + (uint)*pbVar2 * 0x100 >> 8);
                  iVar6 = iVar6 + 1;
                  iVar8 = iVar8 + -1;
                } while (iVar8 != 0);
              }
              local_3c = local_3c + 1;
              local_44 = local_44 + -1;
            } while (local_44 != 0);
          }
        }
        else {
          cVar3 = FUN_0050b4d0(param_5,&local_14,&local_30);
          if ((cVar3 != '\0') && (-1 < local_44 + -1)) {
            local_3c = 0;
            do {
              iVar5 = local_24[0] * local_3c + local_c;
              iVar8 = local_30 * local_3c + local_14;
              if (-1 < iVar4 + -1) {
                iVar7 = 0;
                iVar6 = iVar4;
                do {
                  puVar1 = (undefined1 *)(local_2c * local_3c + local_34 + iVar7 * 4);
                  pbVar2 = (byte *)(local_28 * local_3c + local_10 + iVar7 * 4);
                  puVar1[2] = (char)(((uint)*(byte *)(iVar5 + 2 + iVar7 * 4) - (uint)pbVar2[2]) *
                                     (uint)*(byte *)(iVar8 + 2 + iVar7 * 4) +
                                     (uint)pbVar2[2] * 0x100 >> 8);
                  puVar1[1] = (char)(((uint)*(byte *)(iVar5 + 1 + iVar7 * 4) - (uint)pbVar2[1]) *
                                     (uint)*(byte *)(iVar8 + 1 + iVar7 * 4) +
                                     (uint)pbVar2[1] * 0x100 >> 8);
                  *puVar1 = (char)(((uint)*(byte *)(iVar5 + iVar7 * 4) - (uint)*pbVar2) *
                                   (uint)*(byte *)(iVar8 + iVar7 * 4) + (uint)*pbVar2 * 0x100 >> 8);
                  iVar7 = iVar7 + 1;
                  iVar6 = iVar6 + -1;
                } while (iVar6 != 0);
              }
              local_3c = local_3c + 1;
              local_44 = local_44 + -1;
            } while (local_44 != 0);
          }
        }
      }
    }
  }
  return;
}

