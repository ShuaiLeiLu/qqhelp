// rea decompile_all
// name: FUN_006fe88c
// address: 0x6fe88c
// body: available
// range: 0x6fe88c-0x6fe960 inclusive
// range: 0x6fe96b-0x6fe974 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe8ab (push 0x6fe961 followed by fs-segment stack chaining); handler 0x6fe961 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_006fe88c(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  char local_9;
  undefined1 local_8 [4];
  
  puStack_1c = local_8 + 4;
  local_9 = '\0';
  puStack_20 = &LAB_006fe961;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (param_2 == 0) {
    *in_FS_OFFSET = uStack_24;
  }
  else {
    iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x13c));
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      do {
        if ((param_2 == **(int **)(*(int *)(param_1 + 0x13c) + iVar3 * 8)) &&
           (0 < *(int *)(*(int *)(param_1 + 0x13c) + 4 + iVar3 * 8))) {
          local_9 = '\x01';
          cVar1 = FUN_0074179c(param_1,param_2);
          if (cVar1 != '\0') {
            *(undefined1 *)(param_1 + 0x24c) = 0;
          }
          break;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    if (local_9 == '\0') {
      cVar1 = FUN_0074179c(param_1,param_2);
      if (cVar1 != '\0') {
        *(undefined1 *)(param_1 + 0x24c) = 1;
      }
    }
    if ((local_9 != '\0') && (param_2 != param_3)) {
      cVar1 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,param_2);
      if (cVar1 != '\0') {
        cVar1 = FUN_006c2b2c(*(undefined4 *)PTR_DAT_00787630,param_2);
        if (cVar1 == '\0') {
          local_9 = '\0';
        }
      }
    }
    *in_FS_OFFSET = uStack_24;
  }
  return local_9;
}

