// rea decompile_all
// name: FUN_004fd5dc
// address: 0x4fd5dc
// body: available
// range: 0x4fd5dc-0x4fd6cf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004fd5dc(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  cVar1 = FUN_004fcddc(*(undefined4 *)(param_4 + -4));
  if (cVar1 != '\0') {
    iVar2 = 1;
    cVar1 = FUN_0055a91c(param_1,*(undefined4 *)(*(int *)(param_4 + -4) + 0x118),
                         *(undefined4 *)(*(int *)(param_4 + -4) + 0x120));
    if (cVar1 == '\0') {
      cVar1 = FUN_004fce04(*(undefined4 *)(param_4 + -4));
      if (cVar1 != '\0') {
        iVar2 = 2;
        cVar1 = FUN_0055a91c(param_1,*(undefined4 *)(*(int *)(param_4 + -4) + 0xf0),
                             *(undefined4 *)(*(int *)(param_4 + -4) + 0xf8));
        if (cVar1 != '\0') {
          return 2;
        }
      }
      cVar1 = FUN_004fce18(*(undefined4 *)(param_4 + -4));
      if (cVar1 != '\0') {
        iVar2 = iVar2 + 1;
        cVar1 = FUN_0055a91c(param_1,*(undefined4 *)(*(int *)(param_4 + -4) + 200),
                             *(undefined4 *)(*(int *)(param_4 + -4) + 0xd0));
        if (cVar1 != '\0') {
          return iVar2;
        }
      }
      cVar1 = FUN_004fcdf0(*(undefined4 *)(param_4 + -4));
      if (cVar1 != '\0') {
        cVar1 = FUN_0055a91c(param_1,*(undefined4 *)(*(int *)(param_4 + -4) + 0x140),
                             *(undefined4 *)(*(int *)(param_4 + -4) + 0x148));
        if (cVar1 != '\0') {
          iVar3 = iVar2 + 1;
        }
      }
    }
    else {
      iVar3 = 1;
    }
  }
  return iVar3;
}

