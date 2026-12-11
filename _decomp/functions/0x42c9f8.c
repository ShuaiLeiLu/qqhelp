// rea decompile_all
// name: FUN_0042c9f8
// address: 0x42c9f8
// body: available
// range: 0x42c9f8-0x42cab2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42ca18 (push 0x42cab3 followed by fs-segment stack chaining); handler 0x42cab3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c9f8(int param_1,char *param_2)

{
  undefined1 *puVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  char *local_10;
  char *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_0042cab3;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_8 = 0;
  if (param_2 != (char *)0x0) {
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    local_10 = param_2;
    while (pcVar2 = local_10, *local_10 != '\0') {
      local_c = local_10;
      for (; (*local_10 != '\0' && (1 < (byte)(*local_10 - 0x2dU))); local_10 = local_10 + 1) {
      }
      FUN_004053cc(&local_14,pcVar2,(int)local_10 - (int)pcVar2);
      iVar4 = FUN_004327d0(param_1,local_14);
      if (iVar4 == 0) {
        cVar3 = FUN_0040c954(local_14,s_Owner_0042cacc);
        if (cVar3 != '\0') {
          iVar4 = param_1;
        }
      }
      if (iVar4 == 0) goto LAB_0042ca9d;
      if (*local_10 == '.') {
        local_10 = local_10 + 1;
      }
      if (*local_10 == '-') {
        local_10 = local_10 + 1;
      }
      if (*local_10 == '>') {
        local_10 = local_10 + 1;
      }
      param_1 = iVar4;
    }
    local_8 = param_1;
  }
LAB_0042ca9d:
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0042caba;
  puStack_28 = (undefined1 *)0x42cab2;
  FUN_004052dc(&local_14,uStack_2c,puVar1);
  return;
}

