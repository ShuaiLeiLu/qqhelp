// rea decompile_all
// name: FUN_007393b0
// address: 0x7393b0
// body: available
// range: 0x7393b0-0x73956a inclusive
// range: 0x739575-0x7395e0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7393f2 (push 0x7395e1 followed by fs-segment stack chaining); handler 0x7395e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x739400 (push 0x73956b followed by fs-segment stack chaining); handler 0x73956b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007393b0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined4 local_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int *local_74;
  int *local_70;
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
  
  local_78 = 0;
  local_7c = 0;
  local_80 = (int *)0x0;
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_90 = (undefined1 *)0x7393e7;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_007395e1;
  local_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_98;
  puStack_a0 = &LAB_0073956b;
  uStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a4;
  uVar7 = *(int *)(local_8 + 0x5d4) == *(int *)(local_8 + 0x5d8);
  if ((bool)uVar7) {
    *in_FS_OFFSET = uStack_a4;
    puStack_9c = local_64 + 0x60;
    puStack_90 = local_64 + 0x60;
  }
  else {
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    puStack_9c = local_64 + 0x60;
    puStack_90 = local_64 + 0x60;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZAcceptList_00739640,
                 s_http___nc_qzone_qq_com_cgi_bin_c_007395f8);
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0xa2),local_64,&local_c,1);
    FUN_00405b74(&local_68,local_c);
    FUN_005e5b04(local_68,&local_10);
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00739654,&local_6c);
    FUN_00405cb0(local_6c,&DAT_00739664);
    if ((bool)uVar7) {
      iVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_record_0073966c);
      iVar3 = *(int *)(iVar3 + 8);
      if (-1 < iVar3 + -1) {
        iVar6 = 0;
        do {
          uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_record_0073966c);
          FUN_005ecadc(uVar4,iVar6,&local_70);
          uVar5 = (**(code **)(*local_70 + 0x34))(local_70,u_farm_lv_00739680);
          if (extraout_EDX == 0) {
            if (0x31 < uVar5) {
LAB_007394f2:
              uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_record_0073966c);
              FUN_005ecadc(uVar4,iVar6,&local_74);
              uVar4 = (**(code **)(*local_74 + 0x34))(local_74,&DAT_00739694);
              uVar4 = (**(code **)(*local_10 + 0x5c))
                                (local_10,u_record_0073966c,*local_10,uVar4,extraout_EDX_00);
              FUN_005ecadc(uVar4,iVar6,&local_80);
              (**(code **)(*local_80 + 0x4c))(local_80,u_nick_007396a0,&local_7c);
              FUN_00405564(&local_78,local_7c);
              cVar2 = FUN_00739148(local_8,local_78);
              if (cVar2 != '\0') break;
            }
          }
          else if (-1 < extraout_EDX) goto LAB_007394f2;
          iVar6 = iVar6 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    puVar1 = puStack_9c;
    *in_FS_OFFSET = uStack_a4;
    puStack_9c = (undefined1 *)0x73957d;
    FUN_00407300(&local_10,uStack_a4,puVar1);
  }
  puVar1 = puStack_90;
  *in_FS_OFFSET = local_98;
  puStack_90 = &LAB_007395e8;
  puStack_94 = (undefined1 *)0x739592;
  FUN_00407300(&local_80,local_98,puVar1);
  puStack_94 = (undefined1 *)0x73959a;
  FUN_004059e8(&local_7c);
  puStack_94 = (undefined1 *)0x7395a2;
  FUN_004052dc(&local_78);
  puStack_94 = (undefined1 *)0x7395b5;
  FUN_00405f54(&local_74,PTR_DAT_005e53f8,2);
  puStack_94 = (undefined1 *)0x7395c2;
  FUN_00405a00(&local_6c,2);
  puStack_94 = (undefined1 *)0x7395d0;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x7395d8;
  FUN_00407300(&local_10);
  puStack_94 = (undefined1 *)0x7395e0;
  FUN_004052dc(&local_c);
  return;
}

