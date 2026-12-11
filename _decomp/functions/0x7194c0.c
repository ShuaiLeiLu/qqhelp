// rea decompile_all
// name: FUN_007194c0
// address: 0x7194c0
// body: available
// range: 0x7194c0-0x7195e4 inclusive
// range: 0x7195ef-0x7195f8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7194db (push 0x7195e5 followed by fs-segment stack chaining); handler 0x7195e5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_007194c0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  
  iStack_20 = (int)register0x00000010 + -4;
  puStack_24 = &LAB_007195e5;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  piVar1 = (int *)FUN_00428d5c(DAT_0078dc18,*(int *)(DAT_0078dc18 + 8) + -1);
  if (*piVar1 == **(int **)(*(int *)(param_4 + -4) + 0x118)) {
    *in_FS_OFFSET = uStack_28;
  }
  else {
    iVar4 = *(int *)(DAT_0078dc18 + 8) + -1;
    if (-1 < iVar4) {
      do {
        piVar1 = (int *)FUN_00428d5c(DAT_0078dc18,iVar4);
        if (**(int **)(*(int *)(param_4 + -4) + 0x118) <= *piVar1) {
          iVar2 = FUN_00428d5c(DAT_0078dc18,iVar4);
          iVar2 = FUN_00406858(*(undefined4 *)(iVar2 + 8));
          if (-1 < iVar2 + -1) {
            iVar5 = 0;
            do {
              iVar3 = FUN_00428d5c(DAT_0078dc18,iVar4);
              if (*(int *)**(undefined4 **)(*(int *)(iVar3 + 8) + iVar5 * 4) == param_1) {
                iVar2 = FUN_00723d7c(*(undefined4 *)(param_4 + -4),param_1);
                if (iVar2 == 0) {
                  *in_FS_OFFSET = uStack_28;
                  return 1;
                }
                iVar3 = FUN_00428d5c(DAT_0078dc18,iVar4);
                if (*(int *)(iVar2 + 8) < *(int *)(*(int *)(*(int *)(iVar3 + 8) + iVar5 * 4) + 8)) {
                  *in_FS_OFFSET = uStack_28;
                  return 1;
                }
                break;
              }
              iVar5 = iVar5 + 1;
              iVar2 = iVar2 + -1;
            } while (iVar2 != 0);
          }
        }
        iVar4 = iVar4 + -1;
      } while (iVar4 != -1);
    }
    *in_FS_OFFSET = uStack_28;
  }
  return 0;
}

