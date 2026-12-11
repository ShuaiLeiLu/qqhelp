// rea decompile_all
// name: FUN_0058b03c
// address: 0x58b03c
// body: available
// range: 0x58b03c-0x58b0bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58b053 (push 0x58b0bc followed by fs-segment stack chaining); handler 0x58b0bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058b03c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
                 int param_6,int param_7)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int *in_FS_OFFSET;
  int in_stack_ffffffd8;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int iStack_18;
  undefined4 local_8;
  
  iStack_18 = (int)register0x00000010 + -4;
  local_8 = 0;
  puStack_1c = &LAB_0058b0bc;
  puStack_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_20;
  cVar2 = FUN_0058ac44(param_1);
  if ((cVar2 != '\0') || (param_7 != param_5 || param_6 != param_4)) {
    piVar3 = (int *)FUN_00589434(param_1,param_2);
    FUN_00592ab0(&local_8);
    if (piVar3 == (int *)0x0) {
      FUN_005890f8(param_1,param_2,local_8,param_6,param_7);
      in_stack_ffffffd8 = param_6;
    }
    else {
      (**(code **)(*piVar3 + 0x20))(piVar3,local_8);
      in_stack_ffffffd8 = param_6;
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = in_stack_ffffffd8;
  puStack_20 = &LAB_0058b0c3;
  FUN_004052dc(&local_8,in_stack_ffffffd8,puVar1);
  return;
}

