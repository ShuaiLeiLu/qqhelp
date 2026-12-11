// rea decompile_all
// name: FUN_0072e234
// address: 0x72e234
// body: available
// range: 0x72e234-0x72e30f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0072e234(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int in_stack_00000004;
  int local_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  local_c = 0;
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x330));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      cVar1 = FUN_007356c8(*(undefined4 *)(in_stack_00000004 + -4),
                           *(undefined4 *)
                            (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x330) + 4 + iVar3 * 0x34))
      ;
      if (cVar1 == '\0') {
        cVar1 = FUN_0072e1f0(*(undefined4 *)
                              (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x330) + 4 + iVar3 * 0x34
                              ));
        if ((cVar1 == '\0') &&
           (local_c < *(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x330) + 0x20 +
                              iVar3 * 0x34))) {
          local_8 = *(undefined4 *)
                     (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x330) + 4 + iVar3 * 0x34);
          FUN_00405374(in_stack_00000004 + -8,
                       *(undefined4 *)
                        (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x330) + 0x10 + iVar3 * 0x34),
                       in_stack_00000004);
          local_c = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x330) + 0x20 +
                            iVar3 * 0x34);
        }
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return local_8;
}

