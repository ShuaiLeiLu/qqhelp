// rea decompile_all
// name: FUN_006a66b8
// address: 0x6a66b8
// body: available
// range: 0x6a66b8-0x6a69c0 inclusive
// range: 0x6a69cb-0x6a6a40 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a66e9 (push 0x6a6a41 followed by fs-segment stack chaining); handler 0x6a6a41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a66fb (push 0x6a69c1 followed by fs-segment stack chaining); handler 0x6a69c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a66b8(int param_1,byte param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int extraout_EDX;
  int iVar6;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [12];
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  int iStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  undefined4 local_c;
  undefined1 auStack_8 [3];
  char local_5;
  
  local_10 = (int *)0xd;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  _auStack_8 = (uint)param_2 << 0x18;
  puStack_20 = (undefined1 *)0x6a66de;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_24 = &LAB_006a6a41;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  auStack_8 = (undefined1  [3])CONCAT12(0,auStack_8._0_2_);
  local_30 = &LAB_006a69c1;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (*(char *)(param_1 + 0x108) != '\0') {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = auStack_8 + 4;
    puStack_20 = auStack_8 + 4;
    goto LAB_006a69d3;
  }
  iStack_38 = 0x6a6728;
  puStack_2c = auStack_8 + 4;
  puStack_20 = auStack_8 + 4;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuyFood_006a6a58);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_34;
    goto LAB_006a69d3;
  }
  iStack_38 = 0x6a674d;
  puStack_3c = (undefined4 *)
               (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuyFoodLow_006a6a74);
  iVar6 = (int)*(undefined4 **)(param_1 + 0x70) >> 0x1f;
  if (iVar6 == extraout_EDX) {
    if (*(undefined4 **)(param_1 + 0x70) <= puStack_3c) {
LAB_006a6773:
      iStack_38 = 0x6a677f;
      FUN_006a3384(param_1,puStack_3c);
      iVar6 = 1000;
      iStack_38 = 0x6a678b;
      cVar2 = FUN_006b3fb0(param_1);
      if (cVar2 != '\0') {
        iStack_38 = 0x6a67a2;
        FUN_0040d0a8(*(undefined4 *)(DAT_0078d9f8 + 0xe4),&local_54);
        iStack_38 = 0x6a67af;
        FUN_004055a4(&local_54,s__mucao_006a6a9c);
        iStack_38 = 0x6a67ba;
        FUN_00405b74(&local_50,local_54);
        iStack_38 = 0x6a67c9;
        iVar6 = (**(code **)(**(int **)PTR_DAT_00787608 + 0x34))(*(int **)PTR_DAT_00787608,local_50)
        ;
      }
      iVar6 = iVar6 - *(int *)(param_1 + 0x70);
      if (*(int *)(param_1 + 0x1c4) < iVar6) {
        iStack_38 = 0x6a67f0;
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuyFeed_006a6aa8);
        if (cVar2 == '\0') {
          iVar6 = *(int *)(param_1 + 0x1c4);
        }
      }
      if (iVar6 < 1) {
        *in_FS_OFFSET = uStack_34;
        goto LAB_006a69d3;
      }
      iStack_38 = 0x6a6826;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_AddFood_006a6afc,
                   s_http___mc__s_qq_com_cgi_bin_cgi__006a6ac8);
      iStack_38 = 1;
      puStack_3c = &local_c;
      uStack_40 = 0x6a6838;
      FUN_0069a0c4(param_1,0x40,local_4c);
      uStack_40 = 0x6a6843;
      FUN_00405b74(&local_58,local_c);
      uStack_40 = 0x6a684e;
      FUN_005e5b04(local_58,&local_10);
      uStack_40 = 0x6a685b;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_total_006a6b08);
      *(undefined4 *)(param_1 + 0x70) = uVar3;
      auStack_8 = (undefined1  [3])CONCAT12(1,auStack_8._0_2_);
      uStack_40 = 0x6a686f;
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_added_006a6b18);
      if (extraout_EDX_00 == 0) {
        if (iVar4 == 0) goto LAB_006a68bf;
LAB_006a687d:
        uStack_40 = 0x6a688d;
        (**(code **)(*local_10 + 0x4c))(local_10,u_added_006a6b18,&local_64);
        iStack_38 = 0x6a689d;
        FUN_00405c00(&local_60,&DAT_006a6b28,local_64);
        iStack_38 = 0x6a68a8;
        FUN_00405564(&local_5c,local_60);
        iStack_38 = 0x6a68ba;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_5c,0xff0000);
      }
      else {
        if (0 < extraout_EDX_00) goto LAB_006a687d;
LAB_006a68bf:
        uStack_40 = 0x6a68cf;
        (**(code **)(*local_10 + 0x4c))(local_10,u_errorContent_006a6b38,&local_70);
        uStack_40 = 0x6a68df;
        FUN_00405c00(&local_6c,&DAT_006a6b58,local_70);
        uStack_40 = 0x6a68ea;
        FUN_00405564(&local_68,local_6c);
        uStack_40 = 0x6a68fc;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_68,0xff);
        uStack_40 = 0x6a6910;
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuyFeed_006a6aa8);
        if (cVar2 == '\0') {
          *(undefined1 *)(param_1 + 0x1d0) = 1;
        }
        else {
          uVar5 = iVar6 * 0x3c;
          if ((int)uVar5 >> 0x1f == *(int *)(DAT_0078d9f8 + 0x34)) {
            if (*(uint *)(DAT_0078d9f8 + 0x30) < uVar5) {
LAB_006a6933:
              if (*(int *)(DAT_0078d9f8 + 0x34) == 0) {
                if (*(int *)(DAT_0078d9f8 + 0x30) != 0) {
LAB_006a6948:
                  iStack_38 = 0x6a6951;
                  FUN_006b7c94(param_1,CONCAT31((int3)((int)uVar5 >> 0x1f),1));
                  iStack_38 = 0x6a6965;
                  FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a6b70,0xff);
                  *in_FS_OFFSET = uStack_34;
                  goto LAB_006a69d3;
                }
              }
              else if (0 < *(int *)(DAT_0078d9f8 + 0x34)) goto LAB_006a6948;
            }
          }
          else if (*(int *)(DAT_0078d9f8 + 0x34) < (int)uVar5 >> 0x1f) goto LAB_006a6933;
          if (iVar6 == 0) {
            iStack_38 = 0x6a697c;
            FUN_006b7c94(param_1,1);
            *in_FS_OFFSET = uStack_34;
            goto LAB_006a69d3;
          }
          if (*(int *)(param_1 + 0x1c4) < iVar6) {
            iStack_38 = 0x6a6997;
            FUN_006a743c(param_1,iVar6);
          }
          if (local_5 == '\0') {
            iStack_38 = 0x6a69a6;
            FUN_006a66b8(param_1,1);
            *in_FS_OFFSET = uStack_34;
            goto LAB_006a69d3;
          }
        }
      }
      puVar1 = puStack_2c;
      *in_FS_OFFSET = uStack_34;
      puStack_2c = (undefined1 *)0x6a69d3;
      FUN_00407300(&local_10,uStack_34,puVar1);
      goto LAB_006a69d3;
    }
  }
  else if (iVar6 <= extraout_EDX) goto LAB_006a6773;
  *in_FS_OFFSET = uStack_34;
  iStack_38 = extraout_EDX;
LAB_006a69d3:
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_006a6a48;
  puStack_24 = (undefined1 *)0x6a69ed;
  FUN_00405a00(&local_70,2,puVar1);
  puStack_24 = (undefined1 *)0x6a69f5;
  FUN_004052dc(&local_68);
  puStack_24 = (undefined1 *)0x6a6a02;
  FUN_00405a00(&local_64,2);
  puStack_24 = (undefined1 *)0x6a6a0a;
  FUN_004052dc(&local_5c);
  puStack_24 = (undefined1 *)0x6a6a12;
  FUN_004059e8(&local_58);
  puStack_24 = (undefined1 *)0x6a6a1a;
  FUN_004052dc(&local_54);
  puStack_24 = (undefined1 *)0x6a6a22;
  FUN_004059e8(&local_50);
  puStack_24 = (undefined1 *)0x6a6a30;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_24 = (undefined1 *)0x6a6a38;
  FUN_00407300(&local_10);
  puStack_24 = (undefined1 *)0x6a6a40;
  FUN_004052dc(&local_c);
  return;
}

