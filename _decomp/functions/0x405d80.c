// rea decompile_all
// name: FUN_00405d80
// address: 0x405d80
// body: available
// range: 0x405d80-0x405dcf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00405d80(short *param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  short *psVar6;
  bool bVar7;
  
  if (param_1 != (short *)0x0) {
    if (param_2 == (short *)0x0) {
      return 0;
    }
    iVar3 = (*(uint *)(param_1 + -2) >> 1) - 1;
    if (-1 < iVar3) {
      iVar1 = (*(uint *)(param_2 + -2) >> 1) - iVar3;
      bVar7 = iVar1 == 0;
      psVar5 = param_2;
      if (!bVar7 && iVar3 <= (int)(*(uint *)(param_2 + -2) >> 1)) {
LAB_00405da7:
        do {
          if (iVar1 != 0) {
            iVar1 = iVar1 + -1;
            psVar4 = psVar5 + 1;
            bVar7 = *param_1 == *psVar5;
            psVar5 = psVar4;
            if (!bVar7) goto LAB_00405da7;
          }
          if (!bVar7) {
            return 0;
          }
          iVar2 = iVar3;
          psVar6 = psVar5;
          psVar4 = param_1;
          do {
            psVar4 = psVar4 + 1;
            if (iVar2 == 0) break;
            iVar2 = iVar2 + -1;
            bVar7 = *psVar4 == *psVar6;
            psVar6 = psVar6 + 1;
          } while (bVar7);
          if (bVar7) {
            return (uint)((int)psVar5 - (int)param_2) >> 1;
          }
        } while( true );
      }
    }
  }
  return 0;
}

