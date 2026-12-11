// rea decompile_all
// name: FUN_0076fa98
// address: 0x76fa98
// body: available
// range: 0x76fa98-0x76fe2f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76fabe (push 0x7700af followed by fs-segment stack chaining); handler 0x7700af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76facc (push 0x770053 followed by fs-segment stack chaining); handler 0x770053 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76fbe9 (push 0x76fe30 followed by fs-segment stack chaining); handler 0x76fe30 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076fa98(int param_1,int param_2)

{
  int iVar1;
  undefined4 **ppuVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  int unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 auStack_100 [104];
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined1 local_88;
  undefined4 local_84;
  undefined1 local_80;
  undefined1 local_78;
  undefined4 local_74;
  undefined1 local_70;
  undefined4 local_6c;
  undefined1 local_68;
  undefined4 local_64;
  undefined1 local_60;
  undefined4 local_5c;
  undefined1 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  int local_48;
  uint local_44;
  undefined4 *local_40;
  int local_3c;
  undefined1 *local_38;
  undefined4 **local_34;
  int local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  local_1c = (undefined4 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 0x17;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_007700af;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = &LAB_00770053;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_34 = (undefined4 **)0x76fae0;
  FUN_0040d0a8(*(undefined4 *)(param_2 + 0x2a4),&local_24);
  local_34 = (undefined4 **)0x76faf1;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x780),local_24);
  local_34 = (undefined4 **)auStack_100;
  local_30 = *(int *)(param_2 + 0x2b8);
  local_2c = (undefined1 *)((uint)local_2c & 0xffffff00);
  local_38 = (undefined1 *)0x76fb27;
  FUN_0040e878(s__d__d_007700c8,&local_38,1);
  local_34 = (undefined4 **)0x76fb38;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x770),local_28);
  local_34 = (undefined4 **)0x76fb49;
  FUN_0040d0a8(*(undefined4 *)(param_2 + 700),&local_3c);
  local_34 = (undefined4 **)0x76fb5a;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x788),local_3c);
  if (*(int *)(param_2 + 0x2c4) < 2) {
    local_34 = (undefined4 **)0x76fba8;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x778),&DAT_007700e8);
  }
  else {
    local_34 = &local_40;
    local_44 = local_44 & 0xffffff00;
    local_38 = (undefined1 *)0x76fb82;
    local_48 = *(int *)(param_2 + 0x2c4);
    FUN_0040e878(&DAT_007700d8,&local_48,0);
    local_34 = (undefined4 **)0x76fb93;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x778),local_40);
  }
  local_34 = (undefined4 **)0x76fbb9;
  FUN_0040d0a8(*(undefined4 *)(param_2 + 0x2a0),&local_4c);
  local_34 = (undefined4 **)0x76fbca;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x790),local_4c);
  local_34 = (undefined4 **)0x76fbde;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x7a4) + 0x22c));
  local_38 = &LAB_0076fe30;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_3c;
  local_40 = (undefined4 *)0x76fbfd;
  local_34 = (undefined4 **)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(param_1 + 0x7a4) + 0xd8))();
  local_40 = (undefined4 *)0x76fc0b;
  puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_2 + 0x2ac));
  if (-1 < (int)(puVar3 + -1)) {
    iVar5 = 0;
    local_20 = puVar3;
    do {
      local_40 = (undefined4 *)0x76fc2e;
      iVar4 = FUN_004964f8(*(undefined4 *)(*(int *)(param_1 + 0x7a4) + 0x22c));
      local_40 = (undefined4 *)0x76fc4c;
      FUN_00496048(iVar4,*(int *)(param_2 + 0x2ac) + iVar5 * 0x38);
      local_40 = (undefined4 *)0x76fc57;
      FUN_0040d0a8(iVar5 + 1,&local_50);
      local_40 = (undefined4 *)0x76fc62;
      FUN_00495f98(iVar4,local_50);
      local_1c = (undefined4 *)(*(int *)(param_2 + 0x2ac) + iVar5 * 0x38);
      if ((int)local_1c[4] < 1) {
        local_40 = (undefined4 *)0x76fc9f;
        FUN_004052dc((int)register0x00000010 + -0x18);
      }
      else {
        local_40 = (undefined4 *)0x76fc85;
        FUN_0040d0a8(local_1c[4],&local_54);
        local_40 = (undefined4 *)0x76fc95;
        FUN_004055e8((int)register0x00000010 + -0x18,&DAT_007700f4,local_54);
      }
      local_40 = (undefined4 *)((int)register0x00000010 + -0x14);
      local_8c = local_1c[2];
      local_88 = 0;
      local_84 = local_1c[3];
      local_80 = 0;
      local_78 = 0xb;
      local_74 = local_1c[6];
      local_70 = 0;
      local_6c = local_1c[0xb];
      local_68 = 0;
      local_64 = local_1c[7];
      local_60 = 0;
      local_5c = local_1c[0xc];
      local_58 = 0;
      local_44 = 0x76fd10;
      FUN_0040e878(&DAT_00770100,&local_8c,6);
      iVar1 = *(int *)(*(int *)(param_2 + 0x2ac) + 0x28 + iVar5 * 0x38);
      if (iVar1 == 0) {
        local_40 = &local_90;
        local_44 = 0x76fd4c;
        local_48 = unaff_ESI;
        FUN_0040e878(&DAT_0077012c,&local_48,0);
        local_40 = (undefined4 *)0x76fd5d;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_90);
      }
      else if (iVar1 == 1) {
        local_40 = &local_94;
        local_38 = (undefined1 *)*local_1c;
        local_34 = (undefined4 **)((uint)local_34._1_3_ << 8);
        local_2c = (undefined1 *)CONCAT31(local_2c._1_3_,0xb);
        local_44 = 0x76fd90;
        local_30 = unaff_ESI;
        FUN_0040e878(&DAT_00770140,&local_38,1);
        local_40 = (undefined4 *)0x76fda1;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_94);
      }
      else if (iVar1 == 2) {
        local_40 = &local_98;
        local_38 = (undefined1 *)*local_1c;
        local_34 = (undefined4 **)((uint)local_34._1_3_ << 8);
        local_2c = (undefined1 *)CONCAT31(local_2c._1_3_,0xb);
        local_44 = 0x76fdd1;
        local_30 = unaff_ESI;
        FUN_0040e878(&DAT_00770158,&local_38,1);
        local_40 = (undefined4 *)0x76fde2;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_98);
      }
      local_40 = (undefined4 *)0x76fdef;
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),0);
      iVar5 = iVar5 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != (undefined1 *)0x0);
  }
  local_40 = (undefined4 *)0x76fe0e;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x7a4),1);
  ppuVar2 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = (undefined4 **)&DAT_0076fe37;
  local_38 = (undefined1 *)0x76fe2f;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x7a4) + 0x22c),local_3c,ppuVar2);
  return;
}

