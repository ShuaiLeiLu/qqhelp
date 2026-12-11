// rea decompile_all
// name: FUN_006a5e20
// address: 0x6a5e20
// body: available
// range: 0x6a5e20-0x6a5f05 inclusive
// range: 0x6a5f10-0x6a6151 inclusive
// range: 0x6a616d-0x6a622f inclusive
// range: 0x6a623a-0x6a6269 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5e41 (push 0x6a626a followed by fs-segment stack chaining); handler 0x6a626a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5e4f (push 0x6a6230 followed by fs-segment stack chaining); handler 0x6a6230 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5e8a (push 0x6a5f06 followed by fs-segment stack chaining); handler 0x6a5f06 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5f3e (push 0x6a6163 followed by fs-segment stack chaining); handler 0x6a6163 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5f4c (push 0x6a6152 followed by fs-segment stack chaining); handler 0x6a6152 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a5e20(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar9;
  undefined *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined8 uStack_3c;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int iVar10;
  int local_c;
  undefined1 local_8 [4];
  
  local_20 = local_8 + 4;
  local_2c = local_8 + 4;
  iVar8 = 5;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_24 = &LAB_006a626a;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006a6230;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  uStack_3c = (double)CONCAT44(0x6a5e60,(undefined4)uStack_3c);
  iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xf4));
  iVar8 = 0;
  if (-1 < iVar5 + -1) {
    local_c = 0;
    iVar10 = iVar5;
    do {
      uStack_3c = (double)CONCAT44(local_8 + 4,&LAB_006a5f06);
      uStack_40 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_40;
      puStack_44 = (undefined1 *)0x6a5ea4;
      iVar6 = FUN_00406858(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0xf4) + local_c * 4) + 0x68))
      ;
      if (iVar6 == 0) {
        puStack_44 = (undefined1 *)0x6a5eb2;
        FUN_00582c80(10);
        puStack_44 = (undefined1 *)0x6a5ec6;
        FUN_0069c588(*(undefined4 *)(*(int *)(param_1 + 0xf4) + local_c * 4));
        puStack_44 = &LAB_006a6280;
        puStack_48 = *(undefined1 **)(*(int *)(*(int *)(param_1 + 0xf4) + local_c * 4) + 0x18);
        puStack_4c = &DAT_006a6298;
        FUN_0040565c(local_8 + -0x14,3);
        puStack_44 = (undefined1 *)0x6a5efc;
        FUN_006e24a0(PTR_DAT_006cc7a8,unaff_EDI);
      }
      *in_FS_OFFSET = uStack_40;
      local_c = local_c + 1;
      iVar10 = iVar10 + -1;
    } while (iVar10 != 0);
  }
  if (-1 < iVar5 + -1) {
    local_c = 0;
    iVar10 = iVar5;
    do {
      uStack_3c = (double)CONCAT44(local_8 + 4,&LAB_006a6163);
      uStack_40 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_40;
      puStack_48 = &LAB_006a6152;
      puStack_4c = (undefined *)*in_FS_OFFSET;
      *in_FS_OFFSET = &puStack_4c;
      if ((*PTR_DAT_007867dc != '\0') ||
         (puStack_44 = local_8 + 4, *(char *)(param_1 + 0x1d2) != '\0')) {
        puStack_44 = local_8 + 4;
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_40;
        break;
      }
      while (*(char *)(param_1 + 0xf8) != '\0') {
        FUN_006ccbd0(PTR_DAT_006cc700,200);
      }
      cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCScanFriendRest_006a62a0);
      if (cVar4 != '\0') {
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCScanFriendNum_006a62c8);
        iVar6 = FUN_0040649c(iVar8,iVar8 >> 0x1f);
        if (((extraout_EDX == 0) && (iVar6 == 0)) && (iVar8 != 0)) {
          iVar8 = iVar8 + 1;
          FUN_0040343c();
          uVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCScanFriendRestH_006a62ec);
          iVar6 = FUN_00403acc(uVar7 - 0xf,extraout_EDX_00 - (uint)(uVar7 < 0xf));
          (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCScanFriendNum_006a62c8,&local_28,
                     &DAT_006a6314);
          FUN_0040d0a8(iVar6 + 0xf,&local_30);
          FUN_00405b74(&local_2c,local_30);
          FUN_00405c68(&local_24,5);
          FUN_00405564(&local_20,local_24);
          FUN_006e23a0(PTR_DAT_006cc7a8,local_20,0xff);
          FUN_006ccbd0(PTR_DAT_006cc700,(iVar6 + 0xf) * 1000);
        }
      }
      cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCLowLevel_006a6338);
      if (cVar4 == '\0') {
LAB_006a60eb:
        if (*(char *)(*(int *)(*(int *)(param_1 + 0xf4) + local_c * 4) + 0x80) != '\0') {
          FUN_006ccbd0(PTR_DAT_006cc700,1000);
          puVar2 = *(undefined4 **)(*(int *)(param_1 + 0xf4) + local_c * 4);
          (**(code **)*puVar2)(puVar2,0);
        }
        *in_FS_OFFSET = puStack_4c;
        if (*(int *)(param_1 + 0xf0) < local_c) {
          *(int *)(param_1 + 0xf0) = local_c;
        }
        return;
      }
      uVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCLowLevelNum_006a6354);
      iVar1 = *(int *)(*(int *)(param_1 + 0xf4) + local_c * 4);
      iVar6 = *(int *)(iVar1 + 0x5c);
      if (extraout_EDX_01 == iVar6) {
        if (uVar7 <= *(uint *)(iVar1 + 0x58)) goto LAB_006a60eb;
      }
      else if (extraout_EDX_01 <= iVar6) goto LAB_006a60eb;
      FUN_00404cfc();
      *in_FS_OFFSET = uStack_40;
      local_c = local_c + 1;
      iVar10 = iVar10 + -1;
    } while (iVar10 != 0);
  }
  *(int *)(param_1 + 0xf0) = iVar5;
  *(undefined1 *)(DAT_0078d9f8 + 0x1d2) = 1;
  uStack_3c = (double)CONCAT44(0x6a61a5,(undefined4)uStack_3c);
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSendMCGifts_006a6374);
  if (((cVar4 != '\0') && (*(char *)(param_1 + 0x1e0) == '\0')) && (-1 < iVar5 + -1)) {
    local_c = 0;
    do {
      if (*(char *)(param_1 + 0x1e0) != '\0') break;
      uStack_3c = (double)CONCAT44(0x6a61de,(undefined4)uStack_3c);
      FUN_006dd1dc(PTR_DAT_006cc7a8);
      uStack_3c = (double)in_ST0;
      iVar8 = *(int *)(*(int *)(param_1 + 0xf4) + local_c * 4);
      uStack_40 = *(undefined4 *)(iVar8 + 0x9c);
      puStack_44 = *(undefined1 **)(iVar8 + 0x98);
      puStack_48 = (undefined1 *)0x6a6205;
      fVar9 = in_ST7;
      iVar8 = FUN_004ad4e8();
      if (iVar8 < 7) {
        uStack_3c = (double)CONCAT44(0x6a621e,(undefined4)uStack_3c);
        FUN_0069d118(*(undefined4 *)(*(int *)(param_1 + 0xf4) + local_c * 4));
      }
      local_c = local_c + 1;
      iVar5 = iVar5 + -1;
      in_ST0 = in_ST1;
      in_ST1 = in_ST2;
      in_ST2 = in_ST3;
      in_ST3 = in_ST4;
      in_ST4 = in_ST5;
      in_ST5 = in_ST6;
      in_ST6 = in_ST7;
      in_ST7 = fVar9;
    } while (iVar5 != 0);
  }
  puVar3 = local_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006a6271;
  local_24 = (undefined1 *)0x6a624f;
  FUN_004052dc(&local_30,local_28,puVar3);
  local_24 = (undefined1 *)0x6a625c;
  FUN_00405a00(&local_2c,3);
  local_24 = (undefined1 *)0x6a6269;
  FUN_00405300(&local_20,2);
  return;
}

