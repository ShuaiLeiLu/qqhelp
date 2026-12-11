// rea decompile_all
// name: FUN_006a47ec
// address: 0x6a47ec
// body: available
// range: 0x6a47ec-0x6a48fa inclusive
// range: 0x6a4905-0x6a4920 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a480e (push 0x6a4921 followed by fs-segment stack chaining); handler 0x6a4921 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a481c (push 0x6a48fb followed by fs-segment stack chaining); handler 0x6a48fb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a47ec(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 local_20 [24];
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)0x6a4803;
  FUN_00405e38(local_20,PTR_DAT_00699d84);
  puStack_34 = &LAB_006a4921;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  puStack_40 = &LAB_006a48fb;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = local_20 + 0x1c;
  puStack_30 = local_20 + 0x1c;
  if (-1 < *(int *)(in_stack_00000004 + -4) + -2) {
    local_8 = *(int *)(in_stack_00000004 + -4) + -1;
    iVar2 = 0;
    puStack_3c = local_20 + 0x1c;
    puStack_30 = local_20 + 0x1c;
    do {
      iVar3 = *(int *)(in_stack_00000004 + -4) + -1;
      if (iVar2 <= iVar3) {
        iVar4 = (iVar3 - iVar2) + 1;
        iVar3 = iVar2;
        do {
          if (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x100) + 0xc + iVar2 * 0x18) <
              *(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x100) + 0xc + iVar3 * 0x18)) {
            FUN_0040616c(local_20,*(int *)(*(int *)(in_stack_00000004 + -8) + 0x100) + iVar2 * 0x18,
                         PTR_DAT_00699d84);
            FUN_0040616c(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x100) + iVar2 * 0x18,
                         *(int *)(*(int *)(in_stack_00000004 + -8) + 0x100) + iVar3 * 0x18,
                         PTR_DAT_00699d84);
            FUN_0040616c(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x100) + iVar3 * 0x18,local_20,
                         PTR_DAT_00699d84);
          }
          iVar3 = iVar3 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      iVar2 = iVar2 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_44;
  *in_FS_OFFSET = local_38;
  puStack_30 = &LAB_006a4928;
  puStack_34 = (undefined1 *)0x6a4920;
  FUN_00405f08(local_20,PTR_DAT_00699d84,puVar1);
  return;
}

