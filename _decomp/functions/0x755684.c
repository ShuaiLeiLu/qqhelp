// rea decompile_all
// name: FUN_00755684
// address: 0x755684
// body: available
// range: 0x755684-0x75585d inclusive
// range: 0x755868-0x7558a8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7556b6 (push 0x7558a9 followed by fs-segment stack chaining); handler 0x7558a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7556c4 (push 0x75585e followed by fs-segment stack chaining); handler 0x75585e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00755684(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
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
  puStack_74 = (undefined1 *)0x7556ab;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = &LAB_007558a9;
  puStack_7c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_7c;
  uVar4 = 1;
  puStack_84 = &LAB_0075585e;
  iStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_88;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  puStack_80 = local_5c + 0x58;
  puStack_74 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPXYHome_00755900,
               s_https___nc_qzone_qq_com_cgi_bin__007558c0);
  puVar5 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x89),local_5c,puVar5,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00755910,&local_64);
  FUN_00405cb0(local_64,&DAT_00755920);
  if ((bool)uVar4) {
    iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_rankaward_00755928);
    if ((extraout_EDX == 0) && (iVar2 == 0)) {
      FUN_0075611c(param_1);
    }
    uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_daycount_00755940);
    *(undefined4 *)(param_1 + 0x33c) = uVar3;
    uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_dayaward_00755958);
    *(undefined4 *)(param_1 + 0x344) = uVar3;
    uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_weekscore_00755970);
    *(undefined4 *)(param_1 + 0x348) = uVar3;
    if (0xe < *(int *)(param_1 + 0x33c)) {
      FUN_00755984(param_1,3);
    }
    if (9 < *(int *)(param_1 + 0x33c)) {
      FUN_00755984(param_1,2);
    }
    if (4 < *(int *)(param_1 + 0x33c)) {
      FUN_00755984(param_1,1);
    }
    if (0x63f < *(int *)(param_1 + 0x348)) {
      FUN_00755d54(param_1,5);
    }
    if (0x577 < *(int *)(param_1 + 0x348)) {
      FUN_00755d54(param_1,4);
    }
    if (0x4af < *(int *)(param_1 + 0x348)) {
      FUN_00755d54(param_1,3);
    }
    if (799 < *(int *)(param_1 + 0x348)) {
      FUN_00755d54(param_1,2);
    }
    if (499 < *(int *)(param_1 + 0x348)) {
      FUN_00755d54(param_1,1);
    }
  }
  iVar2 = iStack_88;
  *in_FS_OFFSET = (int)puVar5;
  iStack_88 = 0x755870;
  FUN_00407300(&local_c,puVar5,iVar2);
  puVar1 = puStack_7c;
  *in_FS_OFFSET = (int)puStack_84;
  puStack_7c = &LAB_007558b0;
  puStack_80 = (undefined1 *)0x75588a;
  FUN_00405a00(&local_64,2,puVar1);
  puStack_80 = (undefined1 *)0x755898;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x7558a0;
  FUN_00407300(&local_c);
  puStack_80 = (undefined1 *)0x7558a8;
  FUN_004052dc(&local_8);
  return;
}

