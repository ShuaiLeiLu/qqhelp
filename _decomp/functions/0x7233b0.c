// rea decompile_all
// name: FUN_007233b0
// address: 0x7233b0
// body: available
// range: 0x7233b0-0x72355c inclusive
// range: 0x723567-0x7235ba inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7233f1 (push 0x7235bb followed by fs-segment stack chaining); handler 0x7235bb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72340b (push 0x72355d followed by fs-segment stack chaining); handler 0x72355d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007233b0(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar4;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 *puVar6;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [80];
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_8c = (undefined1 *)0x7233e6;
  local_8 = param_2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_007235bb;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  local_c = 0;
  *local_8 = 0;
  uVar5 = 1;
  puStack_9c = &LAB_0072355d;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMussleTool_00723618,
               s_http___nc_qzone_qq_com_cgi_bin_c_007235d4);
  puVar6 = &local_10;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x13),local_64,puVar6,1);
  FUN_00405b74(&local_68,local_10);
  FUN_005e5b04(local_68,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_0072362c,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0072363c);
  if ((bool)uVar5) {
    iVar1 = (**(code **)(*local_14 + 0x5c))(local_14,u_virtualtool_00723644);
    iVar1 = *(int *)(iVar1 + 8);
    if (-1 < iVar1 + -1) {
      iVar4 = 0;
      do {
        uVar2 = (**(code **)(*local_14 + 0x5c))(local_14,u_virtualtool_00723644);
        FUN_005ecadc(uVar2,iVar4,&local_70);
        iVar3 = (**(code **)(*local_70 + 0x34))(local_70,&DAT_00723660);
        if (iVar3 - 0x11dU < 4) {
          uVar2 = (**(code **)(*local_14 + 0x5c))(local_14,u_virtualtool_00723644);
          FUN_005ecadc(uVar2,iVar4,&local_74);
          iVar3 = (**(code **)(*local_74 + 0x34))(local_74,&DAT_0072366c);
          if (extraout_EDX == 0) {
            if (iVar3 != 0) {
LAB_007234f1:
              uVar2 = (**(code **)(*local_14 + 0x5c))(local_14,u_virtualtool_00723644);
              FUN_005ecadc(uVar2,iVar4,&local_78);
              local_c = (**(code **)(*local_78 + 0x34))(local_78,&DAT_0072366c);
              uVar2 = (**(code **)(*local_14 + 0x5c))(local_14,u_virtualtool_00723644);
              FUN_005ecadc(uVar2,iVar4,&local_7c);
              uVar2 = (**(code **)(*local_7c + 0x34))(local_7c,&DAT_00723660);
              *local_8 = uVar2;
              *in_FS_OFFSET = (int)puVar6;
              goto LAB_0072356f;
            }
          }
          else if (0 < extraout_EDX) goto LAB_007234f1;
        }
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  iVar1 = iStack_a0;
  *in_FS_OFFSET = (int)puVar6;
  iStack_a0 = 0x72356f;
  FUN_00407300(&local_14,puVar6,iVar1);
LAB_0072356f:
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_007235c2;
  puStack_98 = (undefined1 *)0x72358f;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,4);
  puStack_98 = (undefined1 *)0x72359c;
  FUN_00405a00(&local_6c,2);
  puStack_98 = (undefined1 *)0x7235aa;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x7235b2;
  FUN_00407300(&local_14);
  puStack_98 = (undefined1 *)0x7235ba;
  FUN_004052dc(&local_10);
  return;
}

