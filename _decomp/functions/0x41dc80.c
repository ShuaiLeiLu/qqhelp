// rea decompile_all
// name: FUN_0041dc80
// address: 0x41dc80
// body: available
// range: 0x41dc80-0x41dd5b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41dc9f (push 0x41dd5c followed by fs-segment stack chaining); handler 0x41dd5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041dc80(undefined2 *param_1)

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
  undefined4 *puVar6;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_10 = 0;
  puStack_30 = &LAB_0041dd5c;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  FUN_0041f204(&local_10,param_1);
  puVar6 = &local_c;
  uVar5 = 0;
  uVar4 = 0x400;
  uVar3 = local_10;
  iVar2 = (**(code **)PTR_DAT_007868e8)();
  if (iVar2 == -0x7ffdfffb) {
    FUN_00405564(&local_20,local_10);
    cVar1 = FUN_00411a28(local_20,&local_c);
    if (cVar1 == '\0') {
      FUN_00405564(&local_24,local_10);
      cVar1 = FUN_0040fa14(local_24,&local_1c);
      if (cVar1 == '\0') {
        FUN_0041b090(0x80020005,CONCAT22(extraout_var_01,*param_1),CONCAT22(extraout_var_00,7));
      }
      else {
        local_c = local_1c;
        local_8 = local_18;
      }
    }
  }
  else if (iVar2 != 0) {
    FUN_0041b090(iVar2,*param_1,CONCAT22(extraout_var,7),uVar3,uVar4,uVar5,puVar6);
  }
  *in_FS_OFFSET = uVar3;
  FUN_00405300(&local_24,2,uVar5,&LAB_0041dd63);
  FUN_004059e8(&local_10);
  return;
}

