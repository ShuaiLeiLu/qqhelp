// rea decompile_all
// name: FUN_0076e2bc
// address: 0x76e2bc
// body: available
// range: 0x76e2bc-0x76e661 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76e2f5 (push 0x76e6b5 followed by fs-segment stack chaining); handler 0x76e6b5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76e303 (push 0x76e673 followed by fs-segment stack chaining); handler 0x76e673 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76e43a (push 0x76e662 followed by fs-segment stack chaining); handler 0x76e662 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076e2bc(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined4 *puStack_90;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  uint local_5c;
  undefined1 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  undefined4 local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  int local_1c;
  undefined1 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_78 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_84 = (undefined1 *)((int)register0x00000010 + -4);
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_28 = 0;
  local_14 = 0;
  puStack_7c = &LAB_0076e6b5;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puStack_88 = &LAB_0076e673;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_90 = &local_14;
  local_24 = *(undefined4 *)(param_2 + 0x16c);
  local_20 = 0;
  local_1c = *(int *)(param_2 + 0x168) * 0x5dc;
  local_18 = 0;
  puStack_94 = (undefined1 *)0x76e33a;
  local_8 = param_1;
  FUN_0040e878(s__d__d_0076e6cc,&local_24,1);
  puStack_90 = (undefined4 *)0x76e34b;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x6f0),local_14);
  puStack_90 = &local_28;
  local_40 = *(undefined4 *)(param_2 + 0x168);
  local_3c = 0;
  local_38 = *(undefined4 *)(param_2 + 0x170);
  local_34 = 0;
  local_30 = *(undefined4 *)(param_2 + 0x174);
  local_2c = 0;
  puStack_94 = (undefined1 *)0x76e388;
  FUN_0040e878(s__d__d__d__0076e6dc,&local_40,2);
  puStack_90 = (undefined4 *)0x76e399;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x6f8),local_28);
  puStack_90 = &local_44;
  local_24 = *(undefined4 *)(param_2 + 0x17c);
  local_20 = 0;
  local_1c = *(undefined4 *)(param_2 + 0x178);
  local_18 = 0;
  puStack_94 = (undefined1 *)0x76e3c9;
  FUN_0040e878(&DAT_0076e6f0,&local_24,1);
  puStack_90 = (undefined4 *)0x76e3da;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x708),local_44);
  puStack_90 = &local_48;
  local_24 = *(undefined4 *)(param_2 + 0x180);
  local_20 = 0;
  local_1c = *(undefined4 *)(param_2 + 0x184);
  local_18 = 0;
  puStack_94 = (undefined1 *)0x76e40a;
  FUN_0040e878(s__d__d_0076e6cc,&local_24,1);
  puStack_90 = (undefined4 *)0x76e41b;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x700),local_48);
  puStack_90 = (undefined4 *)0x76e42f;
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x710) + 0x22c));
  puStack_94 = &LAB_0076e662;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  puStack_90 = (undefined4 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x710) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)(param_2 + 0x164));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_10 = iVar2;
    do {
      local_c = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x710) + 0x22c));
      FUN_00496048(local_c,*(int *)(param_2 + 0x164) + iVar3 * 0x58);
      FUN_0040d0a8(iVar3 + 1,&local_4c);
      FUN_00495f98(local_c,local_4c);
      local_40 = *(undefined4 *)(*(int *)(param_2 + 0x164) + 8 + iVar3 * 0x58);
      local_3c = 0xb;
      local_38 = *(undefined4 *)(*(int *)(param_2 + 0x164) + 4 + iVar3 * 0x58);
      local_34 = 0xb;
      local_30 = *(undefined4 *)(*(int *)(param_2 + 0x164) + 0x34 + iVar3 * 0x58);
      local_2c = 0xb;
      FUN_0040e878(s___s__s__s__0076e708,&local_40,2,&local_50);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_50);
      local_5c = (uint)*(byte *)(*(int *)(param_2 + 0x164) + 1 + iVar3 * 0x58);
      local_58 = 0;
      FUN_0040e878(s__d_100_0076e71c,&local_5c,0,&local_54);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_54);
      local_5c = *(uint *)(*(int *)(param_2 + 0x164) + 0x1c + iVar3 * 0x58);
      local_58 = 0;
      FUN_0040e878(&DAT_0076e72c,&local_5c,0,&local_60);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_60);
      local_5c = *(uint *)(*(int *)(param_2 + 0x164) + 0x18 + iVar3 * 0x58);
      local_58 = 0;
      FUN_0040e878(&DAT_0076e72c,&local_5c,0,&local_64);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_64);
      local_40 = *(undefined4 *)(*(int *)(param_2 + 0x164) + 0x24 + iVar3 * 0x58);
      local_3c = 0;
      local_38 = *(undefined4 *)(*(int *)(param_2 + 0x164) + 0x28 + iVar3 * 0x58);
      local_34 = 0;
      local_30 = *(undefined4 *)(*(int *)(param_2 + 0x164) + 0x20 + iVar3 * 0x58);
      local_2c = 0;
      FUN_0040e878(&LAB_0076e738,&local_40,2,&local_68);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_68);
      (**(code **)(**(int **)(local_c + 8) + 0x38))
                (*(int **)(local_c + 8),
                 *(undefined4 *)(*(int *)(param_2 + 0x164) + 0x4c + iVar3 * 0x58));
      iVar3 = iVar3 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x710),0);
  puVar1 = puStack_90;
  *in_FS_OFFSET = uStack_98;
  puStack_90 = (undefined4 *)&LAB_0076e669;
  puStack_94 = (undefined1 *)0x76e661;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x710) + 0x22c),uStack_98,puVar1);
  return;
}

