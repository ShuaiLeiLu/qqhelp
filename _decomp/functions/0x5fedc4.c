// rea decompile_all
// name: FUN_005fedc4
// address: 0x5fedc4
// body: available
// range: 0x5fedc4-0x5fef48 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_005fedc4(int *param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  
  bVar1 = true;
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x34);
  param_1[0x58] = (int)puVar2;
  *puVar2 = &DAT_005fe624;
  puVar2[1] = FUN_005fe678;
  puVar2[2] = 0;
  if (param_1[0x2e] != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x19;
    (**(code **)*param_1)();
  }
  iVar5 = param_1[0x10];
  puVar6 = puVar2 + 3;
  puVar3 = puVar2;
  for (iVar4 = 0; iVar4 < param_1[0xe]; iVar4 = iVar4 + 1) {
    puVar3 = *(undefined4 **)(iVar5 + 8);
    if ((puVar3 == (undefined4 *)param_1[0x39]) && (*(int *)(iVar5 + 0xc) == param_1[0x3a])) {
      if (param_1[0x2f] == 0) {
        *puVar6 = FUN_005fe80c;
      }
      else {
        *puVar6 = FUN_005fec34;
        puVar2[2] = 1;
      }
    }
    else {
      puVar3 = (undefined4 *)(*(int *)(iVar5 + 8) * 2);
      if ((puVar3 == (undefined4 *)param_1[0x39]) && (*(int *)(iVar5 + 0xc) == param_1[0x3a])) {
        bVar1 = false;
        *puVar6 = FUN_005fe858;
      }
      else {
        puVar3 = (undefined4 *)(*(int *)(iVar5 + 8) * 2);
        if ((puVar3 == (undefined4 *)param_1[0x39]) && (*(int *)(iVar5 + 0xc) * 2 == param_1[0x3a]))
        {
          if (param_1[0x2f] == 0) {
            *puVar6 = FUN_005fe8ec;
          }
          else {
            *puVar6 = FUN_005fe9a4;
            puVar2[2] = 1;
          }
        }
        else if ((param_1[0x39] % *(int *)(iVar5 + 8) == 0) &&
                (puVar3 = (undefined4 *)(param_1[0x3a] / *(int *)(iVar5 + 0xc)),
                param_1[0x3a] % *(int *)(iVar5 + 0xc) == 0)) {
          bVar1 = false;
          *puVar6 = FUN_005fe6fc;
        }
        else {
          *(undefined4 *)(*param_1 + 0x14) = 0x26;
          puVar3 = (undefined4 *)(**(code **)*param_1)();
        }
      }
    }
    puVar6 = puVar6 + 1;
    iVar5 = iVar5 + 0x54;
  }
  if ((param_1[0x2f] != 0) && (!bVar1)) {
    *(undefined4 *)(*param_1 + 0x14) = 99;
    puVar3 = (undefined4 *)(**(code **)(*param_1 + 4))(param_1,0);
  }
  return puVar3;
}

