// rea decompile_all
// name: FUN_005fded4
// address: 0x5fded4
// body: available
// range: 0x5fded4-0x5fdf98 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fded4(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iStack_14;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x68);
  *(undefined4 **)(param_1 + 0x154) = puVar1;
  *puVar1 = FUN_005fd7e4;
  if (param_2 == 0) {
    iVar4 = (**(code **)(*(int *)(param_1 + 4) + 4))(param_1,1,0x500);
    piVar6 = puVar1 + 6;
    iVar7 = 0;
    do {
      iVar5 = iVar7 + 1;
      *piVar6 = iVar7 * 0x80 + iVar4;
      piVar6 = piVar6 + 1;
      iVar7 = iVar5;
    } while (iVar5 < 10);
    puVar1[0x10] = 0;
  }
  else {
    iStack_14 = 0;
    iVar7 = *(int *)(param_1 + 0x40);
    puVar1 = puVar1 + 0x10;
    for (; iStack_14 < *(int *)(param_1 + 0x38); iStack_14 = iStack_14 + 1) {
      uVar2 = FUN_005fabd8(*(undefined4 *)(iVar7 + 0x1c),*(undefined4 *)(iVar7 + 8));
      uVar3 = FUN_005fabd8(*(undefined4 *)(iVar7 + 0x20),*(undefined4 *)(iVar7 + 0xc));
      uVar2 = (**(code **)(*(int *)(param_1 + 4) + 0x14))
                        (param_1,1,0,*(undefined4 *)(iVar7 + 0xc),uVar3,uVar2);
      *puVar1 = uVar2;
      puVar1 = puVar1 + 1;
      iVar7 = iVar7 + 0x54;
    }
  }
  return;
}

