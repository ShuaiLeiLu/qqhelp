// rea decompile_all
// name: FUN_005f94e4
// address: 0x5f94e4
// body: available
// range: 0x5f94e4-0x5f9815 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f94e4(int *param_1)

{
  int iVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  undefined1 *puVar8;
  byte *pbVar9;
  int iVar10;
  uint uStack_138;
  int iStack_134;
  byte *pbStack_12c;
  byte *pbStack_128;
  byte bStack_123;
  byte bStack_122;
  byte bStack_121;
  byte bStack_120;
  byte bStack_11f;
  byte bStack_11e;
  byte bStack_11d;
  byte bStack_11c;
  byte bStack_11b;
  byte bStack_11a;
  byte bStack_119;
  byte bStack_118;
  byte bStack_117;
  byte bStack_116;
  byte bStack_115;
  byte bStack_114;
  byte abStack_110 [256];
  
  puVar5 = (undefined4 *)param_1[6];
  iVar6 = puVar5[1];
  puVar8 = (undefined1 *)*puVar5;
  if (iVar6 == 0) {
    iVar6 = (*(code *)puVar5[3])(param_1);
    if (iVar6 == 0) {
      return 0;
    }
    iVar6 = puVar5[1];
    puVar8 = (undefined1 *)*puVar5;
  }
  iVar6 = iVar6 + -1;
  uVar2 = *puVar8;
  puVar8 = puVar8 + 1;
  if (iVar6 == 0) {
    iVar6 = (*(code *)puVar5[3])(param_1);
    if (iVar6 == 0) {
      return 0;
    }
    iVar6 = puVar5[1];
    puVar8 = (undefined1 *)*puVar5;
  }
  iVar6 = iVar6 + -1;
  pbVar9 = puVar8 + 1;
  iVar1 = CONCAT11(uVar2,*puVar8) - 2;
  do {
    if (iVar1 < 0x11) {
      if (iVar1 != 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0xb;
        (**(code **)*param_1)();
      }
      *puVar5 = pbVar9;
      puVar5[1] = iVar6;
      return 1;
    }
    if (iVar6 == 0) {
      iVar6 = (*(code *)puVar5[3])(param_1);
      if (iVar6 == 0) {
        return 0;
      }
      iVar6 = puVar5[1];
      pbVar9 = (byte *)*puVar5;
    }
    iVar6 = iVar6 + -1;
    bVar3 = *pbVar9;
    uStack_138 = (uint)bVar3;
    pbVar9 = pbVar9 + 1;
    iVar10 = *param_1;
    *(undefined4 *)(iVar10 + 0x14) = 0x50;
    *(uint *)(iVar10 + 0x18) = uStack_138;
    (**(code **)(*param_1 + 4))(param_1,1);
    iVar10 = 1;
    iStack_134 = 0;
    pbStack_12c = &bStack_123;
    do {
      if (iVar6 == 0) {
        iVar6 = (*(code *)puVar5[3])(param_1);
        if (iVar6 == 0) {
          return 0;
        }
        iVar6 = puVar5[1];
        pbVar9 = (byte *)*puVar5;
      }
      bVar4 = *pbVar9;
      pbVar9 = pbVar9 + 1;
      *pbStack_12c = bVar4;
      iStack_134 = iStack_134 + (uint)bVar4;
      pbStack_12c = pbStack_12c + 1;
      iVar6 = iVar6 + -1;
      iVar10 = iVar10 + 1;
    } while (iVar10 < 0x11);
    iVar10 = *param_1;
    *(uint *)(iVar10 + 0x18) = (uint)bStack_123;
    *(uint *)(iVar10 + 0x1c) = (uint)bStack_122;
    *(uint *)(iVar10 + 0x20) = (uint)bStack_121;
    *(uint *)(iVar10 + 0x24) = (uint)bStack_120;
    *(uint *)(iVar10 + 0x28) = (uint)bStack_11f;
    *(uint *)(iVar10 + 0x2c) = (uint)bStack_11e;
    *(uint *)(iVar10 + 0x30) = (uint)bStack_11d;
    *(uint *)(iVar10 + 0x34) = (uint)bStack_11c;
    *(undefined4 *)(*param_1 + 0x14) = 0x56;
    (**(code **)(*param_1 + 4))(param_1,2);
    iVar10 = *param_1;
    *(uint *)(iVar10 + 0x18) = (uint)bStack_11b;
    *(uint *)(iVar10 + 0x1c) = (uint)bStack_11a;
    *(uint *)(iVar10 + 0x20) = (uint)bStack_119;
    *(uint *)(iVar10 + 0x24) = (uint)bStack_118;
    *(uint *)(iVar10 + 0x28) = (uint)bStack_117;
    *(uint *)(iVar10 + 0x2c) = (uint)bStack_116;
    *(uint *)(iVar10 + 0x30) = (uint)bStack_115;
    *(uint *)(iVar10 + 0x34) = (uint)bStack_114;
    *(undefined4 *)(*param_1 + 0x14) = 0x56;
    (**(code **)(*param_1 + 4))(param_1,2);
    if ((0x100 < iStack_134) || (iVar1 + -0x11 < iStack_134)) {
      *(undefined4 *)(*param_1 + 0x14) = 8;
      (**(code **)*param_1)();
    }
    iVar10 = 0;
    pbStack_128 = abStack_110;
    if (0 < iStack_134) {
      do {
        if (iVar6 == 0) {
          iVar6 = (*(code *)puVar5[3])(param_1);
          if (iVar6 == 0) {
            return 0;
          }
          iVar6 = puVar5[1];
          pbVar9 = (byte *)*puVar5;
        }
        iVar6 = iVar6 + -1;
        *pbStack_128 = *pbVar9;
        pbVar9 = pbVar9 + 1;
        iVar10 = iVar10 + 1;
        pbStack_128 = pbStack_128 + 1;
      } while (iVar10 < iStack_134);
    }
    iVar1 = (iVar1 + -0x11) - iStack_134;
    if ((bVar3 & 0x10) == 0) {
      iVar10 = uStack_138 + 0x2d;
    }
    else {
      iVar10 = uStack_138 + 0x21;
      uStack_138 = uStack_138 - 0x10;
    }
    if (((int)uStack_138 < 0) || (3 < (int)uStack_138)) {
      iVar7 = *param_1;
      *(undefined4 *)(iVar7 + 0x14) = 0x1e;
      *(uint *)(iVar7 + 0x18) = uStack_138;
      (**(code **)*param_1)();
    }
    if (param_1[iVar10] == 0) {
      iVar7 = FUN_005facd4(param_1);
      param_1[iVar10] = iVar7;
    }
    FUN_005edfe4();
    FUN_005edfe4();
  } while( true );
}

