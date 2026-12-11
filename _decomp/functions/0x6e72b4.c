// rea decompile_all
// name: FUN_006e72b4
// address: 0x6e72b4
// body: available
// range: 0x6e72b4-0x6e7446 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e72db (push 0x6e7447 followed by fs-segment stack chaining); handler 0x6e7447 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e72b4(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined1 *local_48;
  undefined4 local_44;
  undefined *local_40;
  undefined1 *local_3c;
  undefined4 *local_38;
  undefined4 local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 *local_28;
  uint uStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined4 local_18;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 8;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_18 = (undefined1 *)0x6e72d0;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_1c = &LAB_006e7447;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  uStack_24 = (uint)DAT_006e7458;
  local_28 = &local_c;
  local_2c = 0x6e72f7;
  local_18 = (undefined1 *)((int)register0x00000010 + -4);
  uVar2 = FUN_00413aa4(local_8,&DAT_006e7464,0);
  local_2c = CONCAT31((int3)((uint)uVar2 >> 8),DAT_006e7458);
  local_30 = (int)register0x00000010 + -0x14;
  local_34 = 0x6e7310;
  FUN_00413aa4(local_c,s__json_006e7474,0);
  local_34 = 0x6e731b;
  uVar2 = FUN_00405374(&local_c,unaff_EBX);
  local_34 = CONCAT31((int3)((uint)uVar2 >> 8),DAT_006e7458);
  local_38 = &local_18;
  local_3c = (undefined1 *)0x6e7334;
  FUN_00413aa4(local_c,&PTR_LAB_006e7484,0);
  local_3c = (undefined1 *)0x6e733f;
  FUN_00405374(&local_c,local_18);
  local_3c = DAT_0078db9c;
  local_40 = &DAT_006e7490;
  local_44 = local_8;
  local_48 = (undefined1 *)0x6e735a;
  FUN_0040565c(&local_2c,3);
  local_48 = (undefined1 *)0x6e7365;
  FUN_00583fcc(local_2c,&local_28);
  local_48 = (undefined1 *)0x6e7370;
  FUN_00584128(&local_28,&local_10);
  local_48 = (undefined1 *)0x6e7380;
  FUN_004055e8(&local_38,local_c,&DAT_006e74a0);
  local_48 = (undefined1 *)0x6e738b;
  FUN_00405b74(&local_34,local_38);
  local_48 = (undefined1 *)0x6e739b;
  (**(code **)(*DAT_0078da9c + 0x4c))(DAT_0078da9c,local_34,&local_30);
  bVar3 = true;
  local_48 = (undefined1 *)0x6e73a5;
  FUN_00405cb0(local_30);
  if (!bVar3) {
    local_48 = (undefined1 *)0x6e73b7;
    FUN_004055e8(&local_44,local_c,&DAT_006e74a0);
    local_48 = (undefined1 *)0x6e73c2;
    FUN_00405b74(&local_40,local_44);
    local_48 = (undefined1 *)0x6e73d2;
    (**(code **)(*DAT_0078da9c + 0x4c))(DAT_0078da9c,local_40,&local_3c);
    local_48 = local_3c;
    FUN_00405b74(&local_48,local_10);
    puVar1 = local_48;
    local_48 = (undefined1 *)0x6e73ea;
    FUN_00405cb0(puVar1,puVar1);
  }
  puVar1 = local_3c;
  *in_FS_OFFSET = local_44;
  local_3c = &LAB_006e744e;
  local_40 = (undefined *)0x6e7407;
  FUN_004059e8(&local_48,local_44,puVar1);
  local_40 = (undefined *)0x6e740f;
  FUN_004052dc(&local_44);
  local_40 = (undefined *)0x6e741c;
  FUN_00405a00(&local_40,2);
  local_40 = (undefined *)0x6e7424;
  FUN_004052dc(&local_38);
  local_40 = (undefined *)0x6e7431;
  FUN_00405a00(&local_34,2);
  local_40 = (undefined *)0x6e7439;
  FUN_004052dc(&local_2c);
  local_40 = (undefined *)0x6e7446;
  FUN_00405300(&local_18,5);
  return;
}

