// rea decompile_all
// name: FUN_0041d08c
// address: 0x41d08c
// body: available
// range: 0x41d08c-0x41d142 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41d0a8 (push 0x41d143 followed by fs-segment stack chaining); handler 0x41d143 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041d08c(undefined2 *param_1)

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
  short *psVar6;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_14;
  short local_e;
  undefined4 local_c;
  char local_5;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_c = 0;
  puStack_20 = &LAB_0041d143;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_0041f204(&local_c,param_1);
  psVar6 = &local_e;
  uVar5 = 0;
  uVar4 = 0x400;
  uVar3 = local_c;
  iVar2 = (**(code **)PTR_DAT_00786e14)();
  if (iVar2 == -0x7ffdfffb) {
    FUN_00405564(&local_14,local_c);
    cVar1 = FUN_0040d440(local_14,&local_5);
    if (cVar1 == '\0') {
      FUN_0041b090(0x80020005,CONCAT22(extraout_var_01,*param_1),CONCAT22(extraout_var_00,0xb),uVar3
                   ,uVar4,uVar5,psVar6);
    }
  }
  else if (iVar2 == 0) {
    local_5 = '\x01' - (local_e == 0);
  }
  else {
    FUN_0041b090(iVar2,*param_1,CONCAT22(extraout_var,0xb),uVar3,uVar4,uVar5,psVar6);
  }
  *in_FS_OFFSET = uVar3;
  FUN_004052dc(&local_14,uVar3,uVar5,&LAB_0041d14a);
  FUN_004059e8(&local_c);
  return;
}

