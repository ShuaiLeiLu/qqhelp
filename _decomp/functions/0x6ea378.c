// rea decompile_all
// name: FUN_006ea378
// address: 0x6ea378
// body: available
// range: 0x6ea378-0x6ea48a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea3c7 (push 0x6ea48b followed by fs-segment stack chaining); handler 0x6ea48b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ea378(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  short local_1a;
  int *local_18;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x6ea38c;
  local_c = FUN_0042c48c(PTR_PTR_00426ab0,1,param_2);
  puStack_20 = (undefined1 *)0x6ea39b;
  local_10 = (int *)FUN_0061aa00(PTR_PTR_0060e9fc,1);
  puStack_20 = (undefined1 *)0x6ea3aa;
  local_14 = (int *)FUN_005ee180(PTR_PTR_005edecc,1);
  puStack_20 = (undefined1 *)0x6ea3b9;
  local_18 = (int *)FUN_0060c140(PTR_LAB_00607ad4,1);
  puStack_24 = &LAB_006ea48b;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042bae8(local_c);
  FUN_0042bcf4(local_c,&local_1a,2);
  FUN_0042bae8(local_c);
  local_8 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  if (local_1a == 0x4947) {
    (**(code **)(*local_10 + 0x54))(local_10,local_c);
    (**(code **)(*local_8 + 8))(local_8,local_10);
  }
  else if (local_1a == 0x5089) {
    (**(code **)(*local_18 + 0x54))(local_18,local_c);
    (**(code **)(*local_8 + 8))(local_8,local_18);
  }
  else if (local_1a == -0x2701) {
    (**(code **)(*local_14 + 0x54))(local_14,local_c);
    (**(code **)(*local_8 + 8))(local_8,local_14);
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_006ea492;
  puStack_24 = (undefined1 *)0x6ea472;
  FUN_004043ac(local_18,uStack_28,puVar1);
  puStack_24 = (undefined1 *)0x6ea47a;
  FUN_004043ac(local_14);
  puStack_24 = (undefined1 *)0x6ea482;
  FUN_004043ac(local_10);
  puStack_24 = (undefined1 *)0x6ea48a;
  FUN_004043ac(local_c);
  return;
}

