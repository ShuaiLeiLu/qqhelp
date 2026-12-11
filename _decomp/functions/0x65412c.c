// rea decompile_all
// name: FUN_0065412c
// address: 0x65412c
// body: available
// range: 0x65412c-0x6541f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x654148 (push 0x6541f7 followed by fs-segment stack chaining); handler 0x6541f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065412c(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  local_1c = 0;
  puStack_28 = &LAB_006541f7;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_c = *(undefined4 *)(param_1 + 4);
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (*param_2 != *(int *)(param_1 + 0x10)) {
    cVar2 = FUN_00421e54(param_1 + 0x28);
    if (cVar2 != '\0') {
      FUN_00421e3c(param_1 + 0x28);
    }
    if (*local_8 == 0) {
      FUN_00423834(&local_1c);
      FUN_0041b874(param_1 + 0x28,&local_1c);
      local_c = 0;
      puVar1 = puStack_24;
    }
    else {
      cVar2 = FUN_00421a34(param_1 + 0x38);
      if (cVar2 == '\0') {
        FUN_0041b874(param_1 + 0x28,param_1 + 0x38);
      }
      else {
        FUN_00654058(param_1 + 0x28,*(char *)(*(int *)(param_1 + 0x14) + 0x40) == '\x10');
      }
      cVar2 = FUN_00421e54(param_1 + 0x28);
      if (cVar2 == '\0') {
        local_c = *(undefined4 *)(param_1 + 0x30);
        puVar1 = puStack_24;
      }
      else {
        local_c = FUN_00421e1c(param_1 + 0x28);
        puVar1 = puStack_24;
      }
    }
  }
  puStack_24 = puVar1;
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_006541fe;
  puStack_28 = (undefined1 *)0x6541f6;
  FUN_0041b448(&local_1c,uStack_2c,puVar1);
  return;
}

