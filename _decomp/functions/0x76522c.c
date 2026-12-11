// rea decompile_all
// name: FUN_0076522c
// address: 0x76522c
// body: available
// range: 0x76522c-0x76541a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076522c(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  FUN_006be880(*(undefined4 *)PTR_DAT_00786530);
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x3d4) + 0x22c));
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x3d4) + 0x22c),iVar5);
      cVar1 = FUN_006f1f18(*(undefined4 *)(iVar3 + 0xc));
      if (cVar1 == '\0') {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x3d4) + 0x22c),iVar5);
        FUN_00495f30(uVar4,1);
      }
      else {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x3d4) + 0x22c),iVar5);
        FUN_00495f30(uVar4,0);
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x410) + 0x22c));
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x410) + 0x22c),iVar5);
      cVar1 = FUN_006f1f18(*(undefined4 *)(iVar3 + 0xc));
      if (cVar1 == '\0') {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x410) + 0x22c),iVar5);
        FUN_00495f30(uVar4,1);
      }
      else {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x410) + 0x22c),iVar5);
        FUN_00495f30(uVar4,0);
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x450) + 0x22c));
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x450) + 0x22c),iVar5);
      cVar1 = FUN_0069cd5c(*(undefined4 *)(iVar3 + 0xc));
      if (cVar1 == '\0') {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x450) + 0x22c),iVar5);
        FUN_00495f30(uVar4,1);
      }
      else {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x450) + 0x22c),iVar5);
        FUN_00495f30(uVar4,0);
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x468) + 0x22c));
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x468) + 0x22c),iVar5);
      cVar1 = FUN_0069cd5c(*(undefined4 *)(iVar3 + 0xc));
      if (cVar1 == '\0') {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x468) + 0x22c),iVar5);
        FUN_00495f30(uVar4,1);
      }
      else {
        uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x468) + 0x22c),iVar5);
        FUN_00495f30(uVar4,0);
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

