// rea decompile_all
// name: FUN_00703458
// address: 0x703458
// body: available
// range: 0x703458-0x7035cc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00703458(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int in_stack_00000004;
  undefined4 local_14;
  undefined4 uStack_10;
  int local_8;
  
  local_8 = 0;
  local_14 = 0;
  uStack_10 = 0;
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 8));
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      puVar1 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4);
      if ((*(char *)((int)puVar1 + 0x45) != '\0') && (*(char *)(puVar1 + 0x19) == '\0')) {
        cVar4 = FUN_00719e84(*(undefined4 *)(in_stack_00000004 + -4),*puVar1);
        if (cVar4 == '\0') {
          iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4);
          if (((*(char *)(iVar2 + 0x44) == '\0') &&
              (*(int *)(iVar2 + 8) <= *(int *)(*(int *)(in_stack_00000004 + -4) + 100))) &&
             (*(int *)(iVar2 + 0x3c) <= **(int **)(*(int *)(in_stack_00000004 + -4) + 0x118))) {
            if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4) + 0x46) !=
                '\0') {
              cVar4 = FUN_00724158(*(undefined4 *)(in_stack_00000004 + -4));
              if ((cVar4 == '\0') || (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x158) < 2))
              goto LAB_007035bb;
            }
            iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4);
            if ((double)CONCAT44(uStack_10,local_14) < *(double *)(iVar2 + 0x48)) {
              iVar3 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4);
              local_14 = *(undefined4 *)(iVar3 + 0x48);
              uStack_10 = *(undefined4 *)(iVar3 + 0x4c);
              local_8 = iVar2;
            }
          }
        }
        else {
          iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4);
          if ((double)CONCAT44(uStack_10,local_14) < *(double *)(iVar2 + 0x50)) {
            iVar3 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar6 * 4);
            local_14 = *(undefined4 *)(iVar3 + 0x50);
            uStack_10 = *(undefined4 *)(iVar3 + 0x54);
            local_8 = iVar2;
          }
        }
      }
LAB_007035bb:
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return local_8;
}

