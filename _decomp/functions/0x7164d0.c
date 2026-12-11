// rea decompile_all
// name: FUN_007164d0
// address: 0x7164d0
// body: available
// range: 0x7164d0-0x716888 inclusive
// range: 0x716893-0x7168db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x716506 (push 0x7168dc followed by fs-segment stack chaining); handler 0x7168dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x716514 (push 0x716889 followed by fs-segment stack chaining); handler 0x716889 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_007164d0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  char local_19;
  int *local_18;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_88 = (undefined1 *)0x7164fb;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_007168dc;
  local_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_90;
  puStack_98 = &LAB_00716889;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  if (*(char *)(local_8 + 0x304) == '\0') {
    local_19 = '\0';
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    puStack_94 = local_6c + 0x68;
    puStack_88 = local_6c + 0x68;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFusePlant_0071692c,
                 s_http___nc_qzone_qq_com_cgi_bin_c_007168f4);
    iVar3 = FUN_00406858(*(undefined4 *)(local_8 + 0x300));
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      do {
        if ((*(int *)(*(int *)(local_8 + 0x300) + 4 + iVar5 * 0x18) == 0) &&
           (*(double *)(*(int *)(local_8 + 0x300) + 0x10 + iVar5 * 0x18) == (double)_DAT_00716938))
        {
          local_14 = (int *)0x0;
          local_18 = (int *)0x0;
          cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseSelected_00716940);
          if (cVar2 == '\0') {
            cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseMax_00716978);
            if (cVar2 == '\0') {
              cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseLevelLow_0071698c);
              if (cVar2 == '\0') {
                cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseLongGrow_007169ac);
                if (cVar2 == '\0') {
                  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                     u_FuseOnlyAllStars_007169cc);
                  if (cVar2 != '\0') {
                    local_18 = (int *)FUN_007162d4(3);
                    if (local_18 != (int *)0x0) {
                      local_14 = (int *)*local_18;
                    }
                  }
                }
                else {
                  local_18 = (int *)FUN_007162d4(2);
                  if (local_18 != (int *)0x0) {
                    local_14 = (int *)*local_18;
                  }
                }
              }
              else {
                local_18 = (int *)FUN_007162d4(1);
                if (local_18 != (int *)0x0) {
                  local_14 = (int *)*local_18;
                }
              }
            }
            else {
              local_18 = (int *)FUN_007162d4(0);
              if (local_18 != (int *)0x0) {
                local_14 = (int *)*local_18;
              }
            }
          }
          else {
            uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseSeed_00716960);
            local_18 = (int *)FUN_007003e0(local_8,uVar4);
            if (local_18 == (int *)0x0) {
              *in_FS_OFFSET = uStack_9c;
              goto LAB_0071689b;
            }
            cVar2 = FUN_006c29c4(*(undefined4 *)PTR_DAT_00787630,uVar4);
            if ((cVar2 != '\0') || (*(char *)(*local_18 + 0x27) != '\0')) {
              *in_FS_OFFSET = uStack_9c;
              goto LAB_0071689b;
            }
            cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,uVar4);
            if (cVar2 != '\0') {
              *in_FS_OFFSET = uStack_9c;
              goto LAB_0071689b;
            }
            cVar2 = FUN_0074179c(local_8,uVar4);
            if (cVar2 != '\0') {
              *in_FS_OFFSET = uStack_9c;
              goto LAB_0071689b;
            }
            if (*(char *)(*local_18 + 0x25) != '\0') {
              *in_FS_OFFSET = uStack_9c;
              goto LAB_0071689b;
            }
            local_14 = (int *)*local_18;
          }
          if (local_14 == (int *)0x0) {
            *in_FS_OFFSET = uStack_9c;
            goto LAB_0071689b;
          }
          if (*(char *)((int)local_14 + 0x7d) != '\0') {
            *in_FS_OFFSET = uStack_9c;
            goto LAB_0071689b;
          }
          uVar6 = *(char *)((int)local_14 + 0x25) == '\0';
          if (!(bool)uVar6) {
            *in_FS_OFFSET = uStack_9c;
            goto LAB_0071689b;
          }
          local_4c = *local_14;
          local_48 = local_4c >> 0x1f;
          local_44 = *(int *)(*(int *)(local_8 + 0x300) + iVar5 * 0x18);
          local_40 = local_44 >> 0x1f;
          FUN_006ebda4(local_8,CONCAT22((short)(local_44 >> 0x1f),0xcc),local_6c,&local_c,1);
          FUN_00405b74(&local_70,local_c);
          FUN_005e5b04(local_70,&local_10);
          local_19 = '\x01';
          (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007169f4,&local_74);
          FUN_00405cb0(local_74,&DAT_00716a04);
          if ((bool)uVar6) {
            if (local_18 != (int *)0x0) {
              local_18[1] = local_18[1] + -1;
            }
            FUN_0040565c(&local_78,3);
            FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
          }
          else {
            FUN_006fc5f0(local_8);
          }
        }
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    if (local_19 != '\0') {
      FUN_00715b10(local_8);
    }
    puVar1 = puStack_94;
    *in_FS_OFFSET = uStack_9c;
    puStack_94 = (undefined1 *)0x71689b;
    FUN_00407300(&local_10,uStack_9c,puVar1);
  }
  else {
    *in_FS_OFFSET = uStack_9c;
    puStack_94 = local_6c + 0x68;
    puStack_88 = local_6c + 0x68;
  }
LAB_0071689b:
  puVar1 = puStack_88;
  *in_FS_OFFSET = local_90;
  puStack_88 = &LAB_007168e3;
  puStack_8c = (undefined1 *)0x7168b0;
  FUN_004052dc(&local_78,local_90,puVar1);
  puStack_8c = (undefined1 *)0x7168bd;
  FUN_00405a00(&local_74,2);
  puStack_8c = (undefined1 *)0x7168cb;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x7168d3;
  FUN_00407300(&local_10);
  puStack_8c = (undefined1 *)0x7168db;
  FUN_004052dc(&local_c);
  return;
}

