// rea decompile_all
// name: FUN_00473038
// address: 0x473038
// body: available
// range: 0x473038-0x4731a8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00473038(int param_1,char param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  char extraout_DL;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar4 = extraout_DL;
  }
  FUN_00472644(param_1,0);
  *(undefined4 *)(param_1 + 0x50) = DAT_004731ac;
  FUN_00459920(param_1,0);
  FUN_00459944(param_1,0);
  FUN_0045996c(param_1,0x140);
  FUN_00459990(param_1,0xf0);
  piVar2 = (int *)FUN_0043cf00(PTR_PTR_00434ed4,1);
  *(int **)(param_1 + 0x240) = piVar2;
  uVar5 = 0x31;
  uVar3 = (**(code **)PTR_DAT_00786acc)();
  (**(code **)(*piVar2 + 0x40))(piVar2,uVar3,*piVar2,uVar5);
  uVar3 = (**(code **)PTR_DAT_00786acc)();
  (**(code **)(**(int **)(param_1 + 0x240) + 0x34))(*(int **)(param_1 + 0x240),uVar3);
  iVar1 = *(int *)(param_1 + 0x240);
  *(int *)(iVar1 + 0x14) = param_1;
  *(undefined1 **)(iVar1 + 0x10) = &LAB_00473964;
  uVar3 = FUN_0043667c(PTR_PTR_00454c6c,1);
  *(undefined4 *)(param_1 + 0x238) = uVar3;
  FUN_00458d8c(uVar3,param_1);
  *(undefined1 *)(param_1 + 0x228) = DAT_004731b0;
  *(undefined1 *)(param_1 + 0x229) = 2;
  *(undefined1 *)(param_1 + 0x22b) = 0;
  *(undefined1 *)(param_1 + 0x231) = 3;
  *(undefined1 *)(param_1 + 0x244) = 0;
  *(undefined4 *)(param_1 + 0x25c) = *(undefined4 *)(DAT_0078af30 + 0x40);
  *(undefined1 *)(param_1 + 0x235) = 1;
  uVar3 = FUN_004042f0(param_1);
  *(undefined4 *)(param_1 + 0xb8) = uVar3;
  *(undefined1 *)(param_1 + 0x2e1) = 0xff;
  *(undefined4 *)(param_1 + 0x2ec) = 0;
  FUN_00473cc8(param_1,0);
  FUN_0045a374(param_1,0);
  FUN_0045a2dc(param_1,0);
  FUN_00460c5c(param_1,1);
  FUN_00478384(DAT_0078af30,param_1);
  *(undefined4 *)(param_1 + 0x2e4) = 10;
  if (cVar4 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = 0x32;
  }
  return param_1;
}

