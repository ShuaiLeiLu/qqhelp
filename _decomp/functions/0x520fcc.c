// rea decompile_all
// name: FUN_00520fcc
// address: 0x520fcc
// body: available
// range: 0x520fcc-0x521119 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00520fcc(int param_1,int param_2,char param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  if ((param_3 == '\0') || (*(char *)(*(int *)(param_1 + 0x38) + 0x58) == '\0')) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  FUN_0046e1d0(param_2,uVar3);
  if (param_3 == '\0') {
    *(byte *)(param_2 + 0x69) = ~DAT_0052111c & *(byte *)(param_2 + 0x69);
  }
  else {
    *(byte *)(param_2 + 0x69) = DAT_0052111c | *(byte *)(param_2 + 0x69);
  }
  iVar1 = FUN_0046c608(*(undefined4 *)(param_2 + 0x34));
  if (-1 < iVar1 + -1) {
    iVar4 = 0;
    do {
      if (param_3 == '\0') {
        iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
        if (*(code **)(iVar2 + 0x98) == FUN_0051de00) {
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
          *(undefined4 *)(iVar2 + 0x98) = 0;
          *(undefined4 *)(iVar2 + 0x9c) = 0;
        }
        iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
        if (*(code **)(iVar2 + 0xa0) == FUN_0051f580) {
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
          *(undefined4 *)(iVar2 + 0xa0) = 0;
          *(undefined4 *)(iVar2 + 0xa4) = 0;
        }
      }
      else {
        iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
        if (*(short *)(iVar2 + 0x9a) == 0) {
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
          *(int *)(iVar2 + 0x9c) = param_1;
          *(code **)(iVar2 + 0x98) = FUN_0051de00;
        }
        iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
        if (*(short *)(iVar2 + 0xa2) == 0) {
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
          *(int *)(iVar2 + 0xa4) = param_1;
          *(code **)(iVar2 + 0xa0) = FUN_0051f580;
        }
      }
      FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar4);
      FUN_00520ec4();
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

