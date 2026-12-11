// rea decompile_all
// name: FUN_006fc4cc
// address: 0x6fc4cc
// body: available
// range: 0x6fc4cc-0x6fc5db inclusive
// range: 0x6fc5e6-0x6fc5ec inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc4e0 (push 0x6fc5dc followed by fs-segment stack chaining); handler 0x6fc5dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fc4cc(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_28 = local_8 + 4;
  puStack_2c = &LAB_006fc5dc;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  iVar7 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x640));
  if (-1 < iVar7 + -2) {
    local_c = iVar7 + -1;
    iVar9 = 0;
    do {
      if (iVar9 <= iVar7 + -1) {
        iVar10 = ((iVar7 + -1) - iVar9) + 1;
        iVar8 = iVar9;
        do {
          if (*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x640) + iVar9 * 0xc) +
                      8) <
              *(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x640) + iVar8 * 0xc) +
                      8)) {
            iVar3 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x640);
            uVar4 = *(undefined4 *)(iVar3 + iVar9 * 0xc);
            uVar5 = *(undefined4 *)(iVar3 + 4 + iVar9 * 0xc);
            uVar6 = *(undefined4 *)(iVar3 + 8 + iVar9 * 0xc);
            puVar1 = (undefined4 *)
                     (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x640) + iVar9 * 0xc);
            puVar2 = (undefined4 *)
                     (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x640) + iVar8 * 0xc);
            *puVar1 = *puVar2;
            puVar1[1] = puVar2[1];
            puVar1[2] = puVar2[2];
            iVar3 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x640);
            *(undefined4 *)(iVar3 + iVar8 * 0xc) = uVar4;
            *(undefined4 *)(iVar3 + 4 + iVar8 * 0xc) = uVar5;
            *(undefined4 *)(iVar3 + 8 + iVar8 * 0xc) = uVar6;
          }
          iVar8 = iVar8 + 1;
          iVar10 = iVar10 + -1;
        } while (iVar10 != 0);
      }
      iVar9 = iVar9 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  *in_FS_OFFSET = uStack_30;
  return;
}

