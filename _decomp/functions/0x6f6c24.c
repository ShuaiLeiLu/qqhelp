// rea decompile_all
// name: FUN_006f6c24
// address: 0x6f6c24
// body: available
// range: 0x6f6c24-0x6f6d5f inclusive
// range: 0x6f6d6a-0x6f6daf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f6c63 (push 0x6f6db0 followed by fs-segment stack chaining); handler 0x6f6db0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f6c71 (push 0x6f6d60 followed by fs-segment stack chaining); handler 0x6f6d60 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f6c24(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  int *piVar5;
  int iStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  int local_44;
  int local_40;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x6f6c4a;
  local_8 = param_3;
  FUN_0040578c(param_3);
  puStack_7c = (undefined1 *)0x6f6c58;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_006f6db0;
  puStack_84 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_84;
  puStack_8c = &LAB_006f6d60;
  iStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_90;
  puStack_88 = local_4c + 0x48;
  puStack_7c = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCPlantWish_006f6e04,
               s_http___nc_qzone_qq_com_cgi_bin_c_006f6dc8);
  local_40 = param_2 >> 0x1f;
  local_44 = param_2;
  FUN_00405374(local_4c,local_8);
  local_5c = *(undefined4 *)(param_1 + 0x20);
  local_58 = *(undefined4 *)(param_1 + 0x24);
  local_54 = *(undefined4 *)(param_1 + 0x28);
  local_50 = *(undefined4 *)(param_1 + 0x2c);
  piVar5 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xd7),local_64,piVar5,1);
  uVar4 = local_c == 0;
  if ((bool)uVar4) {
    *in_FS_OFFSET = (int)piVar5;
  }
  else {
    FUN_00405b74(&local_68,local_c);
    FUN_005e5b04(local_68,&local_10);
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006f6e14,&local_6c);
    FUN_00405cb0(local_6c,&DAT_006f6e24);
    if ((bool)uVar4) {
      *(undefined4 *)(DAT_0078dc08 + 0x174) = 2;
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_006f6e30,0xff);
      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOToSelfWish_006f6e48);
      if (cVar3 == '\0') {
        FUN_006f6634(param_1,1);
      }
    }
    iVar1 = iStack_90;
    *in_FS_OFFSET = (int)piVar5;
    iStack_90 = 0x6f6d72;
    FUN_00407300(&local_10,piVar5,iVar1);
  }
  puVar2 = puStack_84;
  *in_FS_OFFSET = (int)puStack_8c;
  puStack_84 = &LAB_006f6db7;
  puStack_88 = (undefined1 *)0x6f6d8c;
  FUN_00405a00(&local_6c,2,puVar2);
  puStack_88 = (undefined1 *)0x6f6d9a;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x6f6da2;
  FUN_00407300(&local_10);
  puStack_88 = (undefined1 *)0x6f6daf;
  FUN_00405300(&local_c,2);
  return;
}

