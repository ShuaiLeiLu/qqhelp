// rea decompile_all
// name: FUN_0062b114
// address: 0x62b114
// body: available
// range: 0x62b114-0x62b387 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62b13c (push 0x62b388 followed by fs-segment stack chaining); handler 0x62b388 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_0062b114(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int iVar5;
  int *in_FS_OFFSET;
  char ****local_5c;
  char ****local_58;
  char ****local_54;
  char ****local_50;
  char ****local_4c;
  char ****local_48;
  char ***local_44;
  int *local_40;
  int *local_3c;
  char ***local_38;
  undefined4 local_34;
  undefined1 **ppuStack_30;
  int local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 local_14;
  int local_10;
  int local_c;
  char ***local_8;
  
  local_24 = (char ****)((int)register0x00000010 + -4);
  local_14 = (char **)0xa;
  do {
    local_c = 0;
    local_14 = (char **)((int)local_14 + -1);
  } while (local_14 != (char **)0x0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_0062b388;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_2c;
  ppuStack_30 = &local_28;
  local_34 = 0x62b154;
  local_8 = (char ***)local_14;
  local_34 = FUN_0040559c(param_1);
  local_38 = (char ***)0x62b15c;
  local_38 = (char ***)FUN_0040559c(param_2);
  local_3c = &local_c;
  local_40 = &local_10;
  local_44 = (char ***)&local_8;
  local_48 = (char ****)0x62b175;
  FUN_0062a8a8(param_1,param_2,&local_24);
  local_48 = (char ****)0x62b17d;
  iVar2 = FUN_0040559c(local_24);
  local_48 = (char ****)0x62b187;
  local_2c = FUN_0040559c(local_28);
  local_48 = (char ****)0x62b192;
  iVar3 = FUN_0040579c(local_28);
  local_48 = (char ****)0x62b19d;
  FUN_004052dc(&local_14);
  iVar5 = local_10 + -1;
  if (-1 < iVar5) {
    do {
      if (local_c < 9) {
        local_48 = (char ****)0x62b1b8;
        iVar4 = FUN_0040d214(local_24);
        local_4c = (char ****)(iVar4 * (*(byte *)(iVar3 + iVar5) - 0x30));
        local_48 = (char ****)0x0;
        local_50 = (char ****)0x62b1d0;
        FUN_0040d194(&local_34);
        local_48 = (char ****)0x62b1de;
        FUN_004055e8((int)register0x00000010 + -0x1c,local_34,local_14);
      }
      else {
        local_48 = local_24;
        local_4c = (char ****)CONCAT31((int3)((uint)iVar3 >> 8),*(char *)(iVar3 + iVar5) + -0x30);
        local_50 = &local_38;
        local_54 = (char ****)0x62b1f6;
        FUN_0062b060();
        local_48 = (char ****)0x62b204;
        FUN_004055e8((int)register0x00000010 + -0x1c,local_38,local_14);
      }
      local_48 = (char ****)0x62b212;
      FUN_0062ab10(unaff_ESI,unaff_EBX,&local_3c);
      local_48 = (char ****)0x62b21d;
      FUN_00405374((int)register0x00000010 + -0x18,local_3c);
      local_48 = (char ****)0x62b22a;
      FUN_004055a4(&local_14,&DAT_0062b3a0);
      iVar5 = iVar5 + -1;
    } while (iVar5 != -1);
  }
  local_48 = (char ****)0x62b23e;
  FUN_00405330(0,unaff_EBX);
  while (*(char *)ppppcRam00000000 == '0') {
    local_48 = (char ****)0x0;
    local_4c = (char ****)0x62b248;
    iVar3 = FUN_0040559c(ppppcRam00000000);
    local_4c = (char ****)0x62b257;
    FUN_004057fc(ppppcRam00000000,2,iVar3 + -1);
  }
  if (local_8 != (char ***)0xffffff01) {
    local_48 = (char ****)0x62b272;
    iVar3 = FUN_0040559c(ppppcRam00000000);
    iVar3 = iVar3 - (int)local_8;
    if (iVar3 == 0) {
      local_48 = (char ****)0x62b288;
      FUN_00403990(&local_44,&DAT_0062b3a4);
      local_48 = (char ****)0x62b2a1;
      FUN_00403960(&local_44,&local_48,2);
      local_48 = (char ****)0x62b2ac;
      FUN_00405540(&local_40,&local_44);
      local_48 = (char ****)0x62b2b8;
      FUN_004055e8(0,local_40,ppppcRam00000000);
    }
    else if (iVar3 < 1) {
      if (iVar3 < 0) {
        local_48 = (char ****)0x62b312;
        FUN_004054c4(&local_58,(uint)ppuStack_30 >> 0x18);
        local_48 = local_58;
        local_4c = (char ****)0x62b323;
        FUN_0040598c(0x30,-iVar3,&local_5c);
        local_4c = local_5c;
        local_50 = ppppcRam00000000;
        local_54 = (char ****)0x62b334;
        FUN_0040565c(0,3);
      }
    }
    else {
      local_48 = (char ****)&local_4c;
      local_4c = (char ****)0x62b2d0;
      FUN_004057fc(ppppcRam00000000,1,iVar3);
      local_48 = local_4c;
      local_4c = (char ****)0x62b2de;
      FUN_004054c4(&local_50,(uint)ppuStack_30 >> 0x18);
      local_4c = local_50;
      local_50 = (char ****)&local_54;
      local_54 = (char ****)0x62b2f2;
      FUN_004057fc(ppppcRam00000000,iVar3 + 1,local_8);
      local_50 = local_54;
      local_54 = (char ****)0x62b301;
      FUN_0040565c(0,3);
    }
    if (0x400 < iVar2 + local_2c) {
      local_48 = (char ****)0x62b346;
      FUN_004052dc(0);
    }
  }
  piVar1 = local_3c;
  *in_FS_OFFSET = (int)local_44;
  local_3c = (int *)&LAB_0062b38f;
  local_40 = (int *)0x62b360;
  FUN_00405300(&local_5c,5,piVar1);
  local_40 = (int *)0x62b36d;
  FUN_00405300(&local_40,4);
  local_40 = (int *)0x62b37a;
  FUN_00405300(&local_28,2);
  local_40 = (int *)0x62b387;
  FUN_00405300((int)register0x00000010 + -0x1c,3);
  return;
}

