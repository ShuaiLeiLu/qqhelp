// rea decompile_all
// name: FUN_0073d178
// address: 0x73d178
// body: available
// range: 0x73d178-0x73d4f9 inclusive
// range: 0x73d504-0x73d55a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73d1a6 (push 0x73d55b followed by fs-segment stack chaining); handler 0x73d55b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73d1b4 (push 0x73d4fa followed by fs-segment stack chaining); handler 0x73d4fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073d178(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar9;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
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
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 0x13;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_1c = (undefined1 *)0x73d19b;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_0073d55b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_0073d4fa;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_34 = 0x73d1cb;
  puStack_28 = local_6c + 0x68;
  puStack_1c = local_6c + 0x68;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTAutoOrder_0073d570);
  uVar8 = cVar2 == '\0';
  if ((bool)uVar8) {
    *in_FS_OFFSET = uStack_30;
  }
  else {
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    uStack_34 = 0x73d20e;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCQTOrderHome_0073d5d8,
                 s_http___nc_qzone_qq_com_cgi_bin_e_0073d590);
    uStack_34 = 1;
    puStack_38 = &local_c;
    uStack_3c = 0x73d223;
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0x66),local_6c);
    uStack_3c = 0x73d22e;
    FUN_00405b74(&local_70,local_c);
    uStack_3c = 0x73d239;
    FUN_005e5b04(local_70,local_6c + 0x5c);
    uStack_3c = 0x73d249;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_0073d5ec,&local_74);
    uStack_34 = 0x73d256;
    FUN_00405cb0(local_74,&DAT_0073d5fc);
    if ((bool)uVar8) {
      uStack_34 = 0x73d269;
      iVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
      uStack_34 = *(undefined4 *)(iVar5 + 8);
      puStack_38 = (undefined4 *)0x73d285;
      FUN_00406a34(local_8 + 0x2a8,PTR_DAT_006eb9a8,1);
      uStack_34 = 0x73d295;
      iVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
      iVar5 = *(int *)(iVar5 + 8);
      if (-1 < iVar5 + -1) {
        iVar6 = 0;
        do {
          uStack_34 = 0x73d2b4;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
          uStack_34 = 0x73d2be;
          FUN_005ecadc(uVar3,iVar6,&local_78);
          uStack_34 = 0x73d2cb;
          uVar3 = (**(code **)(*local_78 + 0x34))(local_78,u_addCoin_0073d614);
          *(undefined4 *)(*(int *)(local_8 + 0x2a8) + iVar6 * 0x20) = uVar3;
          uStack_34 = 0x73d2e9;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
          uStack_34 = 0x73d2f3;
          FUN_005ecadc(uVar3,iVar6,&local_7c);
          uStack_34 = 0x73d300;
          uVar3 = (**(code **)(*local_7c + 0x34))(local_7c,u_addExp_0073d628);
          *(undefined4 *)(*(int *)(local_8 + 0x2a8) + 4 + iVar6 * 0x20) = uVar3;
          uStack_34 = 0x73d31a;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
          uStack_34 = 0x73d324;
          FUN_005ecadc(uVar3,iVar6,&local_80);
          uStack_34 = 0x73d331;
          puStack_38 = (undefined4 *)(**(code **)(*local_80 + 0x34))(local_80,u_stamp_0073d63c);
          uStack_3c = 0x73d33d;
          FUN_006cdb5c(PTR_DAT_006cc700);
          *(double *)(*(int *)(local_8 + 0x2a8) + 0x10 + iVar6 * 0x20) = (double)in_ST0;
          uStack_34 = 0x73d358;
          fVar9 = in_ST7;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
          uStack_34 = 0x73d362;
          FUN_005ecadc(uVar3,iVar6,&local_84);
          uStack_34 = 0x73d36f;
          uVar3 = (**(code **)(*local_84 + 0x34))(local_84,u_status_0073d64c);
          *(undefined4 *)(*(int *)(local_8 + 0x2a8) + 0x18 + iVar6 * 0x20) = uVar3;
          uStack_34 = 0x73d389;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
          uStack_34 = 0x73d396;
          FUN_005ecadc(uVar3,iVar6,&local_88);
          uStack_34 = 0x73d3a6;
          iVar4 = (**(code **)(*local_88 + 0x5c))(local_88,&DAT_0073d660);
          uStack_34 = *(undefined4 *)(iVar4 + 8);
          puStack_38 = (undefined4 *)0x73d3c7;
          FUN_00406a34(*(int *)(local_8 + 0x2a8) + 8 + iVar6 * 0x20,PTR_DAT_006eb598,1);
          uStack_34 = 0x73d3d7;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
          uStack_34 = 0x73d3e4;
          FUN_005ecadc(uVar3,iVar6,&local_8c);
          uStack_34 = 0x73d3f4;
          iVar4 = (**(code **)(*local_8c + 0x5c))(local_8c,&DAT_0073d660);
          iVar4 = *(int *)(iVar4 + 8);
          if (-1 < iVar4 + -1) {
            iVar7 = 0;
            do {
              uStack_34 = 0x73d413;
              uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
              uStack_34 = 0x73d420;
              FUN_005ecadc(uVar3,iVar6,&local_94);
              uStack_34 = 0x73d430;
              uVar3 = (**(code **)(*local_94 + 0x5c))(local_94,&DAT_0073d660);
              uStack_34 = 0x73d43d;
              FUN_005ecadc(uVar3,iVar7,&local_90);
              uStack_34 = 0x73d44d;
              uVar3 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_0073d668);
              uStack_34 = 0x73d457;
              uVar3 = FUN_0073d988(local_8,uVar3);
              *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x2a8) + 8 + iVar6 * 0x20) + iVar7 * 8) =
                   uVar3;
              uStack_34 = 0x73d479;
              uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_order_0073d604);
              uStack_34 = 0x73d486;
              FUN_005ecadc(uVar3,iVar6,&local_9c);
              uStack_34 = 0x73d496;
              uVar3 = (**(code **)(*local_9c + 0x5c))(local_9c,&DAT_0073d660);
              uStack_34 = 0x73d4a3;
              FUN_005ecadc(uVar3,iVar7,&local_98);
              uStack_34 = 0x73d4b3;
              uVar3 = (**(code **)(*local_98 + 0x34))(local_98,&LAB_0073d674);
              *(undefined4 *)
               (*(int *)(*(int *)(local_8 + 0x2a8) + 8 + iVar6 * 0x20) + 4 + iVar7 * 8) = uVar3;
              iVar7 = iVar7 + 1;
              iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
          }
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          in_ST7 = fVar9;
        } while (iVar5 != 0);
      }
      uStack_34 = 0x73d4e8;
      FUN_0073e0bc(local_8,unaff_EBX);
      uStack_34 = 0x73d4f0;
      FUN_006f4554(local_8);
    }
    puVar1 = puStack_28;
    *in_FS_OFFSET = uStack_30;
    puStack_28 = (undefined1 *)0x73d50c;
    FUN_00407300(local_6c + 0x5c,uStack_30,puVar1);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0073d562;
  puStack_20 = (undefined1 *)0x73d52f;
  FUN_00405f54(&local_9c,PTR_DAT_005e53f8,10);
  puStack_20 = (undefined1 *)0x73d53c;
  FUN_00405a00(&local_74,2);
  puStack_20 = (undefined1 *)0x73d54a;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x73d552;
  FUN_00407300(local_6c + 0x5c);
  puStack_20 = (undefined1 *)0x73d55a;
  FUN_004052dc(&local_c);
  return;
}

