// rea decompile_all
// name: FUN_0064b0f8
// address: 0x64b0f8
// body: available
// range: 0x64b0f8-0x64b159 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64b10e (push 0x64b15a followed by fs-segment stack chaining); handler 0x64b15a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064b0f8(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *in_FS_OFFSET;
  undefined4 *in_stack_ffffffd8;
  undefined4 uVar3;
  undefined4 in_stack_ffffffe0;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  undefined4 local_8;
  
  iStack_14 = (int)register0x00000010 + -4;
  local_8 = 0;
  puStack_18 = &LAB_0064b15a;
  iStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_1c;
  iVar1 = (int)register0x00000010 + -4;
  if (*(int *)(param_1 + 0xc) == 0) {
    in_stack_ffffffe0 = 1;
    uVar3 = 0;
    in_stack_ffffffd8 = &local_8;
    uVar2 = FUN_0064b240(param_1);
    FUN_0064970c(uVar2,0,0,in_stack_ffffffd8,uVar3);
    FUN_00407318(param_1 + 0xc,local_8);
    iVar1 = iStack_14;
  }
  iStack_14 = iVar1;
  FUN_00407318(param_2,*(undefined4 *)(param_1 + 0xc));
  *in_FS_OFFSET = (int)in_stack_ffffffd8;
  FUN_00407300(&local_8,in_stack_ffffffd8,in_stack_ffffffe0,&LAB_0064b161);
  return;
}

