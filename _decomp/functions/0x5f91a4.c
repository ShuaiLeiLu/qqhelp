// rea decompile_all
// name: FUN_005f91a4
// address: 0x5f91a4
// body: available
// range: 0x5f91a4-0x5f94e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f91a4(int *param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  undefined1 *puVar10;
  byte *pbVar11;
  byte *pbVar12;
  int iStack_28;
  int *piStack_14;
  
  puVar4 = (undefined4 *)param_1[6];
  iVar5 = puVar4[1];
  puVar10 = (undefined1 *)*puVar4;
  if (*(int *)(param_1[0x6e] + 0x10) == 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x3e;
    (**(code **)*param_1)();
  }
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    puVar10 = (undefined1 *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  uVar1 = *puVar10;
  puVar10 = puVar10 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    puVar10 = (undefined1 *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  uVar2 = *puVar10;
  pbVar11 = puVar10 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar11 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  uVar6 = (uint)*pbVar11;
  pbVar11 = pbVar11 + 1;
  iVar8 = *param_1;
  *(undefined4 *)(iVar8 + 0x14) = 0x67;
  *(uint *)(iVar8 + 0x18) = uVar6;
  (**(code **)(*param_1 + 4))(param_1,1);
  if ((((uint)CONCAT11(uVar1,uVar2) != uVar6 * 2 + 6) || (uVar6 == 0)) || (4 < uVar6)) {
    *(undefined4 *)(*param_1 + 0x14) = 0xb;
    (**(code **)*param_1)();
  }
  param_1[0x52] = uVar6;
  iStack_28 = 0;
  piStack_14 = param_1 + 0x53;
  if (uVar6 != 0) {
    do {
      if (iVar5 == 0) {
        iVar5 = (*(code *)puVar4[3])(param_1);
        if (iVar5 == 0) {
          return 0;
        }
        iVar5 = puVar4[1];
        pbVar11 = (byte *)*puVar4;
      }
      iVar5 = iVar5 + -1;
      uVar7 = (uint)*pbVar11;
      pbVar11 = pbVar11 + 1;
      if (iVar5 == 0) {
        iVar5 = (*(code *)puVar4[3])(param_1);
        if (iVar5 == 0) {
          return 0;
        }
        iVar5 = puVar4[1];
        pbVar11 = (byte *)*puVar4;
      }
      iVar5 = iVar5 + -1;
      bVar3 = *pbVar11;
      pbVar11 = pbVar11 + 1;
      puVar9 = (uint *)param_1[0x36];
      for (iVar8 = 0; iVar8 < param_1[9]; iVar8 = iVar8 + 1) {
        if (uVar7 == *puVar9) goto LAB_005f9360;
        puVar9 = puVar9 + 0x15;
      }
      iVar8 = *param_1;
      *(undefined4 *)(iVar8 + 0x14) = 5;
      *(uint *)(iVar8 + 0x18) = uVar7;
      (**(code **)*param_1)();
LAB_005f9360:
      *piStack_14 = (int)puVar9;
      puVar9[5] = (int)(uint)bVar3 >> 4;
      puVar9[6] = bVar3 & 0xf;
      iVar8 = *param_1;
      *(uint *)(iVar8 + 0x18) = uVar7;
      *(uint *)(iVar8 + 0x1c) = puVar9[5];
      *(uint *)(iVar8 + 0x20) = puVar9[6];
      *(undefined4 *)(*param_1 + 0x14) = 0x68;
      (**(code **)(*param_1 + 4))(param_1,1);
      iStack_28 = iStack_28 + 1;
      piStack_14 = piStack_14 + 1;
    } while (iStack_28 < (int)uVar6);
  }
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar11 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  pbVar12 = pbVar11 + 1;
  param_1[100] = (uint)*pbVar11;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar12 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  pbVar11 = pbVar12 + 1;
  param_1[0x65] = (uint)*pbVar12;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar11 = (byte *)*puVar4;
  }
  bVar3 = *pbVar11;
  param_1[0x66] = (int)(uint)bVar3 >> 4;
  param_1[0x67] = bVar3 & 0xf;
  iVar8 = *param_1;
  *(int *)(iVar8 + 0x18) = param_1[100];
  *(int *)(iVar8 + 0x1c) = param_1[0x65];
  *(int *)(iVar8 + 0x20) = param_1[0x66];
  *(int *)(iVar8 + 0x24) = param_1[0x67];
  *(undefined4 *)(*param_1 + 0x14) = 0x69;
  (**(code **)(*param_1 + 4))(param_1,1);
  *(undefined4 *)(param_1[0x6e] + 0x14) = 0;
  param_1[0x24] = param_1[0x24] + 1;
  *puVar4 = pbVar11 + 1;
  puVar4[1] = iVar5 + -1;
  return 1;
}

