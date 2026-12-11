// rea decompile_all
// name: FUN_007095d4
// address: 0x7095d4
// body: available
// range: 0x7095d4-0x709718 inclusive
// range: 0x70974a-0x7097a5 inclusive
// range: 0x7097b0-0x7097f0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709606 (push 0x7097f1 followed by fs-segment stack chaining); handler 0x7097f1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709614 (push 0x7097a6 followed by fs-segment stack chaining); handler 0x7097a6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007095d4(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int *local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_74 = (undefined1 *)0x7095fb;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = &LAB_007097f1;
  uStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_7c;
  puStack_84 = &LAB_007097a6;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_80 = local_5c + 0x58;
  puStack_74 = local_5c + 0x58;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NCLoginSign_00709804);
  if (cVar2 != '\0') {
    *in_FS_OFFSET = uStack_88;
    goto LAB_007097b8;
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SignHome_00709868,
               s_http___nc_qzone_qq_com_cgi_bin_c_00709824);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xfc),local_5c,&local_8,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  cVar2 = (**(code **)(*local_c + 0x2c))(local_c,u_code_00709878);
  uVar5 = cVar2 == '\0';
  if (!(bool)uVar5) {
    (**(code **)(*local_c + 0x4c))(local_c,u_today_signin_00709888,&local_64);
    FUN_00405cb0(local_64,&DAT_007098a8);
    if ((bool)uVar5) {
      FUN_007098e0(param_1);
    }
    iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_can_draw_007098b0);
    if (extraout_EDX == 0) {
      if (iVar3 != 0) {
LAB_007096f6:
        uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_month_days_007098c8);
        switch(uVar4) {
        default:
          FUN_00709bf0(param_1,6);
          break;
        case 2:
        case 3:
          FUN_00709bf0(param_1,1);
          break;
        case 4:
        case 5:
        case 6:
          FUN_00709bf0(param_1,2);
          break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
          FUN_00709bf0(param_1,3);
          break;
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
          FUN_00709bf0(param_1,4);
          break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
          FUN_00709bf0(param_1,5);
        }
      }
    }
    else if (0 < extraout_EDX) goto LAB_007096f6;
  }
  puVar1 = puStack_80;
  *in_FS_OFFSET = uStack_88;
  puStack_80 = (undefined1 *)0x7097b8;
  FUN_00407300(&local_c,uStack_88,puVar1);
LAB_007097b8:
  puVar1 = puStack_74;
  *in_FS_OFFSET = uStack_7c;
  puStack_74 = &LAB_007097f8;
  puStack_78 = (undefined1 *)0x7097d2;
  FUN_00405a00(&local_64,2,puVar1);
  puStack_78 = (undefined1 *)0x7097e0;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = (undefined1 *)0x7097e8;
  FUN_00407300(&local_c);
  puStack_78 = (undefined1 *)0x7097f0;
  FUN_004052dc(&local_8);
  return;
}

