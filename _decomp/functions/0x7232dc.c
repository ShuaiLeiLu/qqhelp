// rea decompile_all
// name: FUN_007232dc
// address: 0x7232dc
// body: available
// range: 0x7232dc-0x72337d inclusive
// range: 0x723388-0x723390 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7232f4 (push 0x72337e followed by fs-segment stack chaining); handler 0x72337e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_007232dc(int param_1)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  puStack_1c = &LAB_0072337e;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (*(char *)(param_1 + 0x621) == '\0') {
    cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_00723398);
    if (cVar1 == '\0') {
      *in_FS_OFFSET = uStack_20;
    }
    else if ((*(char *)(param_1 + 0x140) == '\0') && (*(char *)(param_1 + 0x196) != '\0')) {
      if (*(char *)(param_1 + 0x620) == '\0') {
        FUN_006cee98(PTR_DAT_006cc754);
        if ((float10)*(double *)(param_1 + 0x610) < in_ST0) {
          uStack_8 = 0x1000000;
        }
        *in_FS_OFFSET = uStack_20;
      }
      else {
        *in_FS_OFFSET = uStack_20;
      }
    }
    else {
      *in_FS_OFFSET = uStack_20;
    }
  }
  else {
    *in_FS_OFFSET = uStack_20;
  }
  return uStack_8 >> 0x18;
}

