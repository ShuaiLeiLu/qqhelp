// rea decompile_all
// name: FUN_0059aecc
// address: 0x59aecc
// body: available
// range: 0x59aecc-0x59af94 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59af0c (push 0x59af95 followed by fs-segment stack chaining); handler 0x59af95 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059aecc(int param_1,char param_2,int param_3,int param_4,int param_5,undefined4 param_6)

{
  undefined1 *puVar1;
  int extraout_ECX;
  int iVar2;
  int *in_FS_OFFSET;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 auStack_2c [4];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x59aee4;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
  }
  for (iVar2 = param_4 * 2 + 1; -1 < iVar2; iVar2 = iVar2 + -1) {
    auStack_2c[0] = *(undefined4 *)(param_5 + iVar2 * 4);
  }
  puStack_34 = &LAB_0059af95;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  puStack_30 = (undefined1 *)(auStack_2c + 10);
  FUN_00599008(param_6,auStack_2c,param_4);
  FUN_00405330(param_1 + 0x14,local_8);
  *(int *)(param_1 + 0xc) = param_3;
  if (param_3 == 0) {
    FUN_00594e4c(param_1,0,*(undefined4 *)(param_1 + 0x14));
  }
  else {
    FUN_00411c98(param_3,&local_c);
    FUN_00405330(param_1 + 0x10,local_c);
    FUN_0040565c(&local_10,3);
    FUN_00594e4c(param_1,0,local_10);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = (int)&local_8;
  puStack_34 = &LAB_0059af9c;
  iStack_38 = 0x59af94;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

