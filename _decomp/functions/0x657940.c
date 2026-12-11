// rea decompile_all
// name: FUN_00657940
// address: 0x657940
// body: available
// range: 0x657940-0x6579e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00657940(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  uVar2 = FUN_0045c4bc(param_1,param_4);
  uVar3 = uVar2 | 0x24;
  cVar1 = FUN_0045a80c(param_1);
  if (cVar1 != '\0') {
    uVar3 = uVar2 | 0x26;
  }
  iVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
  (**(code **)(**(int **)(iVar4 + 0xc) + 8))(*(int **)(iVar4 + 0xc),*(undefined4 *)(param_1 + 0x68))
  ;
  iVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
  FUN_00436648(*(undefined4 *)(iVar4 + 0x14),1);
  uVar9 = *(undefined4 *)(param_1 + 0x238);
  uVar5 = FUN_0056d5dc(uVar9);
  uVar8 = 0;
  uVar6 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
  uVar7 = FUN_0040579c(param_2);
  FUN_00511c04(uVar6,uVar7,1,uVar8,uVar5,uVar9,uVar3,param_3);
  return;
}

