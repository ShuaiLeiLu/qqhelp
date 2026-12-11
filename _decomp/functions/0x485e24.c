// rea decompile_all
// name: FUN_00485e24
// address: 0x485e24
// body: available
// range: 0x485e24-0x485eb2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00485e24(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  undefined1 local_14 [16];
  
  piVar1 = (int *)FUN_004859d4(*(undefined4 *)(param_4 + -4));
  (**(code **)(*piVar1 + 0x40))(piVar1,*(undefined4 *)(param_1 + 0x34));
  (**(code **)(*piVar1 + 0x34))(piVar1,*(undefined4 *)(param_1 + 0x30));
  iVar2 = FUN_0043b8dc(piVar1);
  FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00ff);
  uVar3 = (**(code **)(*piVar1 + 0x20))();
  puVar5 = local_14;
  uVar4 = (**(code **)(*piVar1 + 0x2c))();
  FUN_0042742c(0,0,uVar4,puVar5,uVar3);
  puVar5 = local_14;
  uVar3 = FUN_0043b8dc(piVar1);
  FUN_00436904(uVar3,puVar5);
  uVar6 = 0;
  uVar4 = 1;
  uVar3 = FUN_0043b8dc(piVar1);
  FUN_00467e90(param_1,uVar3,0,uVar4,param_2,uVar6);
  return;
}

