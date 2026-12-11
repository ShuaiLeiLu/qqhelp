// rea decompile_all
// name: FUN_007551b8
// address: 0x7551b8
// body: available
// range: 0x7551b8-0x75542a inclusive
// range: 0x755435-0x755492 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7551e5 (push 0x755493 followed by fs-segment stack chaining); handler 0x755493 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7551f3 (push 0x75542b followed by fs-segment stack chaining); handler 0x75542b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007551b8(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int *unaff_EBX;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_48;
  undefined *local_44;
  undefined4 *local_40;
  undefined1 *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar4 = 0x10;
  do {
    local_8 = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  uStack_1c = (undefined1 *)0x7551da;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00755493;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar5 = 1;
  puStack_2c = &LAB_0075542b;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x75520c;
  puStack_28 = local_64 + 0x60;
  uStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFreeZhuZao_007554e8,
               s_https___nc_qzone_qq_com_cgi_bin__007554ac);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  uStack_34 = 1;
  puStack_38 = &local_8;
  puStack_3c = (undefined1 *)0x75523c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x4c),local_64);
  puStack_3c = (undefined1 *)0x755247;
  FUN_00405b74(&local_68,local_8);
  puStack_3c = (undefined1 *)0x755252;
  FUN_005e5b04(local_68,local_64 + 0x54);
  puStack_3c = (undefined1 *)0x755262;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_007554fc,&local_6c);
  puStack_3c = (undefined1 *)0x75526f;
  FUN_00405cb0(local_6c,&DAT_0075550c);
  if ((bool)uVar5) {
    puStack_3c = (undefined1 *)0x755282;
    iVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_vt2991_00755514);
    puStack_3c = (undefined1 *)0x755291;
    iVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_dailyTool_00755528);
    if ((extraout_EDX == 0) && (uVar5 = iVar3 == 0, (bool)uVar5)) {
      puStack_3c = (undefined1 *)0x7552b1;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFreeZhuZao_007554e8,
                   s_https___nc_qzone_qq_com_cgi_bin__00755544);
      puStack_3c = (undefined1 *)0x1;
      local_40 = &local_c;
      local_44 = (undefined *)0x7552c5;
      FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x4c),local_64);
      local_44 = (undefined *)0x7552d0;
      FUN_00405b74(&local_70,local_c);
      local_44 = (undefined *)0x7552db;
      FUN_005e5b04(local_70,local_64 + 0x50);
      local_44 = (undefined *)0x7552eb;
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_007554fc,&local_74);
      puStack_3c = (undefined1 *)0x7552f8;
      FUN_00405cb0(local_74,&DAT_0075550c);
      if ((bool)uVar5) {
        puStack_3c = (undefined1 *)0x75530e;
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_00755584,0xff);
      }
    }
    puStack_3c = (undefined1 *)0x755322;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOZhuZao_007555a0);
    if (cVar2 == '\0') {
      while (0 < iVar4) {
        puStack_3c = (undefined1 *)0x755348;
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFreeZhuZao_007554e8,
                     s_https___nc_qzone_qq_com_cgi_bin__007555bc);
        local_5c = 0;
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        uVar5 = iVar4 == 10;
        puStack_3c = (undefined1 *)0x1;
        local_40 = &local_c;
        local_44 = (undefined *)0x75539b;
        FUN_006ebda4(param_1,CONCAT22(extraout_var_01,0x4c),local_64);
        local_44 = (undefined *)0x7553a6;
        FUN_00405b74(&local_78,local_c);
        local_44 = (undefined *)0x7553b1;
        FUN_005e5b04(local_78,local_64 + 0x50);
        local_44 = (undefined *)0x7553c1;
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_007554fc,&local_7c);
        puStack_3c = (undefined1 *)0x7553ce;
        FUN_00405cb0(local_7c,&DAT_0075550c);
        if (!(bool)uVar5) break;
        puStack_3c = &LAB_007555fc;
        uStack_48 = 0x7553e3;
        FUN_0040d194(&local_84);
        local_40 = local_84;
        local_44 = &DAT_00755614;
        uStack_48 = 0x7553f8;
        FUN_0040565c(&local_80,3);
        uStack_48 = 0x75540a;
        FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
        uStack_48 = 0x755417;
        iVar4 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_vt2991_00755514);
      }
    }
  }
  iVar4 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x75543d;
  FUN_00407300(local_64 + 0x54,puStack_38,iVar4);
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0075549a;
  puStack_28 = (undefined1 *)0x755457;
  FUN_00405300(&local_84,2,puVar1);
  puStack_28 = (undefined1 *)0x755464;
  FUN_00405a00(&local_7c,6);
  puStack_28 = (undefined1 *)0x755472;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x755485;
  FUN_00405f54(local_64 + 0x50,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x755492;
  FUN_00405300(&local_c,2);
  return;
}

