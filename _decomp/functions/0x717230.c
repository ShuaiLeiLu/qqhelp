// rea decompile_all
// name: FUN_00717230
// address: 0x717230
// body: available
// range: 0x717230-0x7173a9 inclusive
// range: 0x7173b4-0x7173bd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x717251 (push 0x7173aa followed by fs-segment stack chaining); handler 0x7173aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00717230(int param_1,int param_2,char param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  undefined1 auStack_c [8];
  
  puStack_20 = auStack_c + 8;
  local_10 = 0;
  puStack_24 = &LAB_007173aa;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      if (((*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar3 * 0x68) == '\x01') ||
          ((*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar3 * 0x68) == '\x02' &&
           (*(int *)(*(int *)(param_1 + 0xa0) + 0x10 + iVar3 * 0x68) <
            *(int *)(*(int *)(*(int *)(param_1 + 0xa0) + 0xc + iVar3 * 0x68) + 0x58))))) &&
         (*(int *)(*(int *)(param_1 + 0xa0) + 4 + iVar3 * 0x68) == param_2)) {
        local_10 = local_10 + 1;
      }
      if ((((param_3 != '\0') && (*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar3 * 0x68) == '\0')
           ) && (piVar1 = *(int **)(*(int *)(param_1 + 0xa0) + 8 + iVar3 * 0x68),
                piVar1 != (int *)0x0)) && (*piVar1 == param_2)) {
        local_10 = local_10 + 1;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      if (((*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + iVar3 * 0x68) == '\x01') ||
          ((*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + iVar3 * 0x68) == '\x02' &&
           (*(int *)(*(int *)(param_1 + 0xa4) + 0x10 + iVar3 * 0x68) <
            *(int *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + iVar3 * 0x68) + 0x58))))) &&
         (*(int *)(*(int *)(param_1 + 0xa4) + 4 + iVar3 * 0x68) == param_2)) {
        local_10 = local_10 + 1;
      }
      if (((param_3 != '\0') && (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + iVar3 * 0x68) == '\0'))
         && ((piVar1 = *(int **)(*(int *)(param_1 + 0xa4) + 8 + iVar3 * 0x68), piVar1 != (int *)0x0
             && (*piVar1 == param_2)))) {
        local_10 = local_10 + 1;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_28;
  return local_10;
}

