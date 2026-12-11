// rea decompile_all
// name: FUN_006b9e8c
// address: 0x6b9e8c
// body: available
// range: 0x6b9e8c-0x6b9fd0 inclusive
// range: 0x6ba002-0x6ba05d inclusive
// range: 0x6ba068-0x6ba0b8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b9ec4 (push 0x6ba0b9 followed by fs-segment stack chaining); handler 0x6ba0b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b9ed2 (push 0x6ba05e followed by fs-segment stack chaining); handler 0x6ba05e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b9e8c(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined *puVar5;
  undefined4 *puVar6;
  int iStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44 [8];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  int *local_c;
  undefined4 local_8;
  
  local_4c = 0;
  local_50 = 0;
  local_54 = 0;
  local_48 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_64 = (undefined1 *)0x6b9eb9;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_68 = &LAB_006ba0b9;
  puStack_6c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_6c;
  puStack_74 = &LAB_006ba05e;
  iStack_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_78;
  puStack_70 = local_44 + 0x40;
  puStack_64 = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SignDayMC_006ba120,
               s_http___nc_qzone_qq_com_cgi_bin_c_006ba0d0);
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  puVar6 = &local_8;
  FUN_0069a0c4(param_1,0x20,local_44,puVar6,1);
  FUN_00405b74(&local_48,local_8);
  FUN_005e5b04(local_48,&local_c);
  cVar2 = (**(code **)(*local_c + 0x2c))(local_c,u_code_006ba130);
  if (cVar2 != '\0') {
    (**(code **)(*local_c + 0x4c))(local_c,u_month_days_006ba16c,&local_54,&DAT_006ba140);
    puVar5 = &DAT_006ba188;
    uVar4 = local_54;
    FUN_00405c68(&local_50,3);
    FUN_00405564(&local_4c,local_50);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_4c,0xff,puVar5,uVar4);
    iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_can_draw_006ba194);
    if (extraout_EDX == 0) {
      if (iVar3 == 0) goto LAB_006ba054;
    }
    else if (extraout_EDX < 1) goto LAB_006ba054;
    uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_month_days_006ba16c);
    switch(uVar4) {
    default:
      FUN_006ba1a8(param_1,6);
      break;
    case 2:
    case 3:
      FUN_006ba1a8(param_1,1);
      break;
    case 4:
    case 5:
    case 6:
      FUN_006ba1a8(param_1,2);
      break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
      FUN_006ba1a8(param_1,3);
      break;
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
      FUN_006ba1a8(param_1,4);
      break;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
      FUN_006ba1a8(param_1,5);
    }
  }
LAB_006ba054:
  iVar3 = iStack_78;
  *in_FS_OFFSET = (int)puVar6;
  iStack_78 = 0x6ba070;
  FUN_00407300(&local_c,puVar6,iVar3);
  puVar1 = puStack_6c;
  *in_FS_OFFSET = (int)puStack_74;
  puStack_6c = &LAB_006ba0c0;
  puStack_70 = (undefined1 *)0x6ba08a;
  FUN_00405a00(&local_54,2,puVar1);
  puStack_70 = (undefined1 *)0x6ba092;
  FUN_004052dc(&local_4c);
  puStack_70 = (undefined1 *)0x6ba09a;
  FUN_004059e8(&local_48);
  puStack_70 = (undefined1 *)0x6ba0a8;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_70 = (undefined1 *)0x6ba0b0;
  FUN_00407300(&local_c);
  puStack_70 = (undefined1 *)0x6ba0b8;
  FUN_004052dc(&local_8);
  return;
}

