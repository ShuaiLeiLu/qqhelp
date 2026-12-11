// rea decompile_all
// name: FUN_00654058
// address: 0x654058
// body: available
// range: 0x654058-0x65411f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x654072 (push 0x654120 followed by fs-segment stack chaining); handler 0x654120 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00654058(undefined4 param_1,char param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  uStack_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_2c = &LAB_00654120;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if (param_2 == '\0') {
    cVar2 = FUN_004219a0(param_1);
    uVar3 = extraout_var;
    if (cVar2 == '\0') {
      cVar2 = FUN_00421a34(param_1);
      uVar3 = extraout_var_00;
      if (cVar2 == '\0') {
        FUN_00421d2c(param_1,**(int **)(param_4 + -4) + -1);
        goto LAB_00654102;
      }
    }
    local_20 = 0;
    local_1c = **(int **)(param_4 + -4) + -1;
    FUN_00421c28(&local_20,1,CONCAT22(uVar3,0x11),&local_18);
    FUN_0041b874(param_1,&local_18);
  }
  else {
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    cVar2 = FUN_00421a34(param_1);
    if (cVar2 == '\0') {
      FUN_0041eae4(&local_8,param_1);
    }
    FUN_00405928(&local_8,**(undefined4 **)(param_4 + -4));
    FUN_0041fb9c(param_1,local_8);
  }
LAB_00654102:
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00654127;
  puStack_2c = (undefined1 *)0x654117;
  FUN_0041b448(&local_18,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x65411f;
  FUN_004052dc(&local_8);
  return;
}

