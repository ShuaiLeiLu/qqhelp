// rea decompile_all
// name: FUN_0074fa64
// address: 0x74fa64
// body: available
// range: 0x74fa64-0x74fc0a inclusive
// range: 0x74fc15-0x74fc68 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74faa2 (push 0x74fc69 followed by fs-segment stack chaining); handler 0x74fc69 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74fab0 (push 0x74fc0b followed by fs-segment stack chaining); handler 0x74fc0b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074fa64(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined2 extraout_var;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_74;
  undefined4 local_70;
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
  
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_84 = (undefined1 *)0x74fa97;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0074fc69;
  puStack_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_8c;
  uVar3 = 1;
  puStack_94 = &LAB_0074fc0b;
  iStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_98;
  puStack_90 = local_5c + 0x58;
  puStack_84 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeYardHome_0074fcc8,
               s_https___nc_qzone_qq_com_cgi_bin__0074fc80);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  puVar4 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x40),local_5c,puVar4,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0074fcdc,&local_64);
  FUN_00405cb0(local_64,&DAT_0074fcec);
  if ((bool)uVar3) {
    uVar1 = (**(code **)(*local_c + 0x34))(local_c,u_npc3_l_0074fcf4);
    *(undefined4 *)(param_1 + 0x6a8) = uVar1;
    uVar1 = (**(code **)(*local_c + 0x34))(local_c,u_npc4_l_0074fd08);
    *(undefined4 *)(param_1 + 0x6ac) = uVar1;
    (**(code **)(*local_c + 0x24))(local_c,u_npclist_0074fd1c,&local_68);
    FUN_0074e04c(param_1,local_68);
    FUN_0074d978(param_1,local_c);
    (**(code **)(*local_c + 0x24))(local_c,u_xiaotanlist_0074fd30,&local_6c);
    FUN_0074dc94(param_1,local_6c);
    (**(code **)(*local_c + 0x24))(local_c,u_roomlist_0074fd4c,&local_70);
    FUN_0074e698(param_1,local_70);
    iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_oncegift_0074fd64);
    if ((extraout_EDX == 0) && (iVar2 == 0)) {
      FUN_007545b4(param_1);
    }
    if (*(char *)(param_1 + 0x680) == '\0') {
      (**(code **)(*local_c + 0x24))(local_c,u_tasklist_0074fd7c,&local_74);
      FUN_0074e9f4(param_1,local_74);
    }
    else {
      FUN_0074fd90(param_1);
    }
    FUN_00752694(param_1);
  }
  iVar2 = iStack_98;
  *in_FS_OFFSET = (int)puVar4;
  iStack_98 = 0x74fc1d;
  FUN_00407300(&local_c,puVar4,iVar2);
  *in_FS_OFFSET = (int)puStack_94;
  puStack_8c = &LAB_0074fc70;
  puStack_90 = (undefined1 *)0x74fc3d;
  FUN_00405f54(&local_74,PTR_DAT_005e53f8,4);
  puStack_90 = (undefined1 *)0x74fc4a;
  FUN_00405a00(&local_64,2);
  puStack_90 = (undefined1 *)0x74fc58;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x74fc60;
  FUN_00407300(&local_c);
  puStack_90 = (undefined1 *)0x74fc68;
  FUN_004052dc(&local_8);
  return;
}

