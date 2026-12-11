// rea decompile_all
// name: FUN_00654b88
// address: 0x654b88
// body: available
// range: 0x654b88-0x654d21 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x654bb0 (push 0x654d22 followed by fs-segment stack chaining); handler 0x654d22 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00654b88(int param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 *local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 6;
  do {
    local_c = 0;
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_00654d22;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_30 = 0x654bbb;
  local_8 = local_14;
  FUN_004052dc(&local_8);
  if (param_4 != '\0') {
    local_30 = 0x654bcb;
    FUN_0040d0a8(0,&local_c);
    local_30 = 0x654bdb;
    FUN_004055e8(&local_8,local_c,s__cache__00654d3c);
  }
  local_30 = 0x654beb;
  FUN_004055e8(&local_10,local_8,s_TimeSameToPre_00654d4c);
  local_30 = local_10;
  local_34 = 0x654bfe;
  FUN_006548c4(0,s_TimeSameToPre_00654d4c,&local_14);
  local_34 = 0x654c0a;
  uVar2 = FUN_00654dd4(param_1,param_2,local_14);
  *(undefined1 *)(param_1 + 4) = uVar2;
  local_34 = 0x654c1d;
  FUN_004055e8((int)register0x00000010 + -0x18,local_8,s_TimeAutoPlant_00654d64);
  local_38 = 0x654c30;
  local_34 = unaff_EBX;
  FUN_006548c4(0,s_TimeAutoPlant_00654d64,(int)register0x00000010 + -0x1c);
  local_38 = 0x654c3c;
  uVar2 = FUN_00654dd4(param_1,param_2,unaff_ESI);
  *(undefined1 *)(param_1 + 5) = uVar2;
  local_38 = 0x654c4f;
  FUN_004055e8((int)register0x00000010 + -0x20,local_8,s_TimeLandSetCmb_00654d7c);
  local_3c = (undefined1 *)0x654c62;
  local_38 = unaff_EDI;
  FUN_006548c4(0,s_TimeLandSetCmb_00654d7c,&local_24);
  local_3c = (undefined1 *)0x654c6e;
  uVar3 = FUN_00654e74(param_1,param_2,local_24);
  *(undefined4 *)(param_1 + 8) = uVar3;
  local_3c = (undefined1 *)0x654c81;
  FUN_004055e8(&local_28,local_8,s_TimeSeedID_00654d94);
  local_3c = local_28;
  FUN_006548c4(0,s_TimeSeedID_00654d94,&local_2c);
  uVar3 = FUN_00654e74(param_1,param_2,local_2c);
  *(undefined4 *)(param_1 + 0xc) = uVar3;
  FUN_004055e8(&local_30,local_8,s_TimeLandSetCmbTwo_00654da8);
  FUN_006548c4(0,s_TimeLandSetCmbTwo_00654da8,&local_34,local_30);
  uVar3 = FUN_00654e74(param_1,param_2,local_34);
  *(undefined4 *)(param_1 + 0x10) = uVar3;
  FUN_004055e8(&local_38,local_8,s_TimeSeedIDTwo_00654dc4);
  FUN_006548c4(0,s_TimeSeedIDTwo_00654dc4,&local_3c);
  uVar3 = FUN_00654e74(param_1,param_2,local_3c);
  puVar1 = local_3c;
  *(undefined4 *)(param_1 + 0x14) = uVar3;
  *in_FS_OFFSET = local_38;
  local_3c = &LAB_00654d29;
  FUN_00405300(&local_3c,0xe,puVar1);
  return;
}

