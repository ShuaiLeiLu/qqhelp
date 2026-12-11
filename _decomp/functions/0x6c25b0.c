// rea decompile_all
// name: FUN_006c25b0
// address: 0x6c25b0
// body: available
// range: 0x6c25b0-0x6c26f9 inclusive
// range: 0x6c2704-0x6c270d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c25d1 (push 0x6c26fa followed by fs-segment stack chaining); handler 0x6c26fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_006c25b0(int param_1,int param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 local_a;
  undefined1 local_9;
  undefined1 local_8 [4];
  
  puStack_1c = local_8 + 4;
  local_9 = 0;
  local_a = 0;
  puStack_20 = &LAB_006c26fa;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (param_1 == 0) {
    *in_FS_OFFSET = uStack_24;
  }
  else {
    iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 4));
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      do {
        iVar4 = *(int *)(*(int *)(param_1 + 4) + iVar5 * 4);
        iVar1 = *(int *)(iVar4 + 0x13c);
        if (iVar1 == 0) {
          if (*(int *)(iVar4 + 0x138) != 0) {
LAB_006c2613:
            local_a = 1;
            break;
          }
        }
        else if (0 < iVar1) goto LAB_006c2613;
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 4));
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      bVar6 = true;
      do {
        FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x148),
                     &DAT_006c2718);
        if ((((bVar6) &&
             (iVar4 = FUN_00717230(*(undefined4 *)PTR_DAT_0078692c,
                                   **(undefined4 **)(*(int *)(param_1 + 4) + iVar5 * 4),1),
             iVar4 == 0)) &&
            (*(int *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x18) <= param_2)) &&
           ((cVar2 = FUN_006fe88c(*(undefined4 *)PTR_DAT_0078692c,
                                  **(undefined4 **)(*(int *)(param_1 + 4) + iVar5 * 4),0xffffffff),
            cVar2 != '\0' ||
            ((((iVar4 = *(int *)(*(int *)(param_1 + 4) + iVar5 * 4), *(char *)(iVar4 + 0x7d) != '\0'
               && (*(int *)(iVar4 + 0x14) <= *(int *)(*(int *)PTR_DAT_0078692c + 100))) &&
              ((*(char *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x7e) == '\0' ||
               (*PTR_DAT_00787470 != '\0')))) &&
             ((*(char *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x7f) == '\0' ||
              (cVar2 = FUN_00724158(*(undefined4 *)PTR_DAT_0078692c), cVar2 != '\0')))))))) {
          local_9 = local_a;
          break;
        }
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
        bVar6 = iVar3 == 0;
      } while (!bVar6);
    }
    *in_FS_OFFSET = uStack_24;
  }
  return local_9;
}

