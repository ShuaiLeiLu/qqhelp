// rea decompile_all
// name: FUN_007162d4
// address: 0x7162d4
// body: available
// range: 0x7162d4-0x7164a5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_007162d4(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  bool bVar5;
  int local_14;
  int local_10;
  int local_c;
  
  piVar4 = (int *)(param_4 + -4);
  local_c = 0;
  local_10 = 0;
  if (param_1 != 0) {
    if (param_1 == 1) {
      local_10 = 0x7fffffff;
      goto LAB_0071630b;
    }
    if (param_1 != 2) goto LAB_0071630b;
  }
  local_10 = 0;
LAB_0071630b:
  local_14 = FUN_00406858(*(undefined4 *)(*piVar4 + 0x13c));
  if (-1 < local_14 + -1) {
    iVar3 = 0;
    do {
      if ((((((0 < *(int *)(*(int *)(*piVar4 + 0x13c) + 4 + iVar3 * 8)) &&
             (iVar1 = *(int *)(*(int *)(*piVar4 + 0x13c) + iVar3 * 8),
             *(char *)(iVar1 + 0x7d) == '\0')) && (*(char *)(iVar1 + 0x154) == '\0')) &&
           ((bVar5 = *(int *)(iVar1 + 100) == 0, *(int *)(iVar1 + 100) < 1 &&
            (FUN_004056e8(*(undefined4 *)(iVar1 + 0x148),&DAT_007164b0), !bVar5)))) &&
          ((cVar2 = FUN_006c29c4(*(undefined4 *)PTR_DAT_00787630,
                                 **(undefined4 **)(*(int *)(*piVar4 + 0x13c) + iVar3 * 8)),
           cVar2 == '\0' &&
           ((*(char *)(*(int *)(*(int *)(*piVar4 + 0x13c) + iVar3 * 8) + 0x27) == '\0' &&
            (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                  **(undefined4 **)(*(int *)(*piVar4 + 0x13c) + iVar3 * 8)),
            cVar2 == '\0')))))) &&
         ((cVar2 = FUN_0074179c(*piVar4,**(undefined4 **)(*(int *)(*piVar4 + 0x13c) + iVar3 * 8)),
          cVar2 == '\0' &&
          (iVar1 = *(int *)(*(int *)(*piVar4 + 0x13c) + iVar3 * 8), *(char *)(iVar1 + 0x25) == '\0')
          ))) {
        if (param_1 == 0) {
          iVar1 = *(int *)(*(int *)(*piVar4 + 0x13c) + 4 + iVar3 * 8);
          if (local_10 < iVar1) {
            local_c = *(int *)(*piVar4 + 0x13c) + iVar3 * 8;
            local_10 = iVar1;
          }
        }
        else if (param_1 == 1) {
          if (*(int *)(iVar1 + 0x14) < local_10) {
            local_c = *(int *)(*piVar4 + 0x13c) + iVar3 * 8;
            local_10 = *(int *)(iVar1 + 0x14);
          }
        }
        else if (param_1 == 2) {
          if (local_10 < *(int *)(iVar1 + 0x74)) {
            local_c = *(int *)(*piVar4 + 0x13c) + iVar3 * 8;
            local_10 = *(int *)(iVar1 + 0x74);
          }
        }
        else {
          bVar5 = param_1 == 3;
          if ((bVar5) && (FUN_004056e8(*(undefined4 *)(iVar1 + 0x148),&DAT_007164c4), bVar5)) {
            return *(int *)(*piVar4 + 0x13c) + iVar3 * 8;
          }
        }
      }
      iVar3 = iVar3 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  return local_c;
}

