// rea decompile_all
// name: FUN_0073dfac
// address: 0x73dfac
// body: available
// range: 0x73dfac-0x73e0a8 inclusive
// range: 0x73e0b3-0x73e0b9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73dfc6 (push 0x73e0a9 followed by fs-segment stack chaining); handler 0x73e0a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073dfac(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  int local_10;
  undefined1 local_c [8];
  
  puStack_24 = local_c + 8;
  piVar5 = (int *)(in_stack_00000004 + -4);
  puStack_28 = &LAB_0073e0a9;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  iVar2 = FUN_00406858(*(undefined4 *)(*piVar5 + 0x2d4));
  if (-1 < iVar2 + -2) {
    local_10 = iVar2 + -1;
    iVar4 = 0;
    do {
      if (iVar4 <= iVar2 + -1) {
        local_14 = ((iVar2 + -1) - iVar4) + 1;
        iVar3 = iVar4;
        do {
          if ((*(int *)(*(int *)(*(int *)(*piVar5 + 0x2d4) + iVar3 * 4) + 8) <
               *(int *)(*(int *)(*(int *)(*piVar5 + 0x2d4) + iVar4 * 4) + 8)) ||
             ((*(int *)(*(int *)(*(int *)(*piVar5 + 0x2d4) + iVar4 * 4) + 8) ==
               *(int *)(*(int *)(*(int *)(*piVar5 + 0x2d4) + iVar3 * 4) + 8) &&
              (*(int *)(*(int *)(*(int *)(*piVar5 + 0x2d4) + iVar4 * 4) + 0x10) <
               *(int *)(*(int *)(*(int *)(*piVar5 + 0x2d4) + iVar3 * 4) + 0x10))))) {
            uVar1 = *(undefined4 *)(*(int *)(*piVar5 + 0x2d4) + iVar4 * 4);
            *(undefined4 *)(*(int *)(*piVar5 + 0x2d4) + iVar4 * 4) =
                 *(undefined4 *)(*(int *)(*piVar5 + 0x2d4) + iVar3 * 4);
            *(undefined4 *)(*(int *)(*piVar5 + 0x2d4) + iVar3 * 4) = uVar1;
          }
          iVar3 = iVar3 + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      iVar4 = iVar4 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  return;
}

