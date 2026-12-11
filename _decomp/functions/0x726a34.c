// rea decompile_all
// name: FUN_00726a34
// address: 0x726a34
// body: available
// range: 0x726a34-0x726abf inclusive
// range: 0x726b54-0x726d4c inclusive
// range: 0x726d57-0x726da4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x726a72 (push 0x726da5 followed by fs-segment stack chaining); handler 0x726da5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x726a84 (push 0x726d4d followed by fs-segment stack chaining); handler 0x726d4d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00726a34(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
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
  int local_44;
  int local_40;
  int *local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_88 = (undefined1 *)0x726a67;
  local_8 = param_2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_00726da5;
  local_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_90;
  local_9 = 0;
  puStack_98 = &LAB_00726d4d;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = local_8 >> 0x1f;
  local_44 = local_8;
  switch(local_8) {
  default:
    uVar2 = 0;
    break;
  case 2:
    uVar2 = 5000;
    break;
  case 3:
    uVar2 = 8000;
    break;
  case 4:
    uVar2 = 12000;
    break;
  case 5:
    uVar2 = 16000;
    break;
  case 6:
    uVar2 = 20000;
    break;
  case 7:
    uVar2 = 25000;
    break;
  case 8:
    uVar2 = 30000;
    break;
  case 9:
    uVar2 = 35000;
    break;
  case 10:
    uVar2 = 41000;
    break;
  case 0xb:
    uVar2 = 47000;
    break;
  case 0xc:
    uVar2 = 53000;
    break;
  case 0xd:
    uVar2 = 60000;
    break;
  case 0xe:
    uVar2 = 67000;
    break;
  case 0xf:
    uVar2 = 74000;
    break;
  case 0x10:
    uVar2 = 81000;
    break;
  case 0x11:
    uVar2 = 88000;
    break;
  case 0x12:
    uVar2 = 95000;
    break;
  case 0x13:
    uVar2 = 0x19258;
    break;
  case 0x14:
    uVar2 = 0x1b580;
    break;
  case 0x15:
    uVar2 = 0x1dc90;
    break;
  case 0x16:
    uVar2 = 0x20788;
    break;
  case 0x17:
    uVar2 = 0x23668;
    break;
  case 0x18:
    uVar2 = 0x26930;
    break;
  case 0x19:
    uVar2 = 0x29fe0;
    break;
  case 0x1a:
    uVar2 = 0x2da78;
    break;
  case 0x1b:
    uVar2 = 0x318f8;
    break;
  case 0x1c:
    uVar2 = 220000;
    break;
  case 0x1d:
    uVar2 = 0x3a1b0;
    break;
  case 0x1e:
    uVar2 = 0x3ebe8;
    break;
  case 0x1f:
    uVar2 = 0x43a08;
    break;
  case 0x20:
    uVar2 = 0x48c10;
    break;
  case 0x21:
    uVar2 = 320000;
    break;
  case 0x22:
    uVar2 = 0x53bd8;
    break;
  case 0x23:
    uVar2 = 0x59998;
    break;
  case 0x24:
    uVar2 = 0x5fb40;
  }
  uVar3 = *(int *)(param_1 + 0x44) == 0;
  if ((bool)uVar3) {
    uVar3 = uVar2 == *(uint *)(param_1 + 0x40);
    if (uVar2 <= *(uint *)(param_1 + 0x40)) {
LAB_00726c9c:
      puStack_94 = local_64 + 0x60;
      puStack_88 = local_64 + 0x60;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPOpenLand_00726e04,
                   s_http___nc_qzone_qq_com_cgi_bin_m_00726dc0);
      FUN_006ebda4(param_1,CONCAT22(extraout_var,0x75),local_64,&local_10,1);
      FUN_00405b74(&local_68,local_10);
      FUN_005e5b04(local_68,&local_14);
      (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00726e18,&local_6c);
      FUN_00405cb0(local_6c,&DAT_00726e28);
      if ((bool)uVar3) {
        local_9 = 1;
        FUN_0040d0a8(local_8,&local_74);
        FUN_0040d0a8(uVar2,&local_78);
        FUN_0040565c(&local_70,4);
        FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
      }
      puVar1 = puStack_94;
      *in_FS_OFFSET = uStack_9c;
      puStack_94 = (undefined1 *)0x726d5f;
      FUN_00407300(&local_14,uStack_9c,puVar1);
      goto LAB_00726d5f;
    }
  }
  else if (-1 < *(int *)(param_1 + 0x44)) goto LAB_00726c9c;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = local_64 + 0x60;
  puStack_88 = local_64 + 0x60;
LAB_00726d5f:
  puVar1 = puStack_88;
  *in_FS_OFFSET = local_90;
  puStack_88 = &LAB_00726dac;
  puStack_8c = (undefined1 *)0x726d79;
  FUN_00405300(&local_78,3,puVar1);
  puStack_8c = (undefined1 *)0x726d86;
  FUN_00405a00(&local_6c,2);
  puStack_8c = (undefined1 *)0x726d94;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x726d9c;
  FUN_00407300(&local_14);
  puStack_8c = (undefined1 *)0x726da4;
  FUN_004052dc(&local_10);
  return;
}

