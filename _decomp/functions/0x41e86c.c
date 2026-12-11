// rea decompile_all
// name: FUN_0041e86c
// address: 0x41e86c
// body: available
// range: 0x41e86c-0x41e921 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41e886 (push 0x41e922 followed by fs-segment stack chaining); handler 0x41e922 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041e86c(undefined4 param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_24 = &LAB_0041e922;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  uVar1 = FUN_004059e8(param_2);
  uVar4 = 0;
  uVar3 = 0x400;
  uVar2 = (**(code **)PTR_DAT_00787308)();
  FUN_0041b090(uVar2,CONCAT22(extraout_var_00,0xb),CONCAT22(extraout_var,8),param_1,uVar3,uVar4,
               uVar1);
  if ((char)PTR_LAB_00408cff_1_00776114 != '\0') {
    if ((char)PTR_LAB_00408cff_1_00776114 == '\x01') {
      FUN_00405564(&local_c,*param_2);
      FUN_0040c860(local_c,&local_8);
      FUN_00405b74(param_2,local_8);
    }
    else if ((char)PTR_LAB_00408cff_1_00776114 == '\x02') {
      FUN_00405564(&local_14,*param_2);
      FUN_0040c810(local_14,&local_10);
      FUN_00405b74(param_2,local_10);
    }
    else {
      FUN_0041ac98();
    }
  }
  *in_FS_OFFSET = param_1;
  FUN_00405300(&local_14,4,uVar4,&LAB_0041e929);
  return;
}

