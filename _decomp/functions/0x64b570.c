// rea decompile_all
// name: FUN_0064b570
// address: 0x64b570
// body: available
// range: 0x64b570-0x64b604 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64b592 (push 0x64b605 followed by fs-segment stack chaining); handler 0x64b605 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064b570(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_8;
  
  local_8 = 0;
  if (param_2 != '\0') {
    puStack_24 = (undefined1 *)0x64b583;
    param_1 = FUN_00404724();
  }
  puStack_28 = &LAB_0064b605;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004322c8(param_1,0);
  FUN_00647508(PTR_LAB_00786bb8,&local_8);
  FUN_00407344(param_1 + 0x30,local_8,&DAT_0064b628);
  uVar2 = FUN_00429f1c(PTR_PTR_006452a8,1,param_1,PTR_PTR_006450e4);
  *(undefined4 *)(param_1 + 0x4c) = uVar2;
  *(undefined1 *)(param_1 + 0x52) = 1;
  FUN_0064bf88(param_1,1);
  FUN_00405330(param_1 + 0x40,s_CommandText_0064b640);
  puVar1 = puStack_24;
  *(int *)(param_1 + 0x44) = param_1;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0064b60c;
  puStack_28 = (undefined1 *)0x64b604;
  FUN_00407300(&local_8,uStack_2c,puVar1);
  return;
}

