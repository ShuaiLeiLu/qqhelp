// rea decompile_all
// name: FUN_005924a4
// address: 0x5924a4
// body: available
// range: 0x5924a4-0x5926ee inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5924d8 (push 0x5926ef followed by fs-segment stack chaining); handler 0x5926ef lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005924a4(char param_1,char param_2,int param_3,undefined4 param_4,char param_5,
                 undefined4 param_6,undefined4 param_7)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 local_54;
  undefined4 local_50;
  uint local_4c;
  undefined1 local_48;
  undefined4 local_44;
  undefined *local_40;
  undefined1 local_3c;
  uint local_38;
  undefined1 local_34;
  uint local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  ushort local_14;
  ushort local_12;
  ushort local_10;
  ushort local_e;
  ushort local_c;
  ushort local_a;
  ushort local_8;
  char local_5;
  
  puStack_60 = (undefined1 *)((int)register0x00000010 + -4);
  local_54 = 0;
  local_50 = 0;
  local_44 = 0;
  local_28 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_64 = &LAB_005926ef;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  local_5 = param_1;
  FUN_004052dc(&local_18);
  FUN_004052dc(&local_1c);
  if (local_5 != '\0') {
    FUN_0040ff18(&local_8,&local_a,&local_c,param_6,param_7);
    local_40 = (undefined *)(uint)local_8;
    local_3c = 0;
    local_38 = (uint)local_a;
    local_34 = 0;
    local_30 = (uint)local_c;
    local_2c = 0;
    FUN_0040e878(s___4d___2d___2d_00592708,&local_40,2,&local_28);
    FUN_00405374(&local_18,local_28);
    if (param_2 != '\0') {
      FUN_004055a4(&local_18,&DAT_00592720);
    }
  }
  if (param_2 != '\0') {
    FUN_0040fc30(&local_e,&local_10,&local_12,&local_14,param_6,param_7);
    if (param_3 < 1) {
      FUN_004052dc(&local_20);
    }
    else {
      local_4c = (uint)local_14;
      local_48 = 0;
      FUN_0040e878(&DAT_0059272c,&local_4c,0,&local_44);
      FUN_00405374(&local_20,local_44);
      if (param_3 < 3) {
        FUN_004057fc(local_20,1,param_3,&local_20);
      }
      FUN_004055e8(&local_20,&DAT_0059273c,local_20);
    }
    if (param_5 == '\0') {
      FUN_00405374(&local_24,&DAT_0059275c);
    }
    else {
      uVar2 = FUN_00592450();
      local_40 = (&PTR_DAT_0077f3f0)[0 < (int)uVar2];
      local_3c = 0xb;
      iVar3 = (uVar2 ^ (int)uVar2 >> 0x1f) - ((int)uVar2 >> 0x1f);
      local_38 = iVar3 / 0x3c;
      local_34 = 0;
      local_30 = iVar3 % 0x3c;
      local_2c = 0;
      FUN_0040e878(s__s__2d___2d_00592748,&local_40,2,&local_50);
      FUN_00405374(&local_24,local_50);
    }
    local_40 = (undefined *)(uint)local_e;
    local_3c = 0;
    local_38 = (uint)local_10;
    local_34 = 0;
    local_30 = (uint)local_12;
    local_2c = 0;
    FUN_0040e878(s___2d___2d___2d_00592768,&local_40,2,&local_54);
    FUN_0040565c(&local_1c,3);
  }
  FUN_004055e8(param_4,local_18,local_1c);
  puVar1 = puStack_60;
  *in_FS_OFFSET = uStack_68;
  puStack_60 = &LAB_005926f6;
  puStack_64 = (undefined1 *)0x5926d1;
  FUN_00405300(&local_54,2,puVar1);
  puStack_64 = (undefined1 *)0x5926d9;
  FUN_004052dc(&local_44);
  puStack_64 = (undefined1 *)0x5926e1;
  FUN_004052dc(&local_28);
  puStack_64 = (undefined1 *)0x5926ee;
  FUN_00405300(&local_24,4);
  return;
}

