// rea decompile_all
// name: FUN_004c2530
// address: 0x4c2530
// body: available
// range: 0x4c2530-0x4c2a24 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c2530(int param_1,int *param_2,int param_3,int *param_4,undefined4 param_5,int param_6)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 local_84 [4];
  int local_80;
  int local_7c;
  undefined4 local_60 [2];
  int local_58;
  int local_54;
  char local_30;
  undefined1 local_2f;
  tagRECT local_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_28.left = *param_2;
  local_28.top = param_2[1];
  local_28.right = param_2[2];
  local_28.bottom = param_2[3];
  local_8 = param_1;
  local_c = FUN_0056c41c(param_6,param_5,0);
  local_30 = '\0';
  iVar1 = *(int *)(param_6 + 0x44);
  if ((iVar1 != 0) && (*(int *)(iVar1 + 0x30) != 0)) {
    local_2f = 0;
    FUN_0050c97c(local_60,*(undefined4 *)(iVar1 + 0x30),0);
  }
  if (*(int *)(param_6 + 0x30) < 0) {
    if (param_3 != 0) {
      FUN_005108f8(local_8,&local_28,param_3,local_c,param_3,param_3,param_3);
      InflateRect(&local_28,param_3,param_3);
    }
  }
  else {
    iVar1 = FUN_0056d940(param_6);
    uVar2 = FUN_0043da8c(param_5,*(int *)(*(int *)(iVar1 + 0x7894) + 8 +
                                         *(int *)(param_6 + 0x34) * 300) + -1);
    FUN_0056cbe8(param_6);
    iVar3 = FUN_0056d940(param_6);
    if (*(short *)(*(int *)(iVar3 + 0x788c) + 0x1e + *(int *)(param_6 + 0x30) * 0x38) == 1) {
      if (local_30 == '\x02') {
        iVar3 = FUN_0056d940(param_6);
        iVar3 = (int)*(short *)(*(int *)(iVar3 + 0x788c) + 0x2c + *(int *)(param_6 + 0x30) * 0x38);
        iVar4 = FUN_0056d940(param_6);
        local_10 = FUN_0043db50((int)*(short *)(*(int *)(iVar4 + 0x788c) + 0x32 +
                                               *(int *)(param_6 + 0x30) * 0x38),iVar3);
        iVar3 = FUN_0056d940(param_6);
        local_10 = FUN_0043db50(local_10,(int)*(short *)(*(int *)(iVar3 + 0x788c) + 0x2e +
                                                        *(int *)(param_6 + 0x30) * 0x38));
        iVar3 = FUN_0056d940(param_6);
        local_10 = FUN_0043db50(local_10,(int)*(short *)(*(int *)(iVar3 + 0x788c) + 0x30 +
                                                        *(int *)(param_6 + 0x30) * 0x38));
        uVar5 = FUN_0055aa54(&local_28,0);
        uVar6 = FUN_0055aa68(&local_28,0);
        FUN_0043b8dc(local_60[0]);
        uVar7 = FUN_00436ed0();
        iVar3 = *(int *)(*(int *)(param_6 + 0x44) + 0x40) + local_58 + local_28.left;
        iVar4 = *(int *)(*(int *)(param_6 + 0x44) + 0x44) + local_54 + local_28.top;
        uVar9 = local_10;
        FUN_0043b8dc(*(undefined4 *)(param_6 + 0x4c));
        uVar8 = FUN_00436ed0();
        FUN_00510a34(uVar8,local_28.left,local_28.top,uVar9,iVar4,iVar3,uVar7,uVar6,uVar5);
      }
      else {
        FUN_0043b8dc(*(undefined4 *)(param_6 + 0x4c),*(int *)(iVar1 + 0x788c),
                     *(int *)(param_6 + 0x30),local_c,
                     (int)*(short *)(*(int *)(iVar1 + 0x788c) + 0x32 +
                                    *(int *)(param_6 + 0x30) * 0x38),
                     (int)*(short *)(*(int *)(iVar1 + 0x788c) + 0x30 +
                                    *(int *)(param_6 + 0x30) * 0x38),
                     (int)*(short *)(*(int *)(iVar1 + 0x788c) + 0x2e +
                                    *(int *)(param_6 + 0x30) * 0x38));
        uVar9 = FUN_00436ed0();
        FUN_005108f8(uVar9,&local_28,
                     (int)*(short *)(*(int *)(iVar1 + 0x788c) + 0x2c +
                                    *(int *)(param_6 + 0x30) * 0x38));
      }
    }
    FUN_0050c930(local_60,local_84);
    iVar3 = *(int *)(param_6 + 0x44);
    if (iVar3 != 0) {
      local_80 = local_80 + *(int *)(iVar3 + 0x40);
      local_7c = local_7c + *(int *)(iVar3 + 0x44);
    }
    iVar3 = FUN_0056d940(param_6);
    FUN_00523da0(*(undefined4 *)(param_6 + 0x4c),&local_28,local_84,1,uVar2,
                 *(int *)(iVar3 + 0x788c) + *(int *)(param_6 + 0x30) * 0x38);
    iVar3 = *(int *)(param_6 + 0x44);
    if (iVar3 != 0) {
      local_80 = local_80 - *(int *)(iVar3 + 0x40);
      local_7c = local_7c - *(int *)(iVar3 + 0x44);
    }
    FUN_0042742c(*(short *)(*(int *)(iVar1 + 0x788c) + 0x2c + *(int *)(param_6 + 0x30) * 0x38) +
                 local_28.left,
                 *(short *)(*(int *)(iVar1 + 0x788c) + 0x2e + *(int *)(param_6 + 0x30) * 0x38) +
                 local_28.top,
                 local_28.right -
                 *(short *)(*(int *)(iVar1 + 0x788c) + 0x30 + *(int *)(param_6 + 0x30) * 0x38),
                 param_4,local_28.bottom -
                         *(short *)(*(int *)(iVar1 + 0x788c) + 0x32 +
                                   *(int *)(param_6 + 0x30) * 0x38));
    if (param_3 != 0) {
      iVar3 = FUN_0055aa54(&local_28,0);
      iVar3 = FUN_0043da8c(param_3,iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x30 +
                                                     *(int *)(param_6 + 0x30) * 0x38));
      local_10 = FUN_0043db50(iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x2c +
                                                *(int *)(param_6 + 0x30) * 0x38),0);
      iVar3 = FUN_0055aa68(&local_28,0);
      iVar3 = FUN_0043da8c(param_3,iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x32 +
                                                     *(int *)(param_6 + 0x30) * 0x38));
      local_14 = FUN_0043db50(iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x2e +
                                                *(int *)(param_6 + 0x30) * 0x38),0);
      iVar3 = FUN_0055aa54(&local_28,0);
      iVar3 = FUN_0043da8c(param_3,iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x2c +
                                                     *(int *)(param_6 + 0x30) * 0x38));
      local_18 = FUN_0043db50(iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x30 +
                                                *(int *)(param_6 + 0x30) * 0x38),0);
      iVar3 = FUN_0055aa68(&local_28,0);
      iVar3 = FUN_0043da8c(param_3,iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x2e +
                                                     *(int *)(param_6 + 0x30) * 0x38));
      uVar5 = FUN_0043db50(iVar3 - *(short *)(*(int *)(iVar1 + 0x788c) + 0x32 +
                                             *(int *)(param_6 + 0x30) * 0x38),0);
      uVar2 = local_18;
      uVar9 = local_14;
      uVar6 = FUN_004358a0(local_c);
      FUN_00523758(*(undefined4 *)(param_6 + 0x4c),param_4,local_10,uVar6,uVar5,uVar2,uVar9);
      FUN_0042742c(local_28.left + param_3,local_28.top + param_3,local_28.right - param_3,param_4,
                   local_28.bottom - param_3);
      if (param_4[2] < *param_4) {
        param_4[2] = *param_4;
      }
      if (param_4[3] < param_4[1]) {
        param_4[3] = param_4[1];
      }
    }
    FUN_0043b8dc(*(undefined4 *)(param_6 + 0x4c));
    iVar1 = FUN_00436ed0();
    if ((iVar1 != local_8) && (param_3 != 0)) {
      uVar2 = FUN_0055aa54(&local_28,0);
      uVar9 = FUN_0055aa68(&local_28,0);
      FUN_0043b8dc(*(undefined4 *)(param_6 + 0x4c));
      uVar5 = FUN_00436ed0();
      FUN_00510a34(local_8,local_28.left,local_28.top,param_3,local_28.top,local_28.left,uVar5,uVar9
                   ,uVar2);
    }
  }
  return;
}

