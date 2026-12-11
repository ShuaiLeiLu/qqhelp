// rea decompile_all
// name: FUN_0069b2a0
// address: 0x69b2a0
// body: available
// range: 0x69b2a0-0x69b790 inclusive
// range: 0x69b79b-0x69b7db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69b2ce (push 0x69b7dc followed by fs-segment stack chaining); handler 0x69b7dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69b2e0 (push 0x69b791 followed by fs-segment stack chaining); handler 0x69b791 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069b2a0(int param_1)

{
  uint uVar1;
  undefined1 *puVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  int *in_FS_OFFSET;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_4c;
  undefined4 *puStack_48;
  undefined4 local_44;
  int local_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined4 *puStack_30;
  int local_2c;
  int iStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  local_10 = 0xe;
  do {
    uStack_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  puStack_20 = (undefined1 *)0x69b2c3;
  FUN_00405e38(&local_4c,PTR_DAT_006cc510);
  puStack_24 = &LAB_0069b7dc;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  uStack_8 = uStack_8 & 0xffffff;
  puStack_30 = (undefined4 *)&LAB_0069b791;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  if (param_1 == DAT_0078d9f8) {
    uStack_38 = 0x69b2ff;
    local_2c = (int)register0x00000010 + -4;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MyMCHelp_0069b7f4);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = iStack_34;
      goto LAB_0069b7a3;
    }
  }
  else {
    uStack_38 = 0x69b324;
    local_2c = (int)register0x00000010 + -4;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCFriendHelp_0069b80c);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = iStack_34;
      goto LAB_0069b7a3;
    }
  }
  uStack_38 = 0x69b349;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCWhiteNoHelp_0069b82c);
  if (cVar3 != '\0') {
    uStack_38 = 0x69b354;
    cVar3 = FUN_0069cd5c(param_1);
    if (cVar3 != '\0') {
      *in_FS_OFFSET = iStack_34;
      goto LAB_0069b7a3;
    }
  }
  local_44 = *(undefined4 *)(param_1 + 0x20);
  local_40 = *(int *)(param_1 + 0x24);
  uStack_38 = 0x69b37c;
  FUN_00405374(&local_4c,*(undefined4 *)(param_1 + 0x18));
  uStack_38 = 0x69b386;
  cVar3 = FUN_006ae0a0(DAT_0078d9f8);
  if (cVar3 == '\0') {
    uStack_38 = 0x69b3a4;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_KillMosquito_0069b888,
                 s_http___mc__s_qq_com_cgi_bin_cgi__0069b850);
    uVar1 = *(uint *)(param_1 + 0x74);
    if (0 < (int)uVar1) {
      uVar4 = uVar1 & 0x80000001;
      if ((int)uVar4 < 0) {
        uVar4 = (uVar4 - 1 | 0xfffffffe) + 1;
      }
      if (uVar4 == 0) {
        if (uVar1 == 2) {
          local_2c = 1;
          uStack_38 = 1;
          puStack_3c = &local_c;
          local_40 = 0x69b406;
          FUN_0069a0c4(param_1,0xffffff32,&local_4c);
          local_40 = 0x69b411;
          FUN_00405b74(&local_50,local_c);
          local_40 = 0x69b41c;
          FUN_005e5b04(local_50,&local_10);
          local_40 = local_10;
          local_44 = 0x69b42f;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
        }
        else if (uVar1 == 4) {
          local_2c = 1;
          uStack_38 = 1;
          puStack_3c = &local_c;
          local_40 = 0x69b454;
          FUN_0069a0c4(param_1,0xffffff32,&local_4c);
          local_40 = 0x69b45f;
          FUN_00405b74(&local_54,local_c);
          local_40 = 0x69b46a;
          FUN_005e5b04(local_54,&local_10);
          local_40 = local_10;
          local_44 = 0x69b47d;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
          local_2c = 2;
          local_44 = 1;
          puStack_48 = &local_c;
          local_4c = 0x69b49d;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_4c = 0x69b4a8;
          FUN_00405b74(&local_58,local_c);
          local_4c = 0x69b4b3;
          FUN_005e5b04(local_58,&local_10);
          local_4c = local_10;
          local_50 = 0x69b4c6;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
        }
        else if (uVar1 == 6) {
          local_2c = 1;
          uStack_38 = 1;
          puStack_3c = &local_c;
          local_40 = 0x69b4eb;
          FUN_0069a0c4(param_1,0xffffff32,&local_4c);
          local_40 = 0x69b4f6;
          FUN_00405b74(&local_5c,local_c);
          local_40 = 0x69b501;
          FUN_005e5b04(local_5c,&local_10);
          local_40 = local_10;
          local_44 = 0x69b514;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
          local_2c = 2;
          local_44 = 1;
          puStack_48 = &local_c;
          local_4c = 0x69b534;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_4c = 0x69b53f;
          FUN_00405b74(&local_60,local_c);
          local_4c = 0x69b54a;
          FUN_005e5b04(local_60,&local_10);
          local_4c = local_10;
          local_50 = 0x69b55d;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
        }
      }
      else if (uVar4 == 1) {
        if (uVar1 == 1) {
          local_2c = 1;
          uStack_38 = 1;
          puStack_3c = &local_c;
          local_40 = 0x69b598;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_40 = 0x69b5a3;
          FUN_00405b74(&local_64,local_c);
          local_40 = 0x69b5ae;
          FUN_005e5b04(local_64,&local_10);
          local_40 = local_10;
          local_44 = 0x69b5c1;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
        }
        else if (uVar1 == 3) {
          local_2c = 1;
          uStack_38 = 1;
          puStack_3c = &local_c;
          local_40 = 0x69b5e6;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_40 = 0x69b5f1;
          FUN_00405b74(&local_68,local_c);
          local_40 = 0x69b5fc;
          FUN_005e5b04(local_68,&local_10);
          local_40 = local_10;
          local_44 = 0x69b60f;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
          local_2c = 2;
          local_44 = 1;
          puStack_48 = &local_c;
          local_4c = 0x69b62f;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_4c = 0x69b63a;
          FUN_00405b74(&local_6c,local_c);
          local_4c = 0x69b645;
          FUN_005e5b04(local_6c,&local_10);
          local_4c = local_10;
          local_50 = 0x69b658;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
        }
        else if (uVar1 == 5) {
          local_2c = 1;
          uStack_38 = 1;
          puStack_3c = &local_c;
          local_40 = 0x69b67d;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_40 = 0x69b688;
          FUN_00405b74(&local_70,local_c);
          local_40 = 0x69b693;
          FUN_005e5b04(local_70,&local_10);
          local_40 = local_10;
          local_44 = 0x69b6a6;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
          local_2c = 2;
          local_44 = 1;
          puStack_48 = &local_c;
          local_4c = 0x69b6c6;
          FUN_0069a0c4(param_1,0x32,&local_4c);
          local_4c = 0x69b6d1;
          FUN_00405b74(&local_74,local_c);
          local_4c = 0x69b6dc;
          FUN_005e5b04(local_74,&local_10);
          local_4c = local_10;
          local_50 = 0x69b6ef;
          FUN_006e2554(PTR_DAT_006cc7a8,0x32,&local_4c);
        }
      }
    }
  }
  uStack_38 = 0x69b6f9;
  cVar3 = FUN_006adff4(DAT_0078d9f8);
  if (cVar3 == '\0') {
    uStack_38 = 0x69b713;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_ClearDejecta_0069b8a0,
                 s_http___mc__s_qq_com_cgi_bin_cgi__0069b850);
    iVar5 = *(int *)(param_1 + 0x78);
    if ((0 < iVar5) && (-1 < iVar5 + -1)) {
      do {
        local_2c = 1;
        puStack_30 = &local_c;
        iStack_34 = 0x69b740;
        FUN_0069a0c4(param_1,0x31,&local_4c);
        iStack_34 = 0x69b74b;
        FUN_00405b74(&local_78,local_c);
        iStack_34 = 0x69b756;
        FUN_005e5b04(local_78,&local_10);
        iStack_34 = local_10;
        uStack_38 = 0x69b769;
        FUN_006e2554(PTR_DAT_006cc7a8,0x31,&local_4c);
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  iVar5 = local_2c;
  if ((0 < *(int *)(param_1 + 0x74)) || (0 < *(int *)(param_1 + 0x78))) {
    *(undefined4 *)(param_1 + 0x74) = 0;
    *(undefined4 *)(param_1 + 0x78) = 0;
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
  }
  *in_FS_OFFSET = iStack_34;
  local_2c = 0x69b7a3;
  FUN_00407300(&local_10,iStack_34,iVar5);
LAB_0069b7a3:
  puVar2 = puStack_20;
  *in_FS_OFFSET = iStack_28;
  puStack_20 = &LAB_0069b7e3;
  puStack_24 = (undefined1 *)0x69b7bd;
  FUN_00405a00(&local_78,0xb,puVar2);
  puStack_24 = (undefined1 *)0x69b7cb;
  FUN_00405f08(&local_4c,PTR_DAT_006cc510);
  puStack_24 = (undefined1 *)0x69b7d3;
  FUN_00407300(&local_10);
  puStack_24 = (undefined1 *)0x69b7db;
  FUN_004052dc(&local_c);
  return;
}

