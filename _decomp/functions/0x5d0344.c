// rea decompile_all
// name: FUN_005d0344
// address: 0x5d0344
// body: available
// range: 0x5d0344-0x5d04cb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d0370 (push 0x5d04fd followed by fs-segment stack chaining); handler 0x5d04fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d03cf (push 0x5d04cc followed by fs-segment stack chaining); handler 0x5d04cc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005d0344(int *param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined1 *puStack_bc;
  undefined1 *puStack_b8;
  undefined1 *puStack_b4;
  undefined4 uStack_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined4 local_98;
  undefined4 local_94;
  undefined1 local_90 [32];
  code *local_70;
  int local_18 [3];
  char local_9;
  int local_8;
  
  puStack_a8 = (undefined1 *)(local_18 + 5);
  local_98 = 0;
  local_94 = 0;
  puStack_ac = &LAB_005d04fd;
  uStack_b0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b0;
  local_9 = 0;
  puStack_b4 = (undefined1 *)0x5d037e;
  local_8 = param_3;
  FUN_005d02a0(param_1);
  puStack_b4 = (undefined1 *)0x5d0385;
  iVar2 = FUN_00406858(param_2);
  param_1[0xf] = iVar2;
  if (iVar2 != 0) {
    param_1[0x11] = param_2;
  }
  local_18[1] = 2;
  puStack_b4 = (undefined1 *)0x5d03a3;
  local_18[0] = FUN_005cfb1c(*(undefined4 *)(param_1[1] + 4));
  puStack_b4 = (undefined1 *)0x5d03af;
  local_18[2] = FUN_0040c77c(local_18[0]);
  param_1[9] = 0;
  param_1[10] = 1;
  param_1[0xb] = (int)local_18;
  puStack_b8 = &LAB_005d04cc;
  puStack_bc = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_bc;
  uVar3 = 0xffffffff;
  puStack_b4 = (undefined1 *)(local_18 + 5);
  iVar2 = (**(code **)(*param_1 + 0x10))(param_1,param_1 + 0xc,param_1 + 9,0xffffffff,local_18);
  param_1[8] = iVar2;
  if (iVar2 - 0x90313U < 2) {
    FUN_005cf7c0(DAT_00781d9c,local_90);
    if (local_70 == (code *)0x0) {
      FUN_004077e0(PTR_LAB_00787150,&local_94);
      FUN_004124e0(PTR_DAT_005ce9bc,1,local_94);
      FUN_00404c50();
    }
    FUN_005d0304(param_1);
    FUN_005cf7c0(DAT_00781d9c,local_90);
    iVar2 = (*local_70)();
    param_1[8] = iVar2;
    FUN_005cf7e0(*DAT_00781d9c,iVar2,s_CompleteAuthToken_005d0518);
  }
  if (((param_1[8] == 0x90312) || (param_1[8] == 0x90314)) || (local_18[0] != 0)) {
    local_9 = '\x01';
  }
  else {
    local_9 = '\0';
  }
  if (local_9 != '\0') {
    FUN_005999dc(local_18[2],local_18[0],&local_98);
    FUN_00406b9c(local_8,local_98,PTR_DAT_005952f4);
  }
  puVar1 = puStack_bc;
  *in_FS_OFFSET = uVar3;
  puStack_bc = &LAB_005d04d3;
  FUN_00402f10(local_18[2],uVar3,puVar1);
  return;
}

