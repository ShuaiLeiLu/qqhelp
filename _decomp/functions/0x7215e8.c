// rea decompile_all
// name: FUN_007215e8
// address: 0x7215e8
// body: available
// range: 0x7215e8-0x7217fa inclusive
// range: 0x721805-0x721845 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72161e (push 0x721846 followed by fs-segment stack chaining); handler 0x721846 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72162c (push 0x7217fb followed by fs-segment stack chaining); handler 0x7217fb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007215e8(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_44;
  undefined4 local_40;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_80 = (undefined1 *)0x721613;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_00721846;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_90 = &LAB_007217fb;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  puStack_8c = local_64 + 0x60;
  puStack_80 = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OpenBlackGoldLand_00721858);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_94;
  }
  else {
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenBlackGoldLand_007218c8,
                 s_http___farm_qzone_qq_com_cgi_bin_00721884);
    iVar5 = 0;
    if ((int)DAT_0078dc08[0x19] < 0x28) {
      *in_FS_OFFSET = uStack_94;
    }
    else {
      iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
      if (-1 < iVar3 + -1) {
        iVar4 = 0;
        do {
          if (0x1f < *(int *)(DAT_0078dc08[0x28] + 0x14 + iVar4 * 0x68)) {
            iVar5 = iVar5 + 1;
          }
          iVar4 = iVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
      if (iVar5 == iVar3) {
        *in_FS_OFFSET = uStack_94;
      }
      else {
        iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
        if (-1 < iVar3 + -1) {
          iVar4 = 0;
          do {
            if (*(int *)(DAT_0078dc08[0x28] + 0x14 + iVar4 * 0x68) == 0x10) {
              iVar5 = iVar5 + 1;
            }
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        uVar6 = iVar5 == 0;
        if ((bool)uVar6) {
          *in_FS_OFFSET = uStack_94;
        }
        else {
          local_44 = 0;
          local_40 = 0;
          local_5c = 0;
          local_58 = 0;
          local_54 = 0;
          local_50 = 0;
          FUN_006ebda4(local_8,0x106,local_64,&local_c,1);
          FUN_00405b74(&local_68,local_c);
          FUN_005e5b04(local_68,&local_10);
          (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007218e0,&local_6c);
          FUN_00405cb0(local_6c,&DAT_007218f0);
          if ((bool)uVar6) {
            local_44 = 1;
            local_40 = 0;
            FUN_006ebda4(local_8,CONCAT22(extraout_var,0x106),local_64,&local_c,1);
            FUN_00405b74(&local_70,local_c);
            FUN_005e5b04(local_70,&local_10);
            FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0x106),local_64,local_10);
            FUN_007215e8(local_8);
            (**(code **)*DAT_0078dc08)(DAT_0078dc08,0);
          }
          puVar1 = puStack_8c;
          *in_FS_OFFSET = uStack_94;
          puStack_8c = (undefined1 *)0x72180d;
          FUN_00407300(&local_10,uStack_94,puVar1);
        }
      }
    }
  }
  puVar1 = puStack_80;
  *in_FS_OFFSET = uStack_88;
  puStack_80 = &LAB_0072184d;
  puStack_84 = (undefined1 *)0x721827;
  FUN_00405a00(&local_70,3,puVar1);
  puStack_84 = (undefined1 *)0x721835;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_84 = (undefined1 *)0x72183d;
  FUN_00407300(&local_10);
  puStack_84 = (undefined1 *)0x721845;
  FUN_004052dc(&local_c);
  return;
}

