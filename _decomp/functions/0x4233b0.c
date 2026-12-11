// rea decompile_all
// name: FUN_004233b0
// address: 0x4233b0
// body: available
// range: 0x4233b0-0x4234fa inclusive
// range: 0x423502-0x42364b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4233dd (push 0x42364c followed by fs-segment stack chaining); handler 0x42364c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4234b5 (push 0x4234fb followed by fs-segment stack chaining); handler 0x4234fb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004233b0(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,char *param_5)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar8;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined4 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_38 [16];
  undefined4 local_28;
  uint local_24;
  undefined4 local_20;
  int local_1c;
  int *local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_4c = local_38 + 0x34;
  local_40 = 0;
  local_3c = 0;
  local_8 = 0;
  local_c = 0;
  local_28 = 0;
  puStack_50 = &LAB_0042364c;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  local_24 = (uint)(byte)param_5[1];
  puStack_58 = (undefined4 *)0x4233fc;
  local_20 = param_3;
  local_1c = param_2;
  local_18 = param_1;
  FUN_004054d4(&local_3c,param_5 + local_24 + 3);
  puStack_58 = (undefined4 *)0x42340a;
  (**(code **)(*local_18 + 0x3c))(local_18,local_3c,&local_28);
  local_14 = param_4;
  puStack_58 = (undefined4 *)local_24;
  puStack_5c = (undefined1 *)0x423427;
  FUN_00406a34(&local_8,PTR_DAT_0041a510,1);
  local_10 = 0;
  puStack_58 = (undefined4 *)local_24;
  puStack_5c = (undefined1 *)0x423446;
  FUN_00406a34(&local_c,PTR_DAT_004230d4,1);
  if (-1 < (int)(local_24 - 1)) {
    iVar5 = 0;
    uVar7 = local_24;
    do {
      puStack_5c = (undefined1 *)0x42345c;
      puStack_58 = (undefined4 *)(local_38 + 0x34);
      FUN_004230f8(iVar5);
      iVar5 = iVar5 + 1;
      uVar7 = uVar7 - 1;
    } while (uVar7 != 0);
  }
  iVar5 = local_1c;
  cVar4 = *param_5;
  if (cVar4 == '\x01') {
    if (local_1c == 0) {
      puStack_58 = (undefined4 *)local_8;
      puStack_5c = (undefined1 *)0x423497;
      cVar4 = (**(code **)(*local_18 + 0x44))(local_18,local_20,local_28);
      puVar2 = puStack_4c;
      iVar6 = local_10;
      if (cVar4 == '\0') {
        puStack_58 = (undefined4 *)0x4234aa;
        FUN_00422fe0(local_18,local_38);
        puStack_5c = &LAB_004234fb;
        uStack_60 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_60;
        puStack_58 = (undefined4 *)(local_38 + 0x34);
        FUN_00421bd8(local_38);
        uVar8 = local_8;
        cVar4 = (**(code **)(*local_18 + 0x40))(local_18,local_38,local_20,local_8,local_28);
        if (cVar4 == '\0') {
          FUN_00422fbc(local_18);
        }
        uVar3 = uStack_60;
        *in_FS_OFFSET = uVar8;
        uStack_60 = 0x4235d2;
        FUN_00422fe8(local_18,local_38,uVar3);
        return;
      }
    }
    else if (local_24 == 0) {
      puStack_58 = (undefined4 *)local_28;
      puStack_5c = (undefined1 *)0x42351c;
      cVar4 = (**(code **)(*local_18 + 0x48))(local_18,local_1c,local_20);
      puVar2 = puStack_4c;
      iVar6 = local_10;
      if (cVar4 == '\0') {
        puStack_58 = (undefined4 *)local_28;
        puStack_5c = (undefined1 *)local_8;
        uStack_60 = 0x423539;
        cVar4 = (**(code **)(*local_18 + 0x40))(local_18,iVar5,local_20);
        puVar2 = puStack_4c;
        iVar6 = local_10;
        if (cVar4 == '\0') {
          puStack_58 = (undefined4 *)0x423549;
          FUN_00422fbc(local_18);
          puVar2 = puStack_4c;
          iVar6 = local_10;
        }
      }
    }
    else {
      puStack_58 = (undefined4 *)local_28;
      puStack_5c = (undefined1 *)local_8;
      uStack_60 = 0x423564;
      cVar4 = (**(code **)(*local_18 + 0x40))(local_18,local_1c,local_20);
      puVar2 = puStack_4c;
      iVar6 = local_10;
      if (cVar4 == '\0') {
        puStack_58 = (undefined4 *)0x423570;
        FUN_00422fbc(local_18);
        puVar2 = puStack_4c;
        iVar6 = local_10;
      }
    }
  }
  else if (cVar4 == '\x02') {
    if ((local_1c != 0) && (local_24 == 0)) {
      puStack_58 = (undefined4 *)local_28;
      puStack_5c = (undefined1 *)0x423590;
      cVar4 = (**(code **)(*local_18 + 0x48))(local_18,local_1c,local_20);
      puVar2 = puStack_4c;
      iVar6 = local_10;
      if (cVar4 != '\0') goto joined_r0x004235d7;
    }
    puStack_58 = (undefined4 *)0x42359c;
    FUN_00422fbc(local_18);
    puVar2 = puStack_4c;
    iVar6 = local_10;
  }
  else if (cVar4 == '\x04') {
    if ((local_1c == 0) && (local_24 == 1)) {
      puStack_58 = (undefined4 *)local_8;
      puStack_5c = (undefined1 *)0x4235bc;
      cVar4 = (**(code **)(*local_18 + 0x4c))(local_18,local_20,local_28);
      puVar2 = puStack_4c;
      iVar6 = local_10;
      if (cVar4 != '\0') goto joined_r0x004235d7;
    }
    puStack_58 = (undefined4 *)0x4235c8;
    FUN_00422fbc(local_18);
    puVar2 = puStack_4c;
    iVar6 = local_10;
  }
  else {
    puStack_58 = (undefined4 *)0x4235d2;
    FUN_00422fbc(local_18);
    puVar2 = puStack_4c;
    iVar6 = local_10;
  }
joined_r0x004235d7:
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    puVar1 = (undefined4 *)(local_c + iVar6 * 8);
    if (puVar1[1] != 0) {
      puStack_58 = &local_40;
      puStack_5c = (undefined1 *)0x4235fb;
      puStack_4c = puVar2;
      FUN_00405d34(*puVar1,1,0x7fffffff);
      puStack_58 = (undefined4 *)0x423606;
      FUN_00405564(puVar1[1],local_40);
      puVar2 = puStack_4c;
    }
  }
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_00423653;
  puStack_50 = (undefined1 *)0x42361f;
  FUN_004059e8(&local_40,uStack_54,puVar2);
  puStack_50 = (undefined1 *)0x423627;
  FUN_004052dc(&local_3c);
  puStack_50 = (undefined1 *)0x42362f;
  FUN_004052dc(&local_28);
  puStack_50 = (undefined1 *)0x42363d;
  FUN_00406b60(&local_c,PTR_DAT_004230d4);
  puStack_50 = (undefined1 *)0x42364b;
  FUN_00406b60(&local_8,PTR_DAT_0041a510);
  return;
}

