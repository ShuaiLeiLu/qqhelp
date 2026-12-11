// rea decompile_all
// name: FUN_005f04c0
// address: 0x5f04c0
// body: available
// range: 0x5f04c0-0x5f04cb inclusive
// range: 0x5f04db-0x5f05b2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005f04e7) */

void FUN_005f04c0(int *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  param_1[1] = 0;
  uVar1 = FUN_005f05f0(param_1);
  puVar2 = (undefined4 *)FUN_005f05b4(param_1,0x54);
  if (puVar2 == (undefined4 *)0x0) {
    FUN_005f05f4(param_1);
    iVar4 = *param_1;
    *(undefined4 *)(iVar4 + 0x14) = 0x36;
    *(undefined4 *)(iVar4 + 0x18) = 0;
    (**(code **)*param_1)();
  }
  *puVar2 = FUN_005ef9a8;
  iVar4 = 1;
  puVar2[1] = FUN_005efad8;
  puVar2[2] = FUN_005efb78;
  puVar2[3] = FUN_005efc4c;
  puVar2[4] = FUN_005efd30;
  puVar2[5] = FUN_005efd98;
  puVar2[6] = FUN_005efe00;
  puVar2[7] = FUN_005f00f0;
  puVar2[8] = FUN_005f0234;
  puVar2[9] = FUN_005f037c;
  puVar2[10] = FUN_005f0488;
  puVar2[0xc] = 1000000000;
  puVar2[0xb] = uVar1;
  puVar3 = puVar2 + 0xe;
  do {
    iVar4 = iVar4 + -1;
    *puVar3 = 0;
    puVar3[2] = 0;
    puVar3 = puVar3 + -1;
  } while (-1 < iVar4);
  puVar2[0x11] = 0;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0x54;
  param_1[1] = (int)puVar2;
  return;
}

