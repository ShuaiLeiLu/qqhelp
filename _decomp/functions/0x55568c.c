// rea decompile_all
// name: FUN_0055568c
// address: 0x55568c
// body: available
// range: 0x55568c-0x55575b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0055568c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 local_28 [8];
  undefined1 local_20 [16];
  undefined1 local_10 [8];
  undefined4 local_8;
  
  *(undefined4 *)(param_4 + -4) = 0;
  iVar2 = *(int *)(*(int *)(param_4 + -8) + 1000);
  if ((iVar2 == 0) || (*(int *)(iVar2 + 0x7c) == 0)) {
    *(undefined4 *)(param_4 + -4) = 0;
  }
  else {
    *(undefined4 *)(param_4 + -4) = *(undefined4 *)(*(int *)(iVar2 + 0x7c) + 0x39);
  }
  local_8._0_2_ = (short)param_1;
  iVar2 = (int)(short)local_8;
  local_8._2_2_ = (short)((uint)param_1 >> 0x10);
  iVar4 = (int)local_8._2_2_;
  local_8 = param_1;
  FUN_00407b80(iVar2 + *(int *)(param_4 + -4),iVar4,local_28);
  FUN_00459cf4(*(undefined4 *)(param_4 + -8),local_28,local_10);
  iVar2 = FUN_0043e37c(*(undefined4 *)(*(int *)(param_4 + -8) + 0x37c));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      FUN_00555e10(*(undefined4 *)(param_4 + -8),iVar4,local_20);
      cVar1 = FUN_00407b88(local_20,local_10);
      if (cVar1 != '\0') {
        uVar3 = FUN_0043e3b8(*(undefined4 *)(*(int *)(param_4 + -8) + 0x37c),iVar4);
        return uVar3;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return 0xfffffffe;
}

