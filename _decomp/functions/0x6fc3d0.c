// rea decompile_all
// name: FUN_006fc3d0
// address: 0x6fc3d0
// body: available
// range: 0x6fc3d0-0x6fc4b7 inclusive
// range: 0x6fc4c2-0x6fc4c8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc3e4 (push 0x6fc4b8 followed by fs-segment stack chaining); handler 0x6fc4b8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fc3d0(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  undefined1 local_10 [12];
  
  puStack_24 = local_10 + 0xc;
  puStack_28 = &LAB_006fc4b8;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x13c));
  if (-1 < iVar5 + -2) {
    local_14 = iVar5 + -1;
    iVar7 = 0;
    do {
      if (iVar7 <= iVar5 + -1) {
        iVar8 = ((iVar5 + -1) - iVar7) + 1;
        iVar6 = iVar7;
        do {
          if (*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x13c) + iVar7 * 8) +
                      0x14) <
              *(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x13c) + iVar6 * 8) +
                      0x14)) {
            iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x13c);
            uVar2 = *(undefined4 *)(iVar1 + iVar7 * 8);
            uVar3 = *(undefined4 *)(iVar1 + 4 + iVar7 * 8);
            iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x13c);
            iVar4 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x13c);
            *(undefined4 *)(iVar1 + iVar7 * 8) = *(undefined4 *)(iVar4 + iVar6 * 8);
            *(undefined4 *)(iVar1 + 4 + iVar7 * 8) = *(undefined4 *)(iVar4 + 4 + iVar6 * 8);
            iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x13c);
            *(undefined4 *)(iVar1 + iVar6 * 8) = uVar2;
            *(undefined4 *)(iVar1 + 4 + iVar6 * 8) = uVar3;
          }
          iVar6 = iVar6 + 1;
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
      }
      iVar7 = iVar7 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  return;
}

