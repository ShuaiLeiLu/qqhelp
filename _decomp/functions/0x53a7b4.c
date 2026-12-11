// rea decompile_all
// name: FUN_0053a7b4
// address: 0x53a7b4
// body: available
// range: 0x53a7b4-0x53a8a6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053a7b4(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_30 [12];
  int iStack_24;
  undefined1 auStack_20 [8];
  int iStack_18;
  
  if (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) == 0) {
    FUN_00407b80(0,0,param_3);
  }
  else {
    iVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    iVar2 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + param_2 * 0x38);
    uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar4 = FUN_00530800(uVar3,*(undefined4 *)(param_1 + 0x280),1);
    FUN_0053d1fc(param_1,auStack_30);
    iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
    iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    iVar6 = FUN_004b5f40(*(int *)(iVar6 + 0x788c) + param_2 * 0x38);
    uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar7 = FUN_00530800(uVar3,*(undefined4 *)(param_1 + 0x280),1);
    FUN_0053d1fc(param_1,auStack_20);
    FUN_00407b80((((iVar5 - iVar6) - iVar7) - iStack_18) + -1,
                 (((iVar1 - iVar2) - iVar4) - iStack_24) + -1,param_3);
  }
  return;
}

