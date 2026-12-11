// rea decompile_all
// name: FUN_005f9818
// address: 0x5f9818
// body: available
// range: 0x5f9818-0x5f9ab1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f9818(int *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  ushort uVar8;
  uint uVar9;
  ushort *puVar10;
  undefined1 *puVar11;
  byte *pbVar12;
  int iStack_24;
  int *piStack_14;
  
  puVar3 = (undefined4 *)param_1[6];
  iVar5 = puVar3[1];
  puVar11 = (undefined1 *)*puVar3;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar3[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar3[1];
    puVar11 = (undefined1 *)*puVar3;
  }
  iVar5 = iVar5 + -1;
  uVar1 = *puVar11;
  puVar11 = puVar11 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar3[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar3[1];
    puVar11 = (undefined1 *)*puVar3;
  }
  iVar5 = iVar5 + -1;
  pbVar12 = puVar11 + 1;
  iVar7 = CONCAT11(uVar1,*puVar11) - 2;
  do {
    iVar4 = iVar7;
    if (iVar4 < 1) {
      if (iVar4 != 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0xb;
        (**(code **)*param_1)();
      }
      *puVar3 = pbVar12;
      puVar3[1] = iVar5;
      return 1;
    }
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar3[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar3[1];
      pbVar12 = (byte *)*puVar3;
    }
    iVar5 = iVar5 + -1;
    bVar2 = *pbVar12;
    pbVar12 = pbVar12 + 1;
    iVar6 = (int)(uint)bVar2 >> 4;
    uVar9 = bVar2 & 0xf;
    iVar7 = *param_1;
    *(undefined4 *)(iVar7 + 0x14) = 0x51;
    *(uint *)(iVar7 + 0x18) = uVar9;
    *(int *)(iVar7 + 0x1c) = iVar6;
    (**(code **)(*param_1 + 4))(param_1,1);
    if (3 < uVar9) {
      iVar7 = *param_1;
      *(undefined4 *)(iVar7 + 0x14) = 0x1f;
      *(uint *)(iVar7 + 0x18) = uVar9;
      (**(code **)*param_1)();
    }
    if (param_1[uVar9 + 0x29] == 0) {
      iVar7 = FUN_005facbc(param_1);
      param_1[uVar9 + 0x29] = iVar7;
    }
    puVar10 = (ushort *)param_1[uVar9 + 0x29];
    iStack_24 = 0;
    piStack_14 = &DAT_00782cf8;
    do {
      if (iVar6 == 0) {
        if (iVar5 == 0) {
          iVar5 = (*(code *)puVar3[3])(param_1);
          if (iVar5 == 0) {
            return 0;
          }
          iVar5 = puVar3[1];
          pbVar12 = (byte *)*puVar3;
        }
        uVar8 = (ushort)*pbVar12;
      }
      else {
        if (iVar5 == 0) {
          iVar5 = (*(code *)puVar3[3])(param_1);
          if (iVar5 == 0) {
            return 0;
          }
          iVar5 = puVar3[1];
          pbVar12 = (byte *)*puVar3;
        }
        iVar5 = iVar5 + -1;
        bVar2 = *pbVar12;
        pbVar12 = pbVar12 + 1;
        if (iVar5 == 0) {
          iVar5 = (*(code *)puVar3[3])(param_1);
          if (iVar5 == 0) {
            return 0;
          }
          iVar5 = puVar3[1];
          pbVar12 = (byte *)*puVar3;
        }
        uVar8 = CONCAT11(bVar2,*pbVar12);
      }
      iVar5 = iVar5 + -1;
      pbVar12 = pbVar12 + 1;
      puVar10[*piStack_14] = uVar8;
      iStack_24 = iStack_24 + 1;
      piStack_14 = piStack_14 + 1;
    } while (iStack_24 < 0x40);
    if (1 < *(int *)(*param_1 + 0x68)) {
      iStack_24 = 0;
      do {
        iVar7 = *param_1;
        *(uint *)(iVar7 + 0x18) = (uint)*puVar10;
        *(uint *)(iVar7 + 0x1c) = (uint)puVar10[1];
        *(uint *)(iVar7 + 0x20) = (uint)puVar10[2];
        *(uint *)(iVar7 + 0x24) = (uint)puVar10[3];
        *(uint *)(iVar7 + 0x28) = (uint)puVar10[4];
        *(uint *)(iVar7 + 0x2c) = (uint)puVar10[5];
        *(uint *)(iVar7 + 0x30) = (uint)puVar10[6];
        *(uint *)(iVar7 + 0x34) = (uint)puVar10[7];
        *(undefined4 *)(*param_1 + 0x14) = 0x5d;
        (**(code **)(*param_1 + 4))(param_1,2);
        iStack_24 = iStack_24 + 8;
        puVar10 = puVar10 + 8;
      } while (iStack_24 < 0x40);
    }
    iVar7 = iVar4 + -0x41;
    if (iVar6 != 0) {
      iVar7 = iVar4 + -0x81;
    }
  } while( true );
}

