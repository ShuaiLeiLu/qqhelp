// rea decompile_all
// name: FUN_0070155c
// address: 0x70155c
// body: available
// range: 0x70155c-0x701718 inclusive
// range: 0x701723-0x70178b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70159d (push 0x70178c followed by fs-segment stack chaining); handler 0x70178c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7015ab (push 0x701719 followed by fs-segment stack chaining); handler 0x701719 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070155c(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [16];
  undefined4 local_54;
  undefined4 local_50;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  local_74 = 0;
  local_78 = 0;
  local_7c = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  local_10 = (int *)0x0;
  puStack_8c = (undefined1 *)0x701592;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_0070178c;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  puStack_9c = &LAB_00701719;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NCLoginSign_007017a0);
  if (cVar2 != '\0') {
    *in_FS_OFFSET = uStack_a0;
    goto LAB_00701733;
  }
  local_54 = 0;
  local_50 = 0;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BeforeSign_007017fc,
               s_http___nc_qzone_qq_com_cgi_bin_c_007017c0);
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x36),local_64,&local_8,1);
  FUN_00405b74(&local_68,local_8);
  FUN_005e5b04(local_68,&local_c);
  iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_code_0070180c);
  if ((extraout_EDX == 0) && (iVar3 == 1)) {
    iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_timespan_0070181c);
    if (extraout_EDX_00 == 0) {
      if (iVar3 != 0) {
LAB_00701663:
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCComeBack_00701878,
                     s_http___nc_qzone_qq_com_cgi_bin_c_00701838);
        FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x32),local_64,&local_8,1);
        FUN_00405b74(&local_6c,local_8);
        FUN_005e5b04(local_6c,&local_10);
        uVar4 = local_10 == (int *)0x0;
        if (!(bool)uVar4) {
          (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00701888,&local_70);
          FUN_00405cb0(local_70,&DAT_00701898);
          if ((bool)uVar4) {
            (**(code **)(*local_c + 0x4c))(local_c,u_timespan_0070181c,&local_7c,&LAB_007018a0);
            FUN_00405c68(&local_78,3);
            FUN_00405564(&local_74,local_78);
            FUN_006d28f8(PTR_DAT_006cc754,local_74,0xff);
          }
        }
      }
    }
    else if (0 < extraout_EDX_00) goto LAB_00701663;
  }
  puVar1 = puStack_98;
  *in_FS_OFFSET = uStack_a0;
  puStack_98 = (undefined1 *)0x70172b;
  FUN_00407300(&local_c,uStack_a0,puVar1);
  puStack_98 = (undefined1 *)0x701733;
  FUN_00407300(&local_10);
LAB_00701733:
  puVar1 = puStack_8c;
  *in_FS_OFFSET = uStack_94;
  puStack_8c = &LAB_00701793;
  puStack_90 = (undefined1 *)0x70174d;
  FUN_00405a00(&local_7c,2,puVar1);
  puStack_90 = (undefined1 *)0x701755;
  FUN_004052dc(&local_74);
  puStack_90 = (undefined1 *)0x701762;
  FUN_00405a00(&local_70,3);
  puStack_90 = (undefined1 *)0x701770;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x701783;
  FUN_00405f54(&local_10,PTR_DAT_005e53f8,2);
  puStack_90 = (undefined1 *)0x70178b;
  FUN_004052dc(&local_8);
  return;
}

