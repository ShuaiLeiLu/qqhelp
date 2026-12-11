// rea decompile_all
// name: FUN_00729598
// address: 0x729598
// body: available
// range: 0x729598-0x7297a6 inclusive
// range: 0x7297b4-0x7297bc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7295ae (push 0x7297a7 followed by fs-segment stack chaining); handler 0x7297a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00729598(void)

{
  int iVar1;
  int iVar2;
  int extraout_EDX;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 0;
  puStack_20 = &LAB_007297a7;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = 0;
  local_c = 0x7fffffff;
  iVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPToolBox_007297c4);
  if ((extraout_EDX == 0) && (iVar1 == 0)) {
    iVar1 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x10) + 0x330));
    if (-1 < iVar1 + -1) {
      iVar2 = 0;
      do {
        if ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 + iVar2 * 0x34) <
             *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0xc + iVar2 * 0x34) +
             0x1e) &&
           ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 + iVar2 * 0x34) <
             local_c ||
            ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 + iVar2 * 0x34) ==
              local_c &&
             (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0x30 + iVar2 * 0x34)
              < *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0x30 + iVar3 * 0x34
                        ))))))) {
          local_c = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 +
                            iVar2 * 0x34);
          iVar3 = iVar2;
        }
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  else {
    iVar1 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x10) + 0x330));
    if (-1 < iVar1 + -1) {
      iVar2 = 0;
      do {
        if ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 + iVar2 * 0x34) <
             *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0xc + iVar2 * 0x34) +
             0x1e) &&
           ((local_8 < *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 +
                               iVar2 * 0x34) ||
            ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 + iVar2 * 0x34) ==
              local_8 &&
             (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0x30 + iVar3 * 0x34)
              < *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0x30 + iVar2 * 0x34
                        ))))))) {
          local_8 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 +
                            iVar2 * 0x34);
          iVar3 = iVar2;
        }
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  if (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 0xc + iVar3 * 0x34) + 0x1e <=
      *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x330) + 8 + iVar3 * 0x34)) {
    iVar3 = -1;
  }
  *in_FS_OFFSET = uStack_24;
  return iVar3;
}

