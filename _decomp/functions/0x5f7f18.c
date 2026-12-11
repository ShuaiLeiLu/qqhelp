// rea decompile_all
// name: FUN_005f7f18
// address: 0x5f7f18
// body: available
// range: 0x5f7f18-0x5f834a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005f7f18(int param_1,int param_2,short *param_3,int param_4,int *param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  float *pfVar6;
  undefined1 *puVar7;
  int iVar8;
  float local_154 [16];
  float local_114 [8];
  float local_f4 [8];
  float local_d4 [8];
  float local_b4 [8];
  float local_94 [8];
  float local_74 [8];
  int *local_54;
  float local_50;
  int local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  
  iVar8 = 8;
  pfVar6 = local_154;
  local_4c = *(int *)(param_1 + 0x144) + 0x80;
  pfVar5 = *(float **)(param_2 + 0x50);
  do {
    if ((((param_3[8] == 0) && (param_3[0x10] == 0)) && (param_3[0x18] == 0)) &&
       (((param_3[0x20] == 0 && (param_3[0x28] == 0)) &&
        ((param_3[0x30] == 0 && (param_3[0x38] == 0)))))) {
      local_50 = (float)*param_3 * *pfVar5;
      *pfVar6 = (float)*param_3 * *pfVar5;
      pfVar6[8] = local_50;
      pfVar6[0x10] = local_50;
      pfVar6[0x18] = local_50;
      pfVar6[0x20] = local_50;
      pfVar6[0x28] = local_50;
      pfVar6[0x30] = local_50;
      pfVar6[0x38] = local_50;
    }
    else {
      fVar1 = (float)*param_3 * *pfVar5 + (float)param_3[0x20] * pfVar5[0x20];
      fVar2 = (float)*param_3 * *pfVar5 - (float)param_3[0x20] * pfVar5[0x20];
      local_34 = (float)param_3[0x10] * pfVar5[0x10] + (float)param_3[0x30] * pfVar5[0x30];
      fVar3 = ((float)param_3[0x10] * pfVar5[0x10] - (float)param_3[0x30] * pfVar5[0x30]) *
              _DAT_005f834c - local_34;
      local_8 = fVar1 + local_34;
      local_14 = fVar1 - local_34;
      local_c = fVar2 + fVar3;
      local_10 = fVar2 - fVar3;
      local_48 = (float)param_3[0x28] * pfVar5[0x28] + (float)param_3[0x18] * pfVar5[0x18];
      local_3c = (float)param_3[0x28] * pfVar5[0x28] - (float)param_3[0x18] * pfVar5[0x18];
      local_40 = (float)param_3[8] * pfVar5[8] + (float)param_3[0x38] * pfVar5[0x38];
      local_44 = (float)param_3[8] * pfVar5[8] - (float)param_3[0x38] * pfVar5[0x38];
      local_24 = local_40 + local_48;
      local_2c = (local_40 - local_48) * _DAT_005f834c;
      local_38 = (local_3c + local_44) * _DAT_005f8350;
      local_28 = _DAT_005f8354 * local_44 - local_38;
      local_30 = _DAT_005f8358 * local_3c + local_38;
      local_20 = local_30 - local_24;
      local_1c = local_2c - local_20;
      local_18 = local_28 + local_1c;
      *pfVar6 = local_8 + local_24;
      pfVar6[0x38] = local_8 - local_24;
      pfVar6[8] = local_c + local_20;
      pfVar6[0x30] = local_c - local_20;
      pfVar6[0x10] = local_10 + local_1c;
      pfVar6[0x28] = local_10 - local_1c;
      pfVar6[0x20] = local_14 + local_18;
      pfVar6[0x18] = local_14 - local_18;
    }
    pfVar6 = pfVar6 + 1;
    pfVar5 = pfVar5 + 1;
    param_3 = param_3 + 1;
    iVar8 = iVar8 + -1;
  } while (0 < iVar8);
  pfVar6 = local_154;
  iVar8 = 0;
  local_54 = param_5;
  do {
    local_28 = *pfVar6 + pfVar6[4];
    puVar7 = (undefined1 *)(*local_54 + param_4);
    local_2c = *pfVar6 - pfVar6[4];
    local_34 = pfVar6[2] + pfVar6[6];
    local_30 = (pfVar6[2] - pfVar6[6]) * _DAT_005f834c - local_34;
    local_8 = local_28 + local_34;
    local_14 = local_28 - local_34;
    local_c = local_2c + local_30;
    local_10 = local_2c - local_30;
    local_48 = pfVar6[5] + pfVar6[3];
    local_3c = pfVar6[5] - pfVar6[3];
    local_40 = pfVar6[1] + pfVar6[7];
    local_44 = pfVar6[1] - pfVar6[7];
    local_24 = local_40 + local_48;
    local_2c = (local_40 - local_48) * _DAT_005f834c;
    local_38 = (local_3c + local_44) * _DAT_005f8350;
    local_28 = _DAT_005f8354 * local_44 - local_38;
    local_30 = _DAT_005f8358 * local_3c + local_38;
    local_20 = local_30 - local_24;
    local_1c = local_2c - local_20;
    local_18 = local_28 + local_1c;
    iVar4 = FUN_005ee038();
    *puVar7 = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    puVar7[7] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    puVar7[1] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    puVar7[6] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    puVar7[2] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    puVar7[5] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    puVar7[4] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    iVar4 = FUN_005ee038();
    pfVar6 = pfVar6 + 8;
    iVar8 = iVar8 + 1;
    puVar7[3] = *(undefined1 *)(local_4c + (iVar4 + 4 >> 3 & 0x3ffU));
    local_54 = local_54 + 1;
  } while (iVar8 < 8);
  return;
}

