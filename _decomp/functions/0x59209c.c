// rea decompile_all
// name: FUN_0059209c
// address: 0x59209c
// body: available
// range: 0x59209c-0x59216f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059209c(int param_1,undefined4 param_2)

{
  char cVar1;
  byte bVar2;
  bool bVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = FUN_0040559c(param_1);
  bVar3 = false;
  bVar2 = 0;
  iVar7 = 0;
  iVar8 = 1;
  bVar4 = 0;
  if (0 < iVar5) {
    do {
      bVar2 = bVar4;
      cVar1 = *(char *)(param_1 + -1 + iVar8);
      if (cVar1 == '\r') {
        bVar3 = true;
      }
      if (cVar1 == '\n') {
        bVar2 = 1;
        iVar7 = iVar7 + 1;
      }
      iVar8 = iVar8 + 1;
      bVar4 = bVar2;
    } while (iVar8 <= iVar5);
  }
  if ((bool)(bVar3 & bVar2)) {
    FUN_00405928(param_2,iVar5 - iVar7);
    iVar7 = 1;
    iVar8 = 1;
    if (0 < iVar5) {
      do {
        cVar1 = *(char *)(param_1 + -1 + iVar7);
        if (cVar1 == '\n') {
          iVar8 = iVar8 + -1;
        }
        else if (cVar1 == '\r') {
          iVar6 = thunk_FUN_004057a8(param_2);
          *(undefined1 *)(iVar6 + -1 + iVar8) = 10;
        }
        else {
          iVar6 = thunk_FUN_004057a8(param_2);
          *(undefined1 *)(iVar6 + -1 + iVar8) = *(undefined1 *)(param_1 + -1 + iVar7);
        }
        iVar7 = iVar7 + 1;
        iVar8 = iVar8 + 1;
      } while (iVar7 <= iVar5);
    }
  }
  else {
    FUN_00405330(param_2,param_1);
    if ((bVar3) && (iVar7 = 1, 0 < iVar5)) {
      do {
        if (*(char *)(param_1 + -1 + iVar7) == '\r') {
          iVar8 = thunk_FUN_004057a8(param_2);
          *(undefined1 *)(iVar8 + -1 + iVar7) = 10;
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 <= iVar5);
    }
  }
  return;
}

