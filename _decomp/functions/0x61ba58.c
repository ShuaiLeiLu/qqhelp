// rea decompile_all
// name: FUN_0061ba58
// address: 0x61ba58
// body: available
// range: 0x61ba58-0x61bac0 inclusive
// range: 0x61bada-0x61bb37 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61ba75 (push 0x61bb38 followed by fs-segment stack chaining); handler 0x61bb38 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61baaa (push 0x61bac1 followed by fs-segment stack chaining); handler 0x61bac1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061ba58(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0061bb38;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = (int *)0x0;
  puStack_28 = (undefined1 *)0x61ba8a;
  cVar2 = FUN_00404544(param_2,PTR_PTR_00434880);
  if (cVar2 == '\0') {
    puStack_28 = (undefined1 *)0x61bae7;
    cVar2 = FUN_00404544(param_2,PTR_PTR_0060e258);
    if (cVar2 == '\0') {
      puStack_28 = (undefined1 *)0x61bafd;
      FUN_004077e0(&PTR_DAT_0060eb60,&local_c);
      puStack_28 = (undefined1 *)0x61bb05;
      FUN_0060edc0(local_c);
    }
    else {
      local_8 = param_2;
    }
  }
  else {
    puStack_28 = (undefined1 *)0x61ba9c;
    local_8 = (int *)FUN_0061554c(PTR_PTR_0060e258,1,param_1);
    puStack_2c = &LAB_0061bac1;
    uStack_30 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_30;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_8 + 8))(local_8,param_2);
    *in_FS_OFFSET = uStack_30;
  }
  puStack_28 = (undefined1 *)0x61bb10;
  FUN_00612f24(param_1[0xb],local_8);
  puStack_28 = (undefined1 *)0x61bb19;
  FUN_0061ba34(param_1);
  puStack_28 = (undefined1 *)0x61bb22;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0061bb3f;
  puStack_20 = (undefined1 *)0x61bb37;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

