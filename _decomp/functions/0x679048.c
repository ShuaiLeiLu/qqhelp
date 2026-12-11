// rea decompile_all
// name: FUN_00679048
// address: 0x679048
// body: available
// range: 0x679048-0x6791a8 inclusive
// range: 0x6791b3-0x6791b9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67905f (push 0x6791a9 followed by fs-segment stack chaining); handler 0x6791a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00679048(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int extraout_EDX;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_1c = local_8 + 4;
  puStack_20 = &LAB_006791a9;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  (**(code **)(**(int **)(param_1 + 0x50c) + 0xd8))();
  local_c = 0;
  iVar5 = *(int *)(*(int *)PTR_DAT_00786758 + 8);
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    do {
      iVar1 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00786758,iVar4);
      iVar1 = FUN_004058e0(&DAT_006791c4,*(undefined4 *)(iVar1 + 4));
      if (iVar1 == 0) {
        iVar1 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00786758,iVar4);
        iVar1 = FUN_004058e0(&DAT_006791d4,*(undefined4 *)(iVar1 + 4));
        if (iVar1 == 0) {
          iVar1 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00786758,iVar4);
          iVar1 = FUN_004058e0(&DAT_006791e4,*(undefined4 *)(iVar1 + 4));
          if (iVar1 == 0) {
            uVar2 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00786758,iVar4);
            iVar1 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00786758,iVar4);
            (**(code **)(**(int **)(param_1 + 0x50c) + 0xd4))
                      (*(int **)(param_1 + 0x50c),*(undefined4 *)(iVar1 + 4),uVar2);
            iVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FirstToolBox_006791f0);
            piVar3 = (int *)FUN_00428d5c(*(undefined4 *)PTR_DAT_00786758,iVar4);
            if (*piVar3 >> 0x1f == extraout_EDX && *piVar3 == iVar1) {
              (**(code **)(**(int **)(param_1 + 0x50c) + 0xd0))(*(int **)(param_1 + 0x50c),local_c);
            }
            local_c = local_c + 1;
          }
        }
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  iVar5 = (**(code **)(**(int **)(param_1 + 0x50c) + 0xcc))();
  if (iVar5 == -1) {
    (**(code **)(**(int **)(param_1 + 0x50c) + 0xd0))(*(int **)(param_1 + 0x50c),0);
  }
  *in_FS_OFFSET = uStack_24;
  return;
}

