// rea decompile_all
// name: FUN_0059045c
// address: 0x59045c
// body: available
// range: 0x59045c-0x5904ea inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059045c(void)

{
  int *piVar1;
  int iVar2;
  int in_stack_00000004;
  
  piVar1 = (int *)(in_stack_00000004 + -4);
  iVar2 = *(int *)(*piVar1 + 0x30) - *(int *)(*piVar1 + 0x2c);
  FUN_00406a34(*piVar1 + 0x1c,PTR_DAT_00586014,1,*(int *)(*piVar1 + 0x2c) + iVar2);
  FUN_00406a34(*piVar1 + 0x20,PTR_DAT_00586038,1,*(int *)(*piVar1 + 0x34) + iVar2 * 3);
  iVar2 = FUN_005915d8(*(int *)(*piVar1 + 0x1c) + *(int *)(*piVar1 + 0x2c),
                       *(int *)(*piVar1 + 0x20) + *(int *)(*piVar1 + 0x34),
                       *(undefined4 *)(*piVar1 + 0x28),*piVar1 + 0x51,iVar2);
  *(int *)(*piVar1 + 0x3c) = iVar2 + *(int *)(*piVar1 + 0x34);
  return;
}

