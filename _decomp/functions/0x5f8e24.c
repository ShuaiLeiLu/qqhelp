// rea decompile_all
// name: FUN_005f8e24
// address: 0x5f8e24
// body: available
// range: 0x5f8e24-0x5f91a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f8e24(int *param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  undefined1 *puVar8;
  byte *pbVar9;
  byte *pbVar10;
  uint uStack_18;
  
  puVar4 = (undefined4 *)param_1[6];
  iVar5 = puVar4[1];
  puVar8 = (undefined1 *)*puVar4;
  param_1[0x37] = param_2;
  param_1[0x38] = param_3;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    puVar8 = (undefined1 *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  uVar1 = *puVar8;
  puVar8 = puVar8 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    puVar8 = (undefined1 *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  uVar2 = *puVar8;
  pbVar9 = puVar8 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar9 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  param_1[0x35] = (uint)*pbVar9;
  pbVar9 = pbVar9 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar9 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  pbVar10 = pbVar9 + 1;
  param_1[8] = (uint)*pbVar9 << 8;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar10 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  param_1[8] = param_1[8] + (uint)*pbVar10;
  pbVar10 = pbVar10 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar10 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  pbVar9 = pbVar10 + 1;
  param_1[7] = (uint)*pbVar10 << 8;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar9 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  param_1[7] = param_1[7] + (uint)*pbVar9;
  pbVar9 = pbVar9 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar9 = (byte *)*puVar4;
  }
  param_1[9] = (uint)*pbVar9;
  iVar6 = *param_1;
  *(int *)(iVar6 + 0x18) = param_1[0x68];
  *(int *)(iVar6 + 0x1c) = param_1[7];
  *(int *)(iVar6 + 0x20) = param_1[8];
  *(int *)(iVar6 + 0x24) = param_1[9];
  *(undefined4 *)(*param_1 + 0x14) = 100;
  (**(code **)(*param_1 + 4))(param_1,1);
  if (*(int *)(param_1[0x6e] + 0x10) != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x3a;
    (**(code **)*param_1)();
  }
  if (((param_1[8] == 0) || (param_1[7] == 0)) || (param_1[9] < 1)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x20;
    (**(code **)*param_1)();
  }
  if (CONCAT11(uVar1,uVar2) - 8 != param_1[9] * 3) {
    *(undefined4 *)(*param_1 + 0x14) = 0xb;
    (**(code **)*param_1)();
  }
  if (param_1[0x36] == 0) {
    iVar6 = (**(code **)param_1[1])(param_1,1,param_1[9] * 0x54);
    param_1[0x36] = iVar6;
  }
  uStack_18 = 0;
  puVar7 = (uint *)param_1[0x36];
  do {
    iVar5 = iVar5 + -1;
    pbVar9 = pbVar9 + 1;
    if (param_1[9] <= (int)uStack_18) {
      *(undefined4 *)(param_1[0x6e] + 0x10) = 1;
      *puVar4 = pbVar9;
      puVar4[1] = iVar5;
      return 1;
    }
    puVar7[1] = uStack_18;
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar4[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar4[1];
      pbVar9 = (byte *)*puVar4;
    }
    iVar5 = iVar5 + -1;
    *puVar7 = (uint)*pbVar9;
    pbVar9 = pbVar9 + 1;
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar4[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar4[1];
      pbVar9 = (byte *)*puVar4;
    }
    iVar5 = iVar5 + -1;
    bVar3 = *pbVar9;
    pbVar9 = pbVar9 + 1;
    puVar7[2] = (int)(uint)bVar3 >> 4;
    puVar7[3] = bVar3 & 0xf;
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar4[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar4[1];
      pbVar9 = (byte *)*puVar4;
    }
    puVar7[4] = (uint)*pbVar9;
    iVar6 = *param_1;
    *(uint *)(iVar6 + 0x18) = *puVar7;
    *(uint *)(iVar6 + 0x1c) = puVar7[2];
    *(uint *)(iVar6 + 0x20) = puVar7[3];
    *(uint *)(iVar6 + 0x24) = puVar7[4];
    *(undefined4 *)(*param_1 + 0x14) = 0x65;
    (**(code **)(*param_1 + 4))(param_1,1);
    uStack_18 = uStack_18 + 1;
    puVar7 = puVar7 + 0x15;
  } while( true );
}

