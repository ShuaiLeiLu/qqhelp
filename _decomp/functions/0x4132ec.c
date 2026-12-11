// rea decompile_all
// name: FUN_004132ec
// address: 0x4132ec
// body: available
// range: 0x4132ec-0x413377 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004132ec(int param_1,int *param_2)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  if (DAT_0078a974 == '\0') {
    iVar4 = FUN_0040c9ac(param_1,param_2);
  }
  else {
    iVar3 = FUN_0040559c(param_1);
    iVar4 = FUN_00405928(param_2,iVar3);
    iVar6 = 1;
    if (0 < iVar3) {
      do {
        iVar4 = thunk_FUN_004057a8(param_2);
        *(undefined1 *)(iVar4 + -1 + iVar6) = *(undefined1 *)(param_1 + -1 + iVar6);
        uVar5 = (uint)*(byte *)(param_1 + -1 + iVar6);
        if ((*(byte *)((int)&DAT_00775858 + ((int)uVar5 >> 3)) >> (uVar5 & 7) & 1) == 0) {
          cVar2 = *(char *)(*param_2 + -1 + iVar6);
          iVar4 = CONCAT31((int3)((uint)*param_2 >> 8),cVar2 + -0x5b);
          if ((byte)(cVar2 + 0xbfU) < 0x1a) {
            iVar4 = thunk_FUN_004057a8(param_2);
            pcVar1 = (char *)(iVar4 + -1 + iVar6);
            *pcVar1 = *pcVar1 + ' ';
          }
        }
        else {
          iVar6 = iVar6 + 1;
          iVar4 = thunk_FUN_004057a8(param_2);
          *(undefined1 *)(iVar4 + -1 + iVar6) = *(undefined1 *)(param_1 + -1 + iVar6);
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 <= iVar3);
    }
  }
  return iVar4;
}

