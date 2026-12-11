// rea decompile_all
// name: FUN_0074792c
// address: 0x74792c
// body: available
// range: 0x74792c-0x747c15 inclusive
// range: 0x747c20-0x747c29 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74794e (push 0x747c16 followed by fs-segment stack chaining); handler 0x747c16 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0074792c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_20;
  int local_1c;
  int local_10;
  undefined1 local_c [8];
  
  puStack_30 = local_c + 8;
  piVar6 = (int *)(param_4 + -4);
  puStack_34 = &LAB_00747c16;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar3 = FUN_00747894(param_1,param_2,param_3,param_4);
  if (iVar3 < 1) {
    *in_FS_OFFSET = uStack_38;
  }
  else {
    iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_HBFirstSeedEdt_00747c30);
    iVar3 = *(int *)(*(int *)(*piVar6 + 0x220) + iVar3 * 4);
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_HBFirstSeed_00747c54);
    if ((cVar2 != '\0') &&
       (local_1c = FUN_00406858(*(undefined4 *)(*piVar6 + 0x13c)), -1 < local_1c + -1)) {
      iVar4 = 0;
      do {
        if (((**(int **)(*(int *)(*piVar6 + 0x13c) + iVar4 * 8) == iVar3) &&
            (((iVar5 = *(int *)(*(int *)(*piVar6 + 0x13c) + iVar4 * 8),
              *(char *)(iVar5 + 0x25) == '\0' || (*(int *)(iVar5 + 0x18) <= param_1)) &&
             (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                   **(undefined4 **)(*(int *)(*piVar6 + 0x13c) + iVar4 * 8)),
             cVar2 == '\0')))) && (0 < *(int *)(*(int *)(*piVar6 + 0x13c) + 4 + iVar4 * 8))) {
          uVar1 = *(undefined4 *)(*(int *)(*piVar6 + 0x13c) + iVar4 * 8);
          *in_FS_OFFSET = uStack_38;
          return uVar1;
        }
        iVar4 = iVar4 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    iVar3 = *(int *)(*piVar6 + 0x230);
    local_10 = -1;
    local_1c = FUN_00406860(*(undefined4 *)(*piVar6 + 0x220));
    if (-1 < local_1c) {
      local_1c = local_1c + 1;
      iVar4 = 0;
      do {
        if (iVar3 == *(int *)(*(int *)(*piVar6 + 0x220) + iVar4 * 4)) {
          local_10 = iVar4;
          break;
        }
        iVar4 = iVar4 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    if ((-1 < local_10) &&
       (local_1c = FUN_00406858(*(undefined4 *)(*piVar6 + 0x220)), -1 < local_1c + -1)) {
      iVar3 = 0;
      do {
        iVar4 = FUN_00406858(*(undefined4 *)(*piVar6 + 0x220));
        iVar4 = *(int *)(*(int *)(*piVar6 + 0x220) + ((local_10 + iVar3) % iVar4) * 4);
        local_20 = FUN_00406858(*(undefined4 *)(*piVar6 + 0x13c));
        if (-1 < local_20 + -1) {
          iVar5 = 0;
          do {
            if (((**(int **)(*(int *)(*piVar6 + 0x13c) + iVar5 * 8) == iVar4) &&
                ((*(char *)(*(int *)(*(int *)(*piVar6 + 0x13c) + iVar5 * 8) + 0x25) == '\0' ||
                 (*(int *)(*(int *)(*(int *)(*piVar6 + 0x13c) + iVar5 * 8) + 0x18) <= param_1)))) &&
               ((cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                      **(undefined4 **)(*(int *)(*piVar6 + 0x13c) + iVar5 * 8)),
                cVar2 == '\0' && (0 < *(int *)(*(int *)(*piVar6 + 0x13c) + 4 + iVar5 * 8))))) {
              uVar1 = *(undefined4 *)(*(int *)(*piVar6 + 0x13c) + iVar5 * 8);
              *in_FS_OFFSET = uStack_38;
              return uVar1;
            }
            iVar5 = iVar5 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
        iVar3 = iVar3 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    local_1c = FUN_00406858(*(undefined4 *)(*piVar6 + 0x13c));
    if (-1 < local_1c + -1) {
      iVar3 = 0;
      do {
        cVar2 = FUN_0074179c(*piVar6,**(undefined4 **)(*(int *)(*piVar6 + 0x13c) + iVar3 * 8));
        if (((cVar2 != '\0') &&
            (((iVar4 = *(int *)(*(int *)(*piVar6 + 0x13c) + iVar3 * 8),
              *(char *)(iVar4 + 0x25) == '\0' || (*(int *)(iVar4 + 0x18) <= param_1)) &&
             (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                   **(undefined4 **)(*(int *)(*piVar6 + 0x13c) + iVar3 * 8)),
             cVar2 == '\0')))) && (0 < *(int *)(*(int *)(*piVar6 + 0x13c) + 4 + iVar3 * 8))) {
          uVar1 = *(undefined4 *)(*(int *)(*piVar6 + 0x13c) + iVar3 * 8);
          *in_FS_OFFSET = uStack_38;
          return uVar1;
        }
        iVar3 = iVar3 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    *in_FS_OFFSET = uStack_38;
  }
  return 0;
}

