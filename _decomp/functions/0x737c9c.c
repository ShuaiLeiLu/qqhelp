// rea decompile_all
// name: FUN_00737c9c
// address: 0x737c9c
// body: available
// range: 0x737c9c-0x737e37 inclusive
// range: 0x737e42-0x737e95 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x737cdb (push 0x737e96 followed by fs-segment stack chaining); handler 0x737e96 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x737ce9 (push 0x737e38 followed by fs-segment stack chaining); handler 0x737e38 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00737c9c(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 *puVar7;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int *local_7c;
  int *local_78;
  int *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_70 = 0;
  local_74 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_8c = (undefined1 *)0x737cd0;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00737e96;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  uVar6 = 1;
  puStack_9c = &LAB_00737e38;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZTaskList_00737efc,
               s_http___nc_qzone_qq_com_cgi_bin_c_00737eac);
  puVar7 = &local_c;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x99),local_64,puVar7,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00737f10,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00737f20);
  if ((bool)uVar6) {
    iVar1 = (**(code **)(*local_10 + 0x5c))(local_10,u_task_00737f28);
    iVar1 = *(int *)(iVar1 + 8);
    if (-1 < iVar1 + -1) {
      iVar5 = 0;
      uVar6 = true;
      do {
        uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_task_00737f28);
        FUN_005ecadc(uVar2,iVar5,&local_74);
        (**(code **)(*local_74 + 0x4c))(local_74,&DAT_00737f38,&local_70);
        FUN_00405cb0(local_70,&DAT_00737f20);
        if ((bool)uVar6) {
          uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_task_00737f28);
          FUN_005ecadc(uVar2,iVar5,&local_78);
          uVar3 = (**(code **)(*local_78 + 0x34))(local_78,u_needNum_00737f44);
          uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_task_00737f28);
          FUN_005ecadc(uVar2,iVar5,&local_7c);
          uVar4 = (**(code **)(*local_7c + 0x34))(local_7c,u_compeleted_num_00737f58);
          if (extraout_EDX_00 == extraout_EDX) {
            if (uVar3 <= uVar4) {
LAB_00737e1b:
              FUN_00737a70(local_8,iVar5 + 1);
            }
          }
          else if (extraout_EDX <= extraout_EDX_00) goto LAB_00737e1b;
        }
        iVar5 = iVar5 + 1;
        iVar1 = iVar1 + -1;
        uVar6 = iVar1 == 0;
      } while (!(bool)uVar6);
    }
  }
  iVar1 = iStack_a0;
  *in_FS_OFFSET = (int)puVar7;
  iStack_a0 = 0x737e4a;
  FUN_00407300(&local_10,puVar7,iVar1);
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_00737e9d;
  puStack_98 = (undefined1 *)0x737e6a;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,3);
  puStack_98 = (undefined1 *)0x737e77;
  FUN_00405a00(&local_70,3);
  puStack_98 = (undefined1 *)0x737e85;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x737e8d;
  FUN_00407300(&local_10);
  puStack_98 = (undefined1 *)0x737e95;
  FUN_004052dc(&local_c);
  return;
}

