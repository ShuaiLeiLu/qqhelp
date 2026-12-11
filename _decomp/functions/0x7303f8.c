// rea decompile_all
// name: FUN_007303f8
// address: 0x7303f8
// body: available
// range: 0x7303f8-0x730455 inclusive
// range: 0x730505-0x73094e inclusive
// range: 0x730a4b-0x730dd6 inclusive
// range: 0x730de1-0x730e75 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x730429 (push 0x730e76 followed by fs-segment stack chaining); handler 0x730e76 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73043b (push 0x730dd7 followed by fs-segment stack chaining); handler 0x730dd7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007303f8(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined2 extraout_var;
  int extraout_EDX;
  undefined4 *unaff_EBX;
  int iVar7;
  int *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined1 uVar9;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  int *local_8c;
  undefined4 local_88;
  int *local_84;
  undefined4 *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 uStack_50;
  undefined4 *local_4c;
  undefined *local_48;
  int iStack_44;
  undefined *puStack_40;
  undefined4 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_10 = 0x13;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  uStack_20 = (undefined1 *)0x73041e;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00730e76;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_9 = 0;
  local_30 = &LAB_00730dd7;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  switch(param_2) {
  default:
    *in_FS_OFFSET = uStack_34;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    goto LAB_00730de9;
  case 1:
  case 2:
  case 3:
  case 4:
    puStack_38 = (undefined1 *)0x730519;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_BJ_00730e90);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 5:
  case 6:
  case 7:
  case 8:
    puStack_38 = (undefined1 *)0x730542;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_SB_00730eb0);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 9:
  case 10:
  case 0xb:
  case 0xc:
    puStack_38 = (undefined1 *)0x73056b;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_XX_00730ed0);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    puStack_38 = (undefined1 *)0x730594;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_FY_00730ef0);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x11:
  case 0x12:
    puStack_38 = (undefined1 *)0x7305bd;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GBJ_00730f10);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x13:
  case 0x14:
    puStack_38 = (undefined1 *)0x7305e6;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GSB_00730f34);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x15:
  case 0x16:
    puStack_38 = (undefined1 *)0x73060f;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GXX_00730f58);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x17:
  case 0x18:
    puStack_38 = (undefined1 *)0x730638;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GFY_00730f7c);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
    puStack_38 = (undefined1 *)0x730661;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_White_00730fa0);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
    puStack_38 = (undefined1 *)0x73068a;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_Red_00730fc8);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x21:
  case 0x22:
  case 0x23:
    puStack_38 = (undefined1 *)0x7306b3;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_Yellow_00730fec);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x24:
  case 0x25:
    puStack_38 = (undefined1 *)0x7306dc;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_ZTL_00731014);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x26:
  case 0x27:
    puStack_38 = (undefined1 *)0x730705;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GTL_00731038);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x28:
  case 0x29:
    puStack_38 = (undefined1 *)0x73072e;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_ZJY_0073105c);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x2a:
  case 0x2b:
    puStack_38 = (undefined1 *)0x730757;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GJY_00731080);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x2c:
  case 0x2d:
    puStack_38 = (undefined1 *)0x730780;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_ZXL_007310a4);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x2e:
  case 0x31:
  case 0x34:
  case 0x35:
    *in_FS_OFFSET = uStack_34;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    goto LAB_00730de9;
  case 0x2f:
  case 0x30:
    puStack_38 = (undefined1 *)0x7307a9;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_3Colors_007310c8);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x32:
    puStack_38 = (undefined1 *)0x7307d2;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_7Colors_007310f4);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x33:
  case 0x37:
  case 0x3b:
    puStack_38 = (undefined1 *)0x7307fb;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_XXS_00731120);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x36:
    puStack_38 = (undefined1 *)0x7308d5;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_PTWCD_007311e4);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x38:
    puStack_38 = (undefined1 *)0x730824;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_JLZSCJ_00731144);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x39:
    puStack_38 = (undefined1 *)0x73084d;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_JLZSHJ_0073116c);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x3a:
    puStack_38 = (undefined1 *)0x7308fa;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_GJWCD_0073120c);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x3c:
    puStack_38 = (undefined1 *)0x730876;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_JLZSJZ_00731194);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x3d:
    puStack_38 = (undefined1 *)0x73089f;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_JLZSSP_007311bc);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
    break;
  case 0x3e:
    puStack_38 = (undefined1 *)0x73091f;
    puStack_2c = local_6c + 0x68;
    uStack_20 = local_6c + 0x68;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPExchange_TJWCD_00731234);
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_00730de9;
    }
  }
  switch(param_2) {
  default:
    iVar4 = 0x7fffffff;
    break;
  case 1:
  case 5:
  case 9:
  case 0xd:
    iVar4 = 0x32;
    break;
  case 2:
  case 6:
  case 10:
  case 0xe:
    iVar4 = 100;
    break;
  case 3:
  case 7:
  case 0xb:
  case 0xf:
    iVar4 = 0x96;
    break;
  case 4:
  case 8:
  case 0xc:
  case 0x10:
    iVar4 = 0xfa;
    break;
  case 0x11:
  case 0x13:
  case 0x15:
  case 0x17:
    iVar4 = 200;
    break;
  case 0x12:
  case 0x14:
  case 0x16:
  case 0x18:
    iVar4 = 400;
    break;
  case 0x19:
    iVar4 = 100;
    break;
  case 0x1a:
    iVar4 = 200;
    break;
  case 0x1b:
    iVar4 = 400;
    break;
  case 0x1c:
    iVar4 = 1000;
    break;
  case 0x1d:
    iVar4 = 0x32;
    break;
  case 0x1e:
    iVar4 = 100;
    break;
  case 0x1f:
    iVar4 = 200;
    break;
  case 0x20:
    iVar4 = 500;
    break;
  case 0x21:
    iVar4 = 200;
    break;
  case 0x22:
    iVar4 = 400;
    break;
  case 0x23:
    iVar4 = 800;
    break;
  case 0x24:
  case 0x28:
    iVar4 = 400;
    break;
  case 0x25:
  case 0x29:
    iVar4 = 1000;
    break;
  case 0x26:
  case 0x2a:
    iVar4 = 800;
    break;
  case 0x27:
  case 0x2b:
    iVar4 = 2000;
    break;
  case 0x2c:
    iVar4 = 500;
    break;
  case 0x2d:
    iVar4 = 0x5dc;
    break;
  case 0x2e:
    iVar4 = 24000;
    break;
  case 0x2f:
    iVar4 = 0x4b0;
    break;
  case 0x30:
    iVar4 = 0x708;
    break;
  case 0x31:
    iVar4 = 20000;
    break;
  case 0x32:
    iVar4 = 0x4b0;
    break;
  case 0x33:
    iVar4 = 2000;
    break;
  case 0x34:
    iVar4 = 20000;
    break;
  case 0x35:
    iVar4 = 24000;
    break;
  case 0x36:
    iVar4 = 4000;
    break;
  case 0x37:
    iVar4 = 6000;
    break;
  case 0x38:
    iVar4 = 48000;
    break;
  case 0x39:
    iVar4 = 40000;
    break;
  case 0x3a:
    iVar4 = 16000;
    break;
  case 0x3b:
    iVar4 = 10000;
    break;
  case 0x3c:
    iVar4 = 40000;
    break;
  case 0x3d:
    iVar4 = 48000;
    break;
  case 0x3e:
    iVar4 = 60000;
  }
  uVar9 = iVar4 == *(int *)(local_8 + 0x318);
  if (*(int *)(local_8 + 0x318) < iVar4) {
    *in_FS_OFFSET = uStack_34;
  }
  else {
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_48 = (undefined *)(param_2 >> 0x1f);
    puStack_38 = (undefined1 *)0x730bfd;
    local_4c = (undefined4 *)param_2;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKExchange_007312a4,
                 s_http___nc_qzone_qq_com_cgi_bin_m_00731260);
    puStack_38 = (undefined1 *)0x1;
    puStack_3c = &local_10;
    puStack_40 = (undefined *)0x730c12;
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0x7d),local_6c);
    puStack_40 = (undefined *)0x730c1d;
    FUN_00405b74(&local_70,local_10);
    puStack_40 = (undefined *)0x730c28;
    FUN_005e5b04(local_70,local_6c + 0x54);
    puStack_40 = (undefined *)0x730c38;
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_007312b8,&local_74);
    puStack_38 = (undefined1 *)0x730c45;
    FUN_00405cb0(local_74,&DAT_007312c8);
    if ((bool)uVar9) {
      local_9 = 1;
      puStack_38 = (undefined1 *)0x730c5c;
      iVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_007312d0);
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        iVar7 = 0;
        do {
          puStack_38 = (undefined1 *)0x730c76;
          FUN_00405b74(&local_7c,unaff_EBX);
          puStack_38 = (undefined1 *)local_7c;
          puStack_3c = (undefined4 *)0x730c86;
          uVar5 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_007312d0);
          puStack_3c = (undefined4 *)0x730c90;
          FUN_005ecadc(uVar5,iVar7,&local_84);
          puStack_3c = (undefined4 *)0x730ca0;
          (**(code **)(*local_84 + 0x4c))(local_84,u_name_007312dc,&local_80);
          puStack_3c = local_80;
          puStack_40 = &DAT_007312ec;
          iStack_44 = 0x730cb5;
          uVar5 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_007312d0);
          iStack_44 = 0x730cc2;
          FUN_005ecadc(uVar5,iVar7,&local_8c);
          iStack_44 = 0x730cd8;
          (**(code **)(*local_8c + 0x4c))(local_8c,&DAT_007312f4,&local_88);
          iStack_44 = local_88;
          local_48 = &DAT_00731300;
          local_4c = (undefined4 *)0x730cf0;
          FUN_00405c68(&local_78,5);
          puStack_38 = (undefined1 *)0x730cfb;
          FUN_00405564(local_6c + 0x58,local_78);
          iVar7 = iVar7 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      puStack_38 = &LAB_0073130c;
      puStack_40 = &DAT_0073132c;
      local_48 = *(undefined **)(local_8 + 0x318);
      iStack_44 = (int)local_48 >> 0x1f;
      local_4c = (undefined4 *)0x730d29;
      puStack_3c = unaff_EBX;
      uVar6 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_vt853_0073133c);
      bVar8 = local_48 < uVar6;
      local_48 = (undefined *)((int)local_48 - uVar6);
      iStack_44 = (iStack_44 - extraout_EDX) - (uint)bVar8;
      local_4c = (undefined4 *)0x730d3f;
      FUN_0040d194(&local_9c);
      iStack_44 = local_9c;
      local_48 = &LAB_00731350;
      local_4c = (undefined4 *)0x730d5a;
      FUN_0040565c(&local_98,5);
      local_4c = (undefined4 *)0x730d6b;
      FUN_00405b74(&local_94,local_98);
      local_4c = &local_94;
      uStack_50 = 0x730d85;
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_vt853_0073133c,&local_a0);
      puVar1 = local_4c;
      local_4c = (undefined4 *)0x730d91;
      FUN_00405ba0(puVar1,local_a0);
      local_4c = (undefined4 *)0x730da2;
      FUN_00405564(&local_90,local_94);
      local_4c = (undefined4 *)0x730db7;
      FUN_006d28f8(PTR_DAT_006cc754,local_90,0xff);
      local_4c = (undefined4 *)0x730dc4;
      uVar5 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_vt853_0073133c);
      *(undefined4 *)(local_8 + 0x318) = uVar5;
    }
    puVar2 = puStack_2c;
    *in_FS_OFFSET = uStack_34;
    puStack_2c = (undefined1 *)0x730de9;
    FUN_00407300(local_6c + 0x54,uStack_34,puVar2);
  }
LAB_00730de9:
  puVar2 = uStack_20;
  *in_FS_OFFSET = uStack_28;
  uStack_20 = &LAB_00730e80;
  puStack_24 = (undefined1 *)0x730e01;
  FUN_004059e8(&local_a0,uStack_28,puVar2);
  puStack_24 = (undefined1 *)0x730e11;
  FUN_00405300(&local_9c,2);
  puStack_24 = (undefined1 *)0x730e1c;
  FUN_004059e8(&local_94);
  puStack_24 = (undefined1 *)0x730e27;
  FUN_004052dc(&local_90);
  puStack_24 = (undefined1 *)0x730e32;
  FUN_00407300(&local_8c);
  puStack_24 = (undefined1 *)0x730e3d;
  FUN_004059e8(&local_88);
  puStack_24 = (undefined1 *)0x730e45;
  FUN_00407300(&local_84);
  puStack_24 = (undefined1 *)0x730e52;
  FUN_00405a00(&local_80,5);
  puStack_24 = (undefined1 *)0x730e60;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = (undefined1 *)0x730e68;
  FUN_00407300(local_6c + 0x54);
  puStack_24 = (undefined1 *)0x730e75;
  FUN_00405300(local_6c + 0x58,2);
  return;
}

