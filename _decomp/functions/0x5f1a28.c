// rea decompile_all
// name: FUN_005f1a28
// address: 0x5f1a28
// body: available
// range: 0x5f1a28-0x5f1c60 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f1a28(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  byte bVar13;
  int local_54;
  undefined4 local_44;
  undefined4 *local_40;
  int *local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  int aiStack_20 [4];
  
  bVar13 = 0;
  iVar1 = *(int *)(param_1 + 0x1bc);
  uVar2 = *(undefined4 *)(param_1 + 0x19c);
  if (((*(int *)(param_1 + 0x114) != 0) && (*(int *)(iVar1 + 0x28) == 0)) &&
     (iVar6 = FUN_005f19b4(param_1), iVar6 == 0)) {
    return 0;
  }
  if (*(int *)(iVar1 + 8) == 0) {
    local_38 = **(undefined4 **)(param_1 + 0x18);
    local_3c = (int *)(param_1 + 0x168);
    local_34 = (*(undefined4 **)(param_1 + 0x18))[1];
    iVar6 = *(int *)(iVar1 + 0xc);
    iVar10 = *(int *)(iVar1 + 0x10);
    puVar11 = (undefined4 *)(iVar1 + 0x14);
    puVar12 = &local_24;
    for (iVar9 = 5; iVar9 != 0; iVar9 = iVar9 + -1) {
      *puVar12 = *puVar11;
      puVar11 = puVar11 + (uint)bVar13 * -2 + 1;
      puVar12 = puVar12 + (uint)bVar13 * -2 + 1;
    }
    local_40 = param_2;
    local_28 = param_1;
    for (local_54 = 0; local_54 < *(int *)(param_1 + 0x164); local_54 = local_54 + 1) {
      psVar3 = (short *)*local_40;
      iVar9 = *local_3c;
      iVar4 = *(int *)(iVar1 + 0x2c + *(int *)(*(int *)(param_1 + 0x14c + iVar9 * 4) + 0x14) * 4);
      if (iVar10 < 8) {
        iVar6 = FUN_005f28bc(&local_38,iVar6,iVar10,0);
        if (iVar6 == 0) {
          return 0;
        }
        iVar10 = local_2c;
        iVar6 = local_30;
        if (7 < local_2c) goto LAB_005f1b2a;
        local_44 = 1;
LAB_005f1b64:
        uVar7 = FUN_005f2a08(&local_38,iVar6,iVar10,local_44,iVar4);
        if ((int)uVar7 < 0) {
          return 0;
        }
        iVar10 = local_2c;
        iVar6 = local_30;
      }
      else {
LAB_005f1b2a:
        uVar7 = iVar6 >> ((char)iVar10 - 8U & 0x1f) & 0xff;
        iVar5 = *(int *)(iVar4 + 0x90 + uVar7 * 4);
        if (iVar5 == 0) {
          local_44 = 9;
          goto LAB_005f1b64;
        }
        iVar10 = iVar10 - iVar5;
        uVar7 = (uint)*(byte *)(iVar4 + 0x490 + uVar7);
      }
      uVar8 = 0;
      if (uVar7 != 0) {
        if (iVar10 < (int)uVar7) {
          iVar6 = FUN_005f28bc(&local_38,iVar6,iVar10,uVar7);
          if (iVar6 == 0) {
            return 0;
          }
          iVar10 = local_2c;
          iVar6 = local_30;
        }
        iVar10 = iVar10 - uVar7;
        uVar8 = iVar6 >> ((byte)iVar10 & 0x1f) & (1 << ((byte)uVar7 & 0x1f)) - 1U;
        if ((int)uVar8 < *(int *)(&DAT_00782a2c + uVar7 * 4)) {
          uVar8 = *(int *)(&DAT_00782a6c + uVar7 * 4) + uVar8;
        }
      }
      iVar4 = aiStack_20[iVar9];
      aiStack_20[iVar9] = uVar8 + iVar4;
      *psVar3 = (short)(uVar8 + iVar4) << ((byte)uVar2 & 0x1f);
      local_3c = local_3c + 1;
      local_40 = local_40 + 1;
    }
    puVar11 = *(undefined4 **)(param_1 + 0x18);
    *puVar11 = local_38;
    puVar11[1] = local_34;
    *(int *)(iVar1 + 0xc) = iVar6;
    *(int *)(iVar1 + 0x10) = iVar10;
    puVar11 = &local_24;
    puVar12 = (undefined4 *)(iVar1 + 0x14);
    for (iVar6 = 5; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar12 = *puVar11;
      puVar11 = puVar11 + (uint)bVar13 * -2 + 1;
      puVar12 = puVar12 + (uint)bVar13 * -2 + 1;
    }
  }
  *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + -1;
  return 1;
}

