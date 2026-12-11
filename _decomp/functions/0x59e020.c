// rea decompile_all
// name: FUN_0059e020
// address: 0x59e020
// body: available
// range: 0x59e020-0x59e109 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0059e020(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 in_stack_00000004;
  undefined1 *in_stack_00000014;
  int *in_stack_00000018;
  int *local_10;
  int *local_8;
  
  local_8 = in_stack_00000018;
  *in_stack_00000018 = 0;
  *in_stack_00000014 = 0;
  puVar1 = (undefined4 *)(**(code **)PTR_DAT_00786ca4)();
  if (puVar1 == (undefined4 *)0x0) {
    iVar2 = (**(code **)PTR_DAT_00787520)();
    if (iVar2 == 0x2af9) {
      uVar3 = 0x2af9;
    }
    else if (iVar2 == 0x2afa) {
      uVar3 = 0x2afa;
    }
    else if (iVar2 == 0x2afb) {
      uVar3 = 0x2afb;
    }
    else if (iVar2 == 0x2afc) {
      uVar3 = 0x2af9;
    }
    else {
      uVar3 = 0x2af9;
    }
  }
  else {
    if ((*(short *)(puVar1 + 2) == 2) && (*(short *)((int)puVar1 + 10) == 4)) {
      for (local_10 = (int *)puVar1[3]; *local_10 != 0; local_10 = local_10 + 1) {
        iVar2 = FUN_0059df84();
        *local_8 = iVar2;
        if (iVar2 == 0) {
          return 8;
        }
        local_8 = (int *)(iVar2 + 0x1c);
      }
    }
    FUN_0040de20(in_stack_00000014,*puVar1,0x401,in_stack_00000004);
    uVar3 = 0;
  }
  return uVar3;
}

