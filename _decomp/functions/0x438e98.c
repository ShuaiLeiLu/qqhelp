// rea decompile_all
// name: FUN_00438e98
// address: 0x438e98
// body: available
// range: 0x438e98-0x438f27 inclusive
// range: 0x438f3f-0x438f44 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x438f00 (push 0x438f28 followed by fs-segment stack chaining); handler 0x438f28 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00438e98(int param_1,int param_2)

{
  int iVar1;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  int *piStack_18;
  undefined4 local_8;
  
  local_8 = (int *)0x0;
  if (param_2 != 0) {
    piStack_18 = (int *)0x438eb3;
    iVar1 = FUN_004042f0(param_2);
    piStack_18 = (int *)0x438eb8;
    local_8 = (int *)(**(code **)(iVar1 + 0x48))(iVar1,1);
    piStack_18 = (int *)0x438ec5;
    (**(code **)(*local_8 + 8))(local_8,param_2);
    local_8[5] = param_1;
    puStack_1c = (undefined1 *)0x438ed7;
    piStack_18 = local_8;
    iVar1 = FUN_004045cc(param_1,CONCAT22(extraout_var,0xfffd));
    piStack_18[4] = iVar1;
    local_8[7] = param_1;
    puStack_1c = (undefined1 *)0x438eef;
    piStack_18 = local_8;
    iVar1 = FUN_004045cc(param_1,0xfffc);
    piStack_18[6] = iVar1;
  }
  puStack_1c = &LAB_00438f28;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  piStack_18 = (int *)((int)register0x00000010 + -4);
  FUN_004043ac(*(undefined4 *)(param_1 + 0xc));
  *(int **)(param_1 + 0xc) = local_8;
  FUN_004045b4(param_1,param_1);
  *in_FS_OFFSET = uStack_20;
  return;
}

