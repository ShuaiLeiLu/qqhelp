// rea decompile_all
// name: FUN_005f9ee4
// address: 0x5f9ee4
// body: available
// range: 0x5f9ee4-0x5fa04d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f9ee4(int *param_1)

{
  uint uVar1;
  undefined1 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  uint uStack_28;
  uint uStack_24;
  undefined1 auStack_20 [16];
  
  puVar3 = (undefined4 *)param_1[6];
  puVar7 = (undefined1 *)*puVar3;
  iVar5 = puVar3[1];
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar3[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    puVar7 = (undefined1 *)*puVar3;
    iVar5 = puVar3[1];
  }
  iVar5 = iVar5 + -1;
  uVar2 = *puVar7;
  puVar7 = puVar7 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar3[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    puVar7 = (undefined1 *)*puVar3;
    iVar5 = puVar3[1];
  }
  iVar5 = iVar5 + -1;
  puVar8 = puVar7 + 1;
  uVar1 = CONCAT11(uVar2,*puVar7) - 2;
  if ((int)uVar1 < 0xe) {
    if ((int)uVar1 < 1) {
      uStack_24 = 0;
    }
    else {
      uStack_24 = uVar1;
    }
  }
  else {
    uStack_24 = 0xe;
  }
  uStack_28 = 0;
  puVar7 = auStack_20;
  if (uStack_24 != 0) {
    do {
      if (iVar5 == 0) {
        iVar5 = (*(code *)puVar3[3])(param_1);
        if (iVar5 == 0) {
          return 0;
        }
        puVar8 = (undefined1 *)*puVar3;
        iVar5 = puVar3[1];
      }
      iVar5 = iVar5 + -1;
      *puVar7 = *puVar8;
      puVar8 = puVar8 + 1;
      uStack_28 = uStack_28 + 1;
      puVar7 = puVar7 + 1;
    } while (uStack_28 < uStack_24);
  }
  iVar6 = uVar1 - uStack_24;
  if (param_1[0x68] == 0xe0) {
    FUN_005f9ba0(param_1,auStack_20,uStack_24,iVar6);
  }
  else if (param_1[0x68] == 0xee) {
    FUN_005f9e04(param_1,auStack_20,uStack_24,iVar6);
  }
  else {
    iVar4 = *param_1;
    *(undefined4 *)(iVar4 + 0x14) = 0x44;
    *(int *)(iVar4 + 0x18) = param_1[0x68];
    (**(code **)*param_1)();
  }
  *puVar3 = puVar8;
  puVar3[1] = iVar5;
  if (0 < iVar6) {
    (**(code **)(param_1[6] + 0x10))(param_1,iVar6);
  }
  return 1;
}

