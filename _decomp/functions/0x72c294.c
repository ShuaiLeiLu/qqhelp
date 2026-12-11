// rea decompile_all
// name: FUN_0072c294
// address: 0x72c294
// body: available
// range: 0x72c294-0x72c4fb inclusive
// range: 0x72c506-0x72c570 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72c2d9 (push 0x72c571 followed by fs-segment stack chaining); handler 0x72c571 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72c2e7 (push 0x72c4fc followed by fs-segment stack chaining); handler 0x72c4fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072c294(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int extraout_EDX;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined4 uStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined4 local_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_7c = 0;
  local_84 = 0;
  local_80 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_94 = (undefined1 *)0x72c2ce;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_98 = &LAB_0072c571;
  local_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_9c;
  puStack_a4 = &LAB_0072c4fc;
  uStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a8;
  puStack_a0 = local_64 + 0x60;
  puStack_94 = local_64 + 0x60;
  cVar2 = FUN_00724158(local_8);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_a8;
  }
  else {
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OpenVIPLand_0072c584);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_a8;
    }
    else {
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenVIPLand_0072c5e0,
                   s_http___nc_qzone_qq_com_cgi_bin_e_0072c5a4);
      iVar3 = FUN_00406858(*(undefined4 *)(DAT_0078dc08 + 0xa0));
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        local_14 = iVar3;
        do {
          if (((*(char *)(*(int *)(DAT_0078dc08 + 0xa0) + 0x18 + iVar5 * 0x68) != '\0') &&
              (*(int *)(*(int *)(DAT_0078dc08 + 0xa0) + 0x28 + iVar5 * 0x68) < 3)) &&
             (iVar3 = *(int *)(*(int *)(DAT_0078dc08 + 0xa0) + 0x28 + iVar5 * 0x68) + 1, iVar3 < 4))
          {
            do {
              local_44 = (*(int *)(*(int *)(DAT_0078dc08 + 0xa0) + iVar5 * 0x68) -
                         *(int *)PTR_DAT_00787210) + 1;
              uVar6 = local_44 == 0;
              local_40 = local_44 >> 0x1f;
              local_5c = 0;
              local_58 = 0;
              local_54 = 0;
              local_50 = 0;
              FUN_006ebda4(local_8,CONCAT22((short)(local_44 >> 0x1f),8),local_64,&local_c,1);
              FUN_00405b74(&local_68,local_c);
              FUN_005e5b04(local_68,&local_10);
              (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0072c5f0,&local_6c);
              FUN_00405cb0(local_6c,&DAT_0072c600);
              if (!(bool)uVar6) {
                *in_FS_OFFSET = uStack_a8;
                goto LAB_0072c50e;
              }
              puVar9 = &DAT_0072c60c;
              FUN_0040d194(&local_80);
              puVar8 = &DAT_0072c61c;
              uVar7 = local_80;
              FUN_0040565c(&local_7c,3);
              FUN_00405b74(&local_78,local_7c);
              (**(code **)(*local_10 + 0x4c))
                        (local_10,u_level_0072c62c,&local_84,local_78,puVar8,uVar7,puVar9);
              puVar8 = &DAT_0072c63c;
              uVar7 = local_84;
              FUN_00405c68(&local_74,3);
              FUN_00405564(&local_70,local_74);
              FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff,puVar8,uVar7);
              uVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_level_0072c62c);
              if (extraout_EDX == 0) {
                if (2 < uVar4) break;
              }
              else if (-1 < extraout_EDX) break;
              iVar3 = iVar3 + 1;
            } while (iVar3 != 4);
          }
          iVar5 = iVar5 + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      puVar1 = puStack_a0;
      *in_FS_OFFSET = uStack_a8;
      puStack_a0 = (undefined1 *)0x72c50e;
      FUN_00407300(&local_10,uStack_a8,puVar1);
    }
  }
LAB_0072c50e:
  puVar1 = puStack_94;
  *in_FS_OFFSET = local_9c;
  puStack_94 = &LAB_0072c578;
  puStack_98 = (undefined1 *)0x72c523;
  FUN_004059e8(&local_84,local_9c,puVar1);
  puStack_98 = (undefined1 *)0x72c530;
  FUN_00405300(&local_80,2);
  puStack_98 = (undefined1 *)0x72c53d;
  FUN_00405a00(&local_78,2);
  puStack_98 = (undefined1 *)0x72c545;
  FUN_004052dc(&local_70);
  puStack_98 = (undefined1 *)0x72c552;
  FUN_00405a00(&local_6c,2);
  puStack_98 = (undefined1 *)0x72c560;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x72c568;
  FUN_00407300(&local_10);
  puStack_98 = (undefined1 *)0x72c570;
  FUN_004052dc(&local_c);
  return;
}

