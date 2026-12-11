// rea decompile_all
// name: FUN_004046d4
// address: 0x4046d4
// body: available
// range: 0x4046d4-0x404723 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004046d4(int *param_1,char *param_2)

{
  undefined2 *puVar1;
  int *piVar2;
  int iVar3;
  char cVar4;
  int *piVar5;
  int iVar6;
  
  iVar3 = 0;
  iVar6 = 0;
  cVar4 = *param_2;
  piVar2 = param_1;
  do {
    puVar1 = *(undefined2 **)(*piVar2 + -0x38);
    if (puVar1 != (undefined2 *)0x0) {
      iVar6 = CONCAT22((short)((uint)iVar6 >> 0x10),*puVar1);
      piVar5 = (int *)(puVar1 + 3);
      do {
        iVar3 = CONCAT31((int3)((uint)iVar3 >> 8),*(char *)((int)piVar5 + 6));
        if (*(char *)((int)piVar5 + 6) == cVar4) {
          while (((*(byte *)(iVar3 + 6 + (int)piVar5) ^ param_2[iVar3]) & 0xdf) == 0) {
            iVar3 = iVar3 + -1;
            if (iVar3 == 0) {
              return *piVar5 + (int)param_1;
            }
          }
          cVar4 = *param_2;
          iVar3 = CONCAT31((int3)((uint)iVar3 >> 8),*(undefined1 *)((int)piVar5 + 6));
        }
        piVar5 = (int *)(iVar3 + 7 + (int)piVar5);
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    piVar2 = *(int **)(*piVar2 + -0x24);
  } while (piVar2 != (int *)0x0);
  return 0;
}

