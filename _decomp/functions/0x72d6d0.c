// rea decompile_all
// name: FUN_0072d6d0
// address: 0x72d6d0
// body: available
// range: 0x72d6d0-0x72da1d inclusive
// range: 0x72da4f-0x72da8f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72d706 (push 0x72da90 followed by fs-segment stack chaining); handler 0x72da90 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72d718 (push 0x72da3d followed by fs-segment stack chaining); handler 0x72da3d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72d793 (push 0x72da1e followed by fs-segment stack chaining); handler 0x72da1e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072d6d0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  short sVar5;
  undefined4 uVar6;
  int iVar7;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar8;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  undefined4 *puVar10;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int local_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  byte local_11;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_80 = (undefined1 *)0x72d6fb;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_0072da90;
  local_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_88;
  local_11 = 0;
  puStack_90 = &LAB_0072da3d;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  if ((*(char *)(local_8 + 0x140) == '\0') && (*(char *)(local_8 + 0x196) != '\0')) {
    puStack_98 = (undefined1 *)0x72d754;
    puStack_8c = local_64 + 0x60;
    puStack_80 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMagicPool_0072daa4);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = iStack_94;
    }
    else {
      if (*(char *)(local_8 + 0x30d) == '\0') {
        *(undefined1 *)(local_8 + 0x30d) = 1;
        uVar9 = 1;
        puStack_9c = &LAB_0072da1e;
        iStack_a0 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_a0;
        local_5c = 0;
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        puStack_98 = local_64 + 0x60;
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKHome_0072db08,
                     s_http___nc_qzone_qq_com_cgi_bin_m_0072dac8);
        puVar10 = &local_c;
        FUN_006ebda4(local_8,CONCAT22(extraout_var,0x77),local_64,puVar10,1);
        FUN_00405b74(&local_68,local_c);
        FUN_005e5b04(local_68,&local_10);
        (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0072db18,&local_6c);
        FUN_00405cb0(local_6c,&DAT_0072db28);
        if ((bool)uVar9) {
          uVar6 = (**(code **)(*local_10 + 0x34))(local_10,u_vt853_0072db30);
          *(undefined4 *)(local_8 + 0x318) = uVar6;
          uVar6 = (**(code **)(*local_10 + 0x34))(local_10,u_dayLeftPkNums_0072db40);
          *(undefined4 *)(local_8 + 0x324) = uVar6;
          uVar6 = (**(code **)(*local_10 + 0x34))(local_10,u_dayLeftRefreshNums_0072db60);
          *(undefined4 *)(local_8 + 0x328) = uVar6;
          (**(code **)(*local_10 + 0x34))(local_10,u_dayGiftStamp_0072db8c);
          FUN_006cdb5c(PTR_DAT_006cc700);
          FUN_006cee98(PTR_DAT_006cc754);
          cVar2 = FUN_004ad3b4();
          if (cVar2 == '\0') {
            if (*(int *)(local_8 + 0x324) < 1) {
              FUN_0072dc08(local_8);
            }
            (**(code **)(*local_10 + 0x34))(local_10,u_monthGiftStamp_0072dbac);
            FUN_006cdb5c(PTR_DAT_006cc700);
            sVar4 = FUN_004ad424();
            FUN_006cee98(PTR_DAT_006cc754);
            sVar5 = FUN_004ad424();
            if (sVar4 != sVar5) {
              FUN_0072defc(local_8);
            }
          }
          cVar2 = FUN_0072d69c();
          if (cVar2 == '\0') {
            (**(code **)(*local_10 + 0x5c))(local_10,u_show_0072dbd0);
            FUN_00406a34(local_8 + 0x32c,PTR_DAT_006eba98,1);
            iVar7 = (**(code **)(*local_10 + 0x5c))(local_10,u_show_0072dbd0);
            iVar7 = *(int *)(iVar7 + 8);
            if (-1 < iVar7 + -1) {
              iVar8 = 0;
              do {
                uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_show_0072dbd0);
                FUN_005ecadc(uVar6,iVar8,&local_70);
                uVar6 = (**(code **)(*local_70 + 0x80))();
                *(undefined4 *)(*(int *)(local_8 + 0x32c) + iVar8 * 4) = uVar6;
                iVar8 = iVar8 + 1;
                iVar7 = iVar7 + -1;
              } while (iVar7 != 0);
            }
            FUN_0072e310(local_8);
            cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPAutoPK_0072dbe0);
            if (cVar2 != '\0') {
              iVar7 = (**(code **)(*local_10 + 0x34))(local_10,u_finduin_0072dbf8);
              if ((extraout_EDX == 0) && (iVar7 == 0)) {
                if (0 < *(int *)(local_8 + 0x324)) {
                  cVar2 = FUN_0072e80c(local_8);
                  if (cVar2 != '\0') {
                    bVar3 = FUN_0072e56c(local_8);
                    local_11 = bVar3 | local_11;
                  }
                }
              }
              else if (0 < *(int *)(local_8 + 0x324)) {
                bVar3 = FUN_0072e56c(local_8);
                local_11 = bVar3 | local_11;
              }
            }
          }
          if (99 < *(int *)(local_8 + 0x318)) {
            FUN_0073135c(local_8);
          }
        }
        *in_FS_OFFSET = (int)puVar10;
        *(undefined1 *)(local_8 + 0x30d) = 0;
        return;
      }
      *in_FS_OFFSET = iStack_94;
    }
  }
  else {
    *in_FS_OFFSET = iStack_94;
    puStack_8c = local_64 + 0x60;
    puStack_80 = local_64 + 0x60;
  }
  puVar1 = puStack_80;
  *in_FS_OFFSET = local_88;
  puStack_80 = &LAB_0072da97;
  puStack_84 = (undefined1 *)0x72da64;
  FUN_00407300(&local_70,local_88,puVar1);
  puStack_84 = (undefined1 *)0x72da71;
  FUN_00405a00(&local_6c,2);
  puStack_84 = (undefined1 *)0x72da7f;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_84 = (undefined1 *)0x72da87;
  FUN_00407300(&local_10);
  puStack_84 = (undefined1 *)0x72da8f;
  FUN_004052dc(&local_c);
  return;
}

