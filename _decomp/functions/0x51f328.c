// rea decompile_all
// name: FUN_0051f328
// address: 0x51f328
// body: available
// range: 0x51f328-0x51f44f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051f328(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = FUN_0046c608(param_1);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      if (*(char *)(param_4 + -1) == '\0') {
        iVar4 = FUN_0046c618(param_1,iVar5);
        if (*(code **)(iVar4 + 0x98) == FUN_0051de00) {
          iVar4 = FUN_0046c618(param_1,iVar5);
          *(undefined4 *)(iVar4 + 0x98) = 0;
          *(undefined4 *)(iVar4 + 0x9c) = 0;
        }
        iVar4 = FUN_0046c618(param_1,iVar5);
        if (*(code **)(iVar4 + 0xa0) == FUN_0051f580) {
          iVar4 = FUN_0046c618(param_1,iVar5);
          *(undefined4 *)(iVar4 + 0xa0) = 0;
          *(undefined4 *)(iVar4 + 0xa4) = 0;
        }
      }
      else {
        uVar3 = FUN_0046c618(param_1,iVar5);
        cVar1 = FUN_0051fcd0(*(undefined4 *)(param_4 + -8),uVar3);
        if (cVar1 == '\0') {
          iVar4 = FUN_0046c618(param_1,iVar5);
          if (*(short *)(iVar4 + 0x9a) == 0) {
            iVar4 = FUN_0046c618(param_1,iVar5);
            *(undefined4 *)(iVar4 + 0x9c) = *(undefined4 *)(param_4 + -8);
            *(code **)(iVar4 + 0x98) = FUN_0051de00;
          }
          iVar4 = FUN_0046c618(param_1,iVar5);
          if (*(short *)(iVar4 + 0xa2) == 0) {
            iVar4 = FUN_0046c618(param_1,iVar5);
            *(undefined4 *)(iVar4 + 0xa4) = *(undefined4 *)(param_4 + -8);
            *(code **)(iVar4 + 0xa0) = FUN_0051f580;
          }
        }
      }
      FUN_0046c618(param_1,iVar5);
      FUN_0051f328();
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

