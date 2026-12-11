// rea decompile_all
// name: FUN_0064b92c
// address: 0x64b92c
// body: available
// range: 0x64b92c-0x64b9ec inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64b952 (push 0x64ba0a followed by fs-segment stack chaining); handler 0x64ba0a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64b96f (push 0x64b9ed followed by fs-segment stack chaining); handler 0x64b9ed lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064b92c(int *param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *in_FS_OFFSET;
  int iStack_44;
  undefined1 *puStack_40;
  int iStack_3c;
  int iStack_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iStack_30 = (int)register0x00000010 + -4;
  uStack_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  local_1c = 0;
  puStack_34 = &LAB_0064ba0a;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  iStack_3c = 0x64b964;
  local_8 = param_1;
  (**(code **)(*param_1 + 0x3c))(param_1,2,1);
  puStack_40 = &LAB_0064b9ed;
  iStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_44;
  iStack_3c = (int)register0x00000010 + -4;
  (**(code **)(*local_8 + 0x30))(local_8,1);
  FUN_00407300(param_4);
  (**(code **)(*(int *)local_8[0xc] + 0x54))();
  FUN_00407410();
  uVar2 = FUN_00647908((char)local_8[0x12]);
  FUN_0041b448(&local_1c);
  piVar1 = (int *)local_8[0xc];
  (**(code **)(*piVar1 + 0x44))();
  FUN_00407410();
  uVar3 = FUN_0041c184(&local_1c);
  *param_2 = uVar3;
  *in_FS_OFFSET = (int)piVar1;
  (**(code **)(*local_8 + 0x3c))(local_8,2,0,&LAB_0064b9f4,uVar2);
  return;
}

