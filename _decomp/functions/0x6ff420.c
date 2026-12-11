// rea decompile_all
// name: FUN_006ff420
// address: 0x6ff420
// body: available
// range: 0x6ff420-0x6ff827 inclusive
// range: 0x6ff832-0x6ff8a1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ff44e (push 0x6ff8a2 followed by fs-segment stack chaining); handler 0x6ff8a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ff45c (push 0x6ff828 followed by fs-segment stack chaining); handler 0x6ff828 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ff420(int param_1)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int *unaff_EBX;
  int iVar9;
  int *in_FS_OFFSET;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 *puStack_44;
  undefined4 *puStack_40;
  int iStack_3c;
  undefined4 *puStack_38;
  int iStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar8 = 0x13;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  puStack_1c = (undefined1 *)0x6ff443;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_006ff8a2;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  puStack_2c = &LAB_006ff828;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  iStack_34 = 0x6ff475;
  puStack_28 = local_6c + 0x68;
  puStack_1c = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetStorage_006ff8f8,
               s_http___nc__s_qq_com_cgi_bin_cgi__006ff8b8);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_4c = 0;
  local_48 = 0;
  iStack_34 = 1;
  puStack_38 = &local_c;
  iStack_3c = 0x6ff4b4;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xd),local_6c);
  iStack_3c = 0x6ff4bf;
  FUN_00405b74(&local_70,local_c);
  iStack_3c = 0x6ff4ca;
  FUN_005e5b04(local_70,local_6c + 0x5c);
  iStack_3c = 0x6ff4da;
  (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_crop_006ff908,&local_74);
  iStack_3c = 0x6ff4e5;
  FUN_00407318(local_6c + 0x5c,local_74);
  iStack_3c = 0x6ff4f0;
  iVar8 = (**(code **)(*unaff_EBX + 0x90))();
  iVar8 = *(int *)(iVar8 + 8);
  puStack_40 = (undefined4 *)0x6ff50c;
  iStack_3c = iVar8;
  FUN_00406a34(local_8 + 0x144,PTR_DAT_006c12a4,1);
  if (-1 < iVar8 + -1) {
    iVar9 = 0;
    do {
      iStack_3c = 0x6ff529;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      iStack_3c = 0x6ff533;
      FUN_005ecadc(uVar4,iVar9,&local_78);
      iStack_3c = 0x6ff540;
      uVar4 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_006ff918);
      iStack_3c = 0x6ff550;
      iVar5 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
      iStack_3c = 0x6ff55e;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      iStack_3c = 0x6ff568;
      FUN_005ecadc(uVar4,iVar9,&local_7c);
      iStack_3c = 0x6ff575;
      iVar6 = (**(code **)(*local_7c + 0x34))(local_7c,u_isLock_006ff924);
      if (extraout_EDX == 0 && iVar6 == 1) {
LAB_006ff5be:
        uVar2 = 1;
      }
      else {
        if ((iVar5 != 0) && (*(char *)(iVar5 + 0x27) != '\0')) {
          iStack_3c = 0x6ff599;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          iStack_3c = 0x6ff5a3;
          FUN_005ecadc(uVar4,iVar9,&local_80);
          iStack_3c = 0x6ff5b0;
          iVar6 = (**(code **)(*local_80 + 0x34))(local_80,u_isLock_006ff924);
          if (extraout_EDX_00 == 0 && iVar6 == 0) goto LAB_006ff5be;
        }
        uVar2 = 0;
      }
      *(undefined1 *)(*(int *)(local_8 + 0x144) + 4 + iVar9 * 0xc) = uVar2;
      *(int *)(*(int *)(local_8 + 0x144) + iVar9 * 0xc) = iVar5;
      iStack_3c = 0x6ff5ea;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      iStack_3c = 0x6ff5f4;
      FUN_005ecadc(uVar4,iVar9,&local_84);
      iStack_3c = 0x6ff601;
      uVar4 = (**(code **)(*local_84 + 0x34))(local_84,u_amount_006ff938);
      *(undefined4 *)(*(int *)(local_8 + 0x144) + 8 + iVar9 * 0xc) = uVar4;
      iVar9 = iVar9 + 1;
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  local_4c = 1;
  local_48 = 0;
  iStack_3c = 1;
  puStack_40 = &local_c;
  puStack_44 = (undefined1 *)0x6ff63b;
  FUN_006ebda4(local_8,0xd,local_6c);
  puStack_44 = (undefined1 *)0x6ff649;
  FUN_00405b74(&local_88,local_c);
  puStack_44 = (undefined1 *)0x6ff657;
  FUN_005e5b04(local_88,local_6c + 0x5c);
  puStack_44 = (undefined1 *)0x6ff66a;
  (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_crop_006ff908,&local_8c);
  puStack_44 = (undefined1 *)0x6ff678;
  FUN_00407318(local_6c + 0x5c,local_8c);
  puStack_44 = (undefined1 *)0x6ff683;
  iVar8 = (**(code **)(*unaff_EBX + 0x90))();
  iVar8 = *(int *)(iVar8 + 8);
  if (-1 < iVar8 + -1) {
    iVar9 = 0;
    do {
      puStack_44 = (undefined1 *)0x6ff6a3;
      iVar5 = FUN_00406858(*(undefined4 *)(local_8 + 0x144));
      puStack_44 = (undefined1 *)(iVar5 + 1);
      local_48 = 0x6ff6c1;
      FUN_00406a34(local_8 + 0x144,PTR_DAT_006c12a4,1);
      puStack_44 = (undefined1 *)0x6ff6cf;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      puStack_44 = (undefined1 *)0x6ff6dc;
      FUN_005ecadc(uVar4,iVar9,&local_90);
      puStack_44 = (undefined1 *)0x6ff6ec;
      uVar4 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_006ff918);
      puStack_44 = (undefined1 *)0x6ff6fc;
      iVar6 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
      puStack_44 = (undefined1 *)0x6ff70a;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      puStack_44 = (undefined1 *)0x6ff717;
      FUN_005ecadc(uVar4,iVar9,&local_94);
      puStack_44 = (undefined1 *)0x6ff727;
      iVar7 = (**(code **)(*local_94 + 0x34))(local_94,u_isLock_006ff924);
      if (extraout_EDX_01 == 0 && iVar7 == 1) {
LAB_006ff776:
        uVar2 = 1;
      }
      else {
        if ((iVar6 != 0) && (*(char *)(iVar6 + 0x27) != '\0')) {
          puStack_44 = (undefined1 *)0x6ff74b;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          puStack_44 = (undefined1 *)0x6ff758;
          FUN_005ecadc(uVar4,iVar9,&local_98);
          puStack_44 = (undefined1 *)0x6ff768;
          iVar7 = (**(code **)(*local_98 + 0x34))(local_98,u_isLock_006ff924);
          if (extraout_EDX_02 == 0 && iVar7 == 0) goto LAB_006ff776;
        }
        uVar2 = 0;
      }
      *(undefined1 *)(*(int *)(local_8 + 0x144) + 4 + iVar5 * 0xc) = uVar2;
      *(int *)(*(int *)(local_8 + 0x144) + iVar5 * 0xc) = iVar6;
      puStack_44 = (undefined1 *)0x6ff7a5;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      puStack_44 = (undefined1 *)0x6ff7b2;
      FUN_005ecadc(uVar4,iVar9,&local_9c);
      puStack_44 = (undefined1 *)0x6ff7c2;
      uVar4 = (**(code **)(*local_9c + 0x34))(local_9c,u_amount_006ff938);
      *(undefined4 *)(*(int *)(local_8 + 0x144) + 8 + iVar5 * 0xc) = uVar4;
      iVar9 = iVar9 + 1;
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  puStack_44 = (undefined1 *)0x6ff7f0;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BuyFromAD_006ff94c);
  if (cVar3 != '\0') {
    puStack_44 = (undefined1 *)0x6ff808;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTBuyLeast_006ff964);
    if (cVar3 != '\0') {
      puStack_44 = (undefined1 *)0x6ff817;
      FUN_0071fb28(local_8,0xffffffff);
    }
  }
  local_48 = 0x6ff81d;
  puStack_44 = local_6c + 0x68;
  FUN_006ff314();
  puVar1 = puStack_38;
  *in_FS_OFFSET = (int)puStack_40;
  puStack_38 = (undefined4 *)0x6ff83a;
  FUN_00407300(local_6c + 0x5c,puStack_40,puVar1);
  *in_FS_OFFSET = iStack_34;
  puStack_2c = &LAB_006ff8a9;
  iStack_30 = 0x6ff85d;
  FUN_00405f54(&local_9c,PTR_DAT_005e53f8,5);
  iStack_30 = 0x6ff868;
  FUN_004059e8(&local_88);
  iStack_30 = 0x6ff87b;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,5);
  iStack_30 = 0x6ff883;
  FUN_004059e8(&local_70);
  iStack_30 = 0x6ff891;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  iStack_30 = 0x6ff899;
  FUN_00407300(local_6c + 0x5c);
  iStack_30 = 0x6ff8a1;
  FUN_004052dc(&local_c);
  return;
}

