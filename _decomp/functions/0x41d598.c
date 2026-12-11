// rea decompile_all
// name: FUN_0041d598
// address: 0x41d598
// body: available
// range: 0x41d598-0x41d64c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41d5b4 (push 0x41d64d followed by fs-segment stack chaining); handler 0x41d64d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041d598(undefined2 *param_1)

{
  char cVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined8 *puVar6;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_20;
  float10 local_1c;
  undefined4 local_10;
  undefined8 local_c;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_10 = 0;
  puStack_2c = &LAB_0041d64d;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_0041f204(&local_10,param_1);
  puVar6 = &local_c;
  uVar5 = 0;
  uVar4 = 0x400;
  uVar3 = local_10;
  iVar2 = (**(code **)PTR_DAT_00786f5c)();
  if (iVar2 == -0x7ffdfffb) {
    FUN_00405564(&local_20,local_10);
    cVar1 = FUN_0040f9f8(local_20,&local_1c);
    if (cVar1 == '\0') {
      FUN_0041b090(0x80020005,CONCAT22(extraout_var_01,*param_1),CONCAT22(extraout_var_00,5),uVar3,
                   uVar4,uVar5,puVar6);
    }
    else {
      local_c = (double)local_1c;
    }
  }
  else if (iVar2 != 0) {
    FUN_0041b090(iVar2,*param_1,CONCAT22(extraout_var,5),uVar3,uVar4,uVar5,puVar6);
  }
  *in_FS_OFFSET = uVar3;
  FUN_004052dc(&local_20,uVar3,uVar5,&LAB_0041d654);
  FUN_004059e8(&local_10);
  return;
}

