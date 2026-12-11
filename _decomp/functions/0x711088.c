// rea decompile_all
// name: FUN_00711088
// address: 0x711088
// body: available
// range: 0x711088-0x711345 inclusive
// range: 0x711350-0x71139d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7110c3 (push 0x71139e followed by fs-segment stack chaining); handler 0x71139e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7110d1 (push 0x711346 followed by fs-segment stack chaining); handler 0x711346 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00711088(int param_1)

{
  uint *puVar1;
  uint uVar2;
  undefined1 *puVar3;
  char cVar4;
  uint uVar5;
  int extraout_EDX;
  int iVar6;
  int iVar7;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 *puVar9;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int local_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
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
  
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_80 = (undefined1 *)0x7110b8;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_0071139e;
  local_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_88;
  puStack_90 = &LAB_00711346;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = iStack_94;
    puStack_8c = local_5c + 0x58;
    puStack_80 = local_5c + 0x58;
    goto LAB_00711358;
  }
  puStack_8c = local_5c + 0x58;
  puStack_80 = local_5c + 0x58;
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_007113b0);
  if (cVar4 == '\0') {
    *in_FS_OFFSET = iStack_94;
    goto LAB_00711358;
  }
  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_007113d4);
  iVar6 = (int)*(uint *)(param_1 + 0x19c) >> 0x1f;
  if (iVar6 == extraout_EDX) {
    if (*(uint *)(param_1 + 0x19c) < uVar5) {
LAB_00711155:
      if (*(int *)(param_1 + 0x1a4) != 0) {
        uVar5 = *(uint *)(*(int *)(param_1 + 0x1a4) + 8);
        iVar6 = (int)uVar5 >> 0x1f;
        if (iVar6 == *(int *)(param_1 + 0x44)) {
          if (uVar5 <= *(uint *)(param_1 + 0x40)) {
LAB_0071117e:
            cVar4 = FUN_007173c0(param_1,*(int *)(param_1 + 0x19c) + 1);
            if (cVar4 == '\0') {
              *in_FS_OFFSET = iStack_94;
            }
            else if (*(char *)(param_1 + 0x154) == '\0') {
              FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkUpgrade_00711444,
                           s_http___nc_qzone_qq_com_cgi_bin_c_00711404);
              local_54 = 0;
              local_50 = 0;
              local_4c = 0;
              local_48 = 0;
              do {
                while( true ) {
                  puVar9 = &local_8;
                  FUN_006ebda4(param_1,0xe9,local_5c,puVar9,1);
                  uVar8 = local_8 == 0;
                  if ((bool)uVar8) {
                    *in_FS_OFFSET = (int)puVar9;
                    goto LAB_00711358;
                  }
                  FUN_00405b74(&local_60,local_8);
                  FUN_005e5b04(local_60,&local_c);
                  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00711458,&local_64);
                  FUN_00405cb0(local_64,&DAT_00711468);
                  if (!(bool)uVar8) {
                    iVar6 = FUN_004058e0(&DAT_007114a0,local_8);
                    if (0 < iVar6) {
                      *(undefined1 *)(param_1 + 0x154) = 1;
                      FUN_006d28f8(PTR_DAT_006cc754,&LAB_007114b4,0xff);
                    }
                    goto LAB_0071133c;
                  }
                  FUN_0040d0a8(*(int *)(param_1 + 0x19c) + 1,&local_6c);
                  FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x1a4) + 8),&local_70);
                  FUN_0040565c(&local_68,4);
                  FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
                  uVar2 = *(uint *)(*(int *)(param_1 + 0x1a4) + 8);
                  puVar1 = (uint *)(param_1 + 0x40);
                  uVar5 = *puVar1;
                  *puVar1 = *puVar1 - uVar2;
                  *(int *)(param_1 + 0x44) =
                       (*(int *)(param_1 + 0x44) - ((int)uVar2 >> 0x1f)) - (uint)(uVar5 < uVar2);
                  *(int *)(param_1 + 0x19c) = *(int *)(param_1 + 0x19c) + 1;
                  iVar6 = FUN_006db148(PTR_DAT_006cc754,*(undefined4 *)(param_1 + 0x19c));
                  *(int *)(param_1 + 0x1a4) = iVar6;
                  iVar7 = (int)*(uint *)(iVar6 + 8) >> 0x1f;
                  if (iVar7 == *(int *)(param_1 + 0x44)) {
                    if (*(uint *)(param_1 + 0x40) < *(uint *)(iVar6 + 8)) goto LAB_0071133c;
                  }
                  else if (*(int *)(param_1 + 0x44) < iVar7) goto LAB_0071133c;
                  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                     &PTR_LAB_0075003f_2_007113d4);
                  iVar6 = (int)*(uint *)(param_1 + 0x19c) >> 0x1f;
                  if (iVar6 != extraout_EDX_00) break;
                  if (uVar5 <= *(uint *)(param_1 + 0x19c)) goto LAB_0071133c;
                }
              } while (iVar6 < extraout_EDX_00);
LAB_0071133c:
              puVar3 = puStack_8c;
              *in_FS_OFFSET = iStack_94;
              puStack_8c = (undefined1 *)0x711358;
              FUN_00407300(&local_c,iStack_94,puVar3);
            }
            else {
              *in_FS_OFFSET = iStack_94;
            }
            goto LAB_00711358;
          }
        }
        else if (iVar6 <= *(int *)(param_1 + 0x44)) goto LAB_0071117e;
      }
      *in_FS_OFFSET = iStack_94;
      goto LAB_00711358;
    }
  }
  else if (iVar6 < extraout_EDX) goto LAB_00711155;
  *in_FS_OFFSET = iStack_94;
LAB_00711358:
  puVar3 = puStack_80;
  *in_FS_OFFSET = local_88;
  puStack_80 = &LAB_007113a5;
  puStack_84 = (undefined1 *)0x711372;
  FUN_00405300(&local_70,3,puVar3);
  puStack_84 = (undefined1 *)0x71137f;
  FUN_00405a00(&local_64,2);
  puStack_84 = (undefined1 *)0x71138d;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_84 = (undefined1 *)0x711395;
  FUN_00407300(&local_c);
  puStack_84 = (undefined1 *)0x71139d;
  FUN_004052dc(&local_8);
  return;
}

