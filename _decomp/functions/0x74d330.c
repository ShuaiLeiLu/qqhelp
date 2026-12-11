// rea decompile_all
// name: FUN_0074d330
// address: 0x74d330
// body: available
// range: 0x74d330-0x74d6da inclusive
// range: 0x74d6e5-0x74d7e8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74d366 (push 0x74d7e9 followed by fs-segment stack chaining); handler 0x74d7e9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74d378 (push 0x74d6db followed by fs-segment stack chaining); handler 0x74d6db lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0074d3bb) */
/* WARNING: Removing unreachable block (ram,0x0074d4ea) */
/* WARNING: Removing unreachable block (ram,0x0074d56b) */
/* WARNING: Removing unreachable block (ram,0x0074d576) */
/* WARNING: Removing unreachable block (ram,0x0074d5c3) */
/* WARNING: Removing unreachable block (ram,0x0074d5c6) */
/* WARNING: Removing unreachable block (ram,0x0074d5ca) */
/* WARNING: Removing unreachable block (ram,0x0074d649) */
/* WARNING: Removing unreachable block (ram,0x0074d655) */

void FUN_0074d330(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined1 local_d8 [4];
  undefined1 local_d4 [4];
  undefined1 local_d0 [4];
  undefined1 local_cc [4];
  undefined1 local_c8 [4];
  undefined1 local_c4 [20];
  undefined1 local_b0 [4];
  undefined1 local_ac [4];
  undefined1 local_a8 [4];
  undefined4 local_a4;
  undefined4 local_a0;
  int *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  int *local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined1 local_7c [8];
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int local_5c;
  int local_58;
  undefined4 local_50;
  undefined *puStack_48;
  undefined *puStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar2 = 0x1a;
  do {
    uStack_c = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  LOCK();
  UNLOCK();
  local_20 = (undefined1 *)0x74d35b;
  local_8 = param_2;
  FUN_00405e38(local_7c,PTR_DAT_006cc4e0);
  local_24 = (int *)&LAB_0074d7e9;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  uStack_c = uStack_c & 0xffffff;
  puStack_30 = &LAB_0074d6db;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x74d391;
  local_2c = local_7c + 0x78;
  local_20 = local_7c + 0x78;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeTaskCommit_0074d850,
               s_https___nc_qzone_qq_com_cgi_bin__0074d808);
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_58 = local_8 >> 0x1f;
  local_5c = local_8;
  uVar3 = 1;
  uStack_38 = 1;
  puStack_3c = &local_10;
  puStack_40 = (undefined *)0x74d3d8;
  FUN_006ebda4(param_1,CONCAT22((short)(local_8 >> 0x1f),0x3f),local_7c);
  puStack_40 = (undefined *)0x74d3e3;
  FUN_00405b74(&local_80,local_10);
  puStack_40 = (undefined *)0x74d3ee;
  FUN_005e5b04(local_80,&local_24);
  puStack_40 = (undefined *)0x74d3fe;
  (**(code **)(*local_24 + 0x4c))(local_24,u_ecode_0074d868,&local_84);
  puStack_40 = (undefined *)0x74d40b;
  FUN_00405cb0(local_84,&DAT_0074d878);
  if ((bool)uVar3) {
    puStack_40 = (undefined *)0x74d41f;
    FUN_0040d0a8(local_8,&local_94);
    puStack_40 = (undefined *)0x74d430;
    FUN_00405b74(&local_90,local_94);
    puStack_40 = (undefined *)0x74d447;
    (**(code **)(**(int **)(param_1 + 0x690) + 0x24))(*(int **)(param_1 + 0x690),local_90,&local_8c)
    ;
    puStack_40 = (undefined *)0x74d45d;
    (**(code **)(*local_8c + 0x4c))(local_8c,u_name_0074d880,&local_88);
    puStack_40 = (undefined *)0x74d46b;
    FUN_00405564(local_7c + 0x68,local_88);
    puStack_40 = (undefined *)0x74d479;
    FUN_0040d0a8(local_8,&local_a4);
    puStack_40 = (undefined *)0x74d48a;
    FUN_00405b74(&local_a0,local_a4);
    puStack_40 = (undefined *)0x74d4a1;
    (**(code **)(**(int **)(param_1 + 0x690) + 0x24))(*(int **)(param_1 + 0x690),local_a0,&local_9c)
    ;
    puStack_40 = (undefined *)0x74d4b7;
    (**(code **)(*local_9c + 0x4c))(local_9c,u_rewardstr_0074d890,&local_98);
    puStack_40 = (undefined *)0x74d4c5;
    FUN_00405564(local_7c + 100,local_98);
    puStack_40 = &DAT_0074d8ac;
    puStack_48 = &DAT_0074d8cc;
    local_50 = 0x74d4e2;
    FUN_0040565c(local_7c + 0x60,4);
    puStack_40 = (undefined *)0x74d6cd;
    FUN_006d28f8(PTR_DAT_006cc754,unaff_EDI,0xff);
    uStack_c = CONCAT13(1,(undefined3)uStack_c);
  }
  iVar2 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x74d6ed;
  FUN_00407300(&local_24,puStack_3c,iVar2);
  puVar1 = local_28;
  *in_FS_OFFSET = (int)puStack_30;
  local_28 = &LAB_0074d7f3;
  local_2c = (undefined1 *)0x74d705;
  FUN_00407300(local_d8,puStack_30,puVar1);
  local_2c = (undefined1 *)0x74d710;
  FUN_004059e8(local_d4);
  local_2c = (undefined1 *)0x74d71b;
  FUN_00407300(local_d0);
  local_2c = (undefined1 *)0x74d726;
  FUN_004052dc(local_cc);
  local_2c = (undefined1 *)0x74d731;
  FUN_004059e8(local_c8);
  local_2c = (undefined1 *)0x74d747;
  FUN_00405f54(local_c4,PTR_DAT_005e53f8,5);
  local_2c = (undefined1 *)0x74d752;
  FUN_004052dc(local_b0);
  local_2c = (undefined1 *)0x74d75d;
  FUN_004059e8(local_ac);
  local_2c = (undefined1 *)0x74d768;
  FUN_00407300(local_a8);
  local_2c = (undefined1 *)0x74d773;
  FUN_004052dc(&local_a4);
  local_2c = (undefined1 *)0x74d77e;
  FUN_004059e8(&local_a0);
  local_2c = (undefined1 *)0x74d789;
  FUN_00407300(&local_9c);
  local_2c = (undefined1 *)0x74d794;
  FUN_004059e8(&local_98);
  local_2c = (undefined1 *)0x74d79f;
  FUN_004052dc(&local_94);
  local_2c = (undefined1 *)0x74d7aa;
  FUN_004059e8(&local_90);
  local_2c = (undefined1 *)0x74d7b5;
  FUN_00407300(&local_8c);
  local_2c = (undefined1 *)0x74d7c5;
  FUN_00405a00(&local_88,3);
  local_2c = (undefined1 *)0x74d7d3;
  FUN_00405f08(local_7c,PTR_DAT_006cc4e0);
  local_2c = (undefined1 *)0x74d7db;
  FUN_00407300(&local_24);
  local_2c = (undefined1 *)0x74d7e8;
  FUN_00405300(&local_20,5);
  return;
}

