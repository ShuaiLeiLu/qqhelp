// rea decompile_all
// name: FUN_0070d6a8
// address: 0x70d6a8
// body: available
// range: 0x70d6a8-0x70d925 inclusive
// range: 0x70d930-0x70d985 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70d6e8 (push 0x70d986 followed by fs-segment stack chaining); handler 0x70d986 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70d6f6 (push 0x70d926 followed by fs-segment stack chaining); handler 0x70d926 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070d6a8(undefined4 *param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  undefined1 *puVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  int extraout_EDX;
  int iVar8;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar10;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_8c;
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
  int local_3c;
  int local_38;
  int *local_c;
  undefined4 local_8;
  
  local_74 = 0;
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_84 = (undefined1 *)0x70d6dd;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0070d986;
  local_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_8c;
  puStack_94 = &LAB_0070d926;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  if (((*(char *)(param_1 + 0x50) != '\0') || (*(char *)((int)param_1 + 0x196) == '\0')) ||
     (*(char *)(param_1 + 0x7b) != '\0')) {
    *in_FS_OFFSET = uStack_98;
    puStack_90 = local_5c + 0x58;
    puStack_84 = local_5c + 0x58;
    goto LAB_0070d938;
  }
  uVar10 = param_2 == 0;
  puStack_90 = local_5c + 0x58;
  puStack_84 = local_5c + 0x58;
  if (-1 < param_2) goto LAB_0070d7a2;
  puStack_90 = local_5c + 0x58;
  puStack_84 = local_5c + 0x58;
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoHiveUpgrade_0070d998);
  if (cVar4 != '\0') {
    uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoHiveUpgradeEdt_0070d9bc);
    iVar8 = (int)*(uint *)(param_1[0x72] + 4) >> 0x1f;
    if (iVar8 == extraout_EDX) {
      if (*(uint *)(param_1[0x72] + 4) < uVar5) {
LAB_0070d77d:
        uVar5 = *(uint *)(param_1[0x72] + 8);
        uVar10 = (int)uVar5 >> 0x1f == param_1[0x11];
        if ((bool)uVar10) {
          uVar10 = uVar5 == param_1[0x10];
          if (uVar5 <= (uint)param_1[0x10]) {
LAB_0070d7a2:
            FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHiveUpgrade_0070da2c,
                         s_http___nc_qzone_qq_com_cgi_bin_c_0070d9ec);
            local_54 = 0;
            local_50 = 0;
            local_4c = 0;
            local_48 = 0;
            local_38 = param_2 >> 0x1f;
            local_3c = param_2;
            FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0xe1),local_5c,&local_8,1);
            FUN_00405b74(&local_60,local_8);
            FUN_005e5b04(local_60,&local_c);
            (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0070da40,&local_64);
            FUN_00405cb0(local_64,&DAT_0070da50);
            if ((bool)uVar10) {
              uVar2 = *(uint *)(param_1[0x72] + 8);
              puVar1 = param_1 + 0x10;
              uVar5 = *puVar1;
              *puVar1 = *puVar1 - uVar2;
              param_1[0x11] = (param_1[0x11] - ((int)uVar2 >> 0x1f)) - (uint)(uVar5 < uVar2);
              FUN_0040d0a8(*(int *)(param_1[0x72] + 4) + 1,&local_6c);
              FUN_0040d0a8(*(undefined4 *)(param_1[0x72] + 8),&local_70);
              FUN_0040565c(&local_68,4);
              FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
              iVar8 = *(int *)(*(int *)PTR_DAT_00787580 + 8);
              if (-1 < iVar8 + -1) {
                iVar9 = 0;
                do {
                  iVar6 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00787580,iVar9);
                  if (*(int *)(iVar6 + 4) == *(int *)(param_1[0x72] + 4) + 1) {
                    uVar7 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00787580,iVar9);
                    param_1[0x72] = uVar7;
                    break;
                  }
                  iVar9 = iVar9 + 1;
                  iVar8 = iVar8 + -1;
                } while (iVar8 != 0);
              }
              FUN_0070cbac(param_1,0xffffffff);
            }
            else {
              (**(code **)(*local_c + 0x4c))(local_c,u_direction_0070da88,&local_74);
              iVar8 = FUN_00405d80(&DAT_0070daa0,local_74);
              if (iVar8 < 1) {
                if (param_2 < 0) {
                  FUN_0070cbac(param_1,0xffffffff);
                }
              }
              else {
                (**(code **)*param_1)(param_1,0);
              }
            }
            puVar3 = puStack_90;
            *in_FS_OFFSET = uStack_98;
            puStack_90 = (undefined1 *)0x70d938;
            FUN_00407300(&local_c,uStack_98,puVar3);
            goto LAB_0070d938;
          }
        }
        else if ((int)uVar5 >> 0x1f <= (int)param_1[0x11]) goto LAB_0070d7a2;
        *in_FS_OFFSET = uStack_98;
        goto LAB_0070d938;
      }
    }
    else if (iVar8 < extraout_EDX) goto LAB_0070d77d;
  }
  *in_FS_OFFSET = uStack_98;
LAB_0070d938:
  puVar3 = puStack_84;
  *in_FS_OFFSET = local_8c;
  puStack_84 = &LAB_0070d98d;
  puStack_88 = (undefined1 *)0x70d94d;
  FUN_004059e8(&local_74,local_8c,puVar3);
  puStack_88 = (undefined1 *)0x70d95a;
  FUN_00405300(&local_70,3);
  puStack_88 = (undefined1 *)0x70d967;
  FUN_00405a00(&local_64,2);
  puStack_88 = (undefined1 *)0x70d975;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x70d97d;
  FUN_00407300(&local_c);
  puStack_88 = (undefined1 *)0x70d985;
  FUN_004052dc(&local_8);
  return;
}

