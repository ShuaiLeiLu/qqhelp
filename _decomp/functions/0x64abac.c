// rea decompile_all
// name: FUN_0064abac
// address: 0x64abac
// body: available
// range: 0x64abac-0x64acdd inclusive
// range: 0x64ace5-0x64ad1d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64abd5 (push 0x64ad1e followed by fs-segment stack chaining); handler 0x64ad1e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64acaf (push 0x64acde followed by fs-segment stack chaining); handler 0x64acde lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064abac(undefined4 param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 local_5c;
  int local_58;
  undefined1 local_54 [16];
  undefined1 local_44 [8];
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 *local_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_24 = local_44 + 0x40;
  iVar4 = 10;
  do {
    local_c = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  puStack_28 = &LAB_0064ad1e;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x64abe2;
  FUN_0064aec4(param_1,0);
  puStack_30 = (undefined1 *)0x0;
  local_34 = (undefined1 *)0x0;
  uStack_38 = 0x64abed;
  FUN_0042bae8(param_2);
  puStack_30 = (undefined1 *)0x64abf3;
  uVar2 = (**(code **)*param_2)();
  if (((local_8._3_1_ == '\x01') || (local_8._3_1_ == '\x10')) || (local_8._3_1_ == '\x17')) {
    puStack_30 = (undefined1 *)0x64ac14;
    FUN_00405928(&local_c,uVar2);
    puStack_30 = (undefined1 *)0x64ac20;
    FUN_0042bcf4(param_2,local_c,uVar2);
    puStack_30 = (undefined1 *)0x64ac2b;
    FUN_0041fb9c(&local_34,local_c);
    puStack_30 = (undefined1 *)0x64ac35;
    FUN_0064b420(param_1,&local_34);
  }
  else {
    if (local_8._3_1_ != '\x18') {
      puStack_30 = local_54;
      local_5c = 0;
      local_58 = uVar2 - 1;
      local_34 = (undefined1 *)0x64ac8e;
      FUN_00421c28(&local_5c,1,CONCAT22(extraout_var,0x11));
      puStack_30 = (undefined1 *)0x64ac99;
      FUN_0041fd64(&local_24,local_54);
      puStack_30 = (undefined1 *)0x64aca1;
      uVar3 = FUN_00421e1c(&local_24);
      local_34 = &LAB_0064acde;
      uStack_38 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_38;
      uStack_3c = 0x64acbe;
      puStack_30 = local_44 + 0x40;
      FUN_0042bcf4(param_2,uVar3,uVar2);
      uStack_3c = 0x64acc8;
      FUN_0064b420(param_1,&local_24);
      puVar1 = puStack_30;
      *in_FS_OFFSET = uStack_38;
      puStack_30 = (undefined1 *)0x64ace5;
      local_34 = (undefined1 *)0x64acdd;
      FUN_00421e3c(&local_24,uStack_38,puVar1);
      return;
    }
    iVar4 = (int)uVar2 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar2 & 1) != 0);
    }
    puStack_30 = (undefined1 *)0x64ac4b;
    FUN_00405dd0(&local_10,iVar4);
    puStack_30 = (undefined1 *)0x64ac57;
    FUN_0042bcf4(param_2,local_10,uVar2);
    puStack_30 = (undefined1 *)0x64ac62;
    FUN_0041fc18(local_44,local_10);
    puStack_30 = (undefined1 *)0x64ac6c;
    FUN_0064b420(param_1,local_44);
  }
  *in_FS_OFFSET = uStack_2c;
  local_24 = &LAB_0064ad25;
  puStack_28 = (undefined1 *)0x64ad05;
  FUN_00405f54(local_54,PTR_DAT_00401160,3);
  puStack_28 = (undefined1 *)0x64ad0d;
  FUN_0041b448(&local_24);
  puStack_28 = (undefined1 *)0x64ad15;
  FUN_004059e8(&local_10);
  puStack_28 = (undefined1 *)0x64ad1d;
  FUN_004052dc(&local_c);
  return;
}

