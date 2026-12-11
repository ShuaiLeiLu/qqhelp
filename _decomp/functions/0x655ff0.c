// rea decompile_all
// name: FUN_00655ff0
// address: 0x655ff0
// body: available
// range: 0x655ff0-0x656164 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00655ff0(int param_1,char param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  char extraout_DL;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar4 = extraout_DL;
  }
  puVar2 = PTR_DAT_007870d0;
  FUN_004322c8(param_1,0);
  uVar3 = FUN_0043de68(PTR_PTR_0043dcf0,1,0);
  *(undefined4 *)(param_1 + 0x30) = uVar3;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xc4) = param_1;
  *(undefined1 **)(iVar1 + 0xc0) = &LAB_006562a4;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xcc) = param_1;
  *(undefined1 **)(iVar1 + 200) = &LAB_00656320;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x114) = param_1;
  *(undefined1 **)(iVar1 + 0x110) = &LAB_0065639c;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x10c) = param_1;
  *(code **)(iVar1 + 0x108) = FUN_00656410;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xd4) = param_1;
  *(code **)(iVar1 + 0xd0) = FUN_00656484;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xf4) = param_1;
  *(undefined1 **)(iVar1 + 0xf0) = &LAB_00656540;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xfc) = param_1;
  *(code **)(iVar1 + 0xf8) = FUN_006565dc;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x104) = param_1;
  *(code **)(iVar1 + 0x100) = FUN_00656650;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xdc) = param_1;
  *(undefined1 **)(iVar1 + 0xd8) = &LAB_006566cc;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x11c) = param_1;
  *(undefined1 **)(iVar1 + 0x118) = &LAB_00656748;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x124) = param_1;
  *(code **)(iVar1 + 0x120) = FUN_006567bc;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x134) = param_1;
  *(undefined1 **)(iVar1 + 0x130) = &LAB_006568ac;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 300) = param_1;
  *(code **)(iVar1 + 0x128) = FUN_00656830;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0x13c) = param_1;
  *(code **)(iVar1 + 0x138) = FUN_0065692c;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xe4) = param_1;
  *(code **)(iVar1 + 0xe0) = FUN_00656a1c;
  iVar1 = *(int *)puVar2;
  *(int *)(iVar1 + 0xec) = param_1;
  *(code **)(iVar1 + 0xe8) = FUN_00656a90;
  if (cVar4 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

