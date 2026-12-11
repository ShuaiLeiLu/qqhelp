// rea decompile_all
// name: FUN_007098e0
// address: 0x7098e0
// body: available
// range: 0x7098e0-0x709a26 inclusive
// range: 0x709a58-0x709ab3 inclusive
// range: 0x709abe-0x709b0e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709918 (push 0x709b0f followed by fs-segment stack chaining); handler 0x709b0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709926 (push 0x709ab4 followed by fs-segment stack chaining); handler 0x709ab4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007098e0(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined *puVar5;
  undefined4 *puVar6;
  int iStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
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
  local_68 = 0;
  local_6c = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_7c = (undefined1 *)0x70990d;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_00709b0f;
  puStack_84 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_84;
  puStack_8c = &LAB_00709ab4;
  iStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_90;
  puStack_88 = local_5c + 0x58;
  puStack_7c = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SignDay_00709b6c,
               s_http___nc_qzone_qq_com_cgi_bin_c_00709b28);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  puVar6 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xfd),local_5c,puVar6,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  cVar2 = (**(code **)(*local_c + 0x2c))(local_c,u_code_00709b78);
  if (cVar2 != '\0') {
    (**(code **)(*local_c + 0x4c))(local_c,u_month_days_00709bb4,&local_6c,&DAT_00709b88);
    puVar5 = &DAT_00709bd0;
    uVar4 = local_6c;
    FUN_00405c68(&local_68,3);
    FUN_00405564(&local_64,local_68);
    FUN_006d28f8(PTR_DAT_006cc754,local_64,0xff,puVar5,uVar4);
    iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_can_draw_00709bdc);
    if (extraout_EDX == 0) {
      if (iVar3 == 0) goto LAB_00709aaa;
    }
    else if (extraout_EDX < 1) goto LAB_00709aaa;
    uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_month_days_00709bb4);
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
LAB_00709aaa:
  iVar3 = iStack_90;
  *in_FS_OFFSET = (int)puVar6;
  iStack_90 = 0x709ac6;
  FUN_00407300(&local_c,puVar6,iVar3);
  puVar1 = puStack_84;
  *in_FS_OFFSET = (int)puStack_8c;
  puStack_84 = &LAB_00709b16;
  puStack_88 = (undefined1 *)0x709ae0;
  FUN_00405a00(&local_6c,2,puVar1);
  puStack_88 = (undefined1 *)0x709ae8;
  FUN_004052dc(&local_64);
  puStack_88 = (undefined1 *)0x709af0;
  FUN_004059e8(&local_60);
  puStack_88 = (undefined1 *)0x709afe;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x709b06;
  FUN_00407300(&local_c);
  puStack_88 = (undefined1 *)0x709b0e;
  FUN_004052dc(&local_8);
  return;
}

