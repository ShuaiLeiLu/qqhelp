// rea decompile_all
// name: FUN_00697efc
// address: 0x697efc
// body: available
// range: 0x697efc-0x697ffc inclusive
// range: 0x698007-0x69803d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x697f24 (push 0x69803e followed by fs-segment stack chaining); handler 0x69803e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x697f93 (push 0x697ffd followed by fs-segment stack chaining); handler 0x697ffd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00697efc(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_c8;
  undefined1 *puStack_c4;
  undefined1 *puStack_c0;
  undefined4 local_bc;
  undefined1 *puStack_b8;
  undefined1 *puStack_b4;
  undefined1 local_a4 [144];
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_b4 = (undefined1 *)0x697f19;
  FUN_00405e38(local_a4,PTR_DAT_00697a1c);
  puStack_b8 = &LAB_0069803e;
  local_bc = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_bc;
  puStack_b4 = local_a4 + 0xa0;
  if (-1 < *(int *)(in_stack_00000004 + -0x14) + -2) {
    local_10 = *(int *)(in_stack_00000004 + -0x14) + -1;
    local_8 = 0;
    puStack_b4 = local_a4 + 0xa0;
    do {
      iVar3 = *(int *)(in_stack_00000004 + -0x14) + -1;
      if (local_8 <= iVar3) {
        local_14 = (iVar3 - local_8) + 1;
        local_c = local_8;
        do {
          iVar2 = local_8;
          iVar3 = local_c;
          if (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + 0x10 + local_8 * 0x90) <
              *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + 0x10 + local_c * 0x90)) {
            puStack_c4 = &LAB_00697ffd;
            uStack_c8 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_c8;
            puStack_c0 = local_a4 + 0xa0;
            FUN_0040616c(local_a4,*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + local_8 * 0x90
                         ,PTR_DAT_00697a1c);
            FUN_0040616c(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + iVar2 * 0x90,
                         *(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + iVar3 * 0x90,
                         PTR_DAT_00697a1c);
            FUN_0040616c(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + iVar3 * 0x90,local_a4,
                         PTR_DAT_00697a1c);
            *in_FS_OFFSET = uStack_c8;
          }
          local_c = local_c + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      local_8 = local_8 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_b4;
  *in_FS_OFFSET = local_bc;
  puStack_b4 = &LAB_00698045;
  puStack_b8 = (undefined1 *)0x69803d;
  FUN_00405f08(local_a4,PTR_DAT_00697a1c,puVar1);
  return;
}

