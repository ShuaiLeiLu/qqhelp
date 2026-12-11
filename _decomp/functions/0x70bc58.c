// rea decompile_all
// name: FUN_0070bc58
// address: 0x70bc58
// body: available
// range: 0x70bc58-0x70bf51 inclusive
// range: 0x70bf5c-0x70bfac inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70bc91 (push 0x70bfad followed by fs-segment stack chaining); handler 0x70bfad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70bc9f (push 0x70bf52 followed by fs-segment stack chaining); handler 0x70bf52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070bc58(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined2 extraout_var;
  int extraout_EDX_04;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_74;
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
  
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_84 = (undefined1 *)0x70bc86;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0070bfad;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_94 = &LAB_0070bf52;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  puStack_90 = local_64 + 0x60;
  puStack_84 = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OpenPurpleLand_0070bfc0);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_98;
    goto LAB_0070bf64;
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenPurpleLand_0070c028,
               s_http___farm_qzone_qq_com_cgi_bin_0070bfe8);
  iVar7 = 0;
  if ((int)DAT_0078dc08[0x19] < 0x28) {
    *in_FS_OFFSET = uStack_98;
    goto LAB_0070bf64;
  }
  iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      if (7 < *(int *)(DAT_0078dc08[0x28] + 0x14 + iVar6 * 0x68)) {
        iVar7 = iVar7 + 1;
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
  if (iVar7 == iVar3) {
    *in_FS_OFFSET = uStack_98;
    goto LAB_0070bf64;
  }
  iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      if (3 < *(int *)(DAT_0078dc08[0x28] + 0x14 + iVar6 * 0x68)) {
        iVar7 = iVar7 + 1;
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (iVar7 == 0) {
    *in_FS_OFFSET = uStack_98;
    goto LAB_0070bf64;
  }
  local_44 = 0;
  local_40 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  FUN_006ebda4(local_8,0x104,local_64,&local_c,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  iVar7 = (**(code **)(*local_10 + 0x34))(local_10,u_code_0070c03c);
  if ((extraout_EDX == 0) && (iVar7 == 1)) {
    iVar7 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_0070c04c);
    if ((extraout_EDX_00 == 0 && iVar7 == 0x15180) ||
       (iVar7 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_0070c04c),
       extraout_EDX_01 == 0 && iVar7 == 0)) {
      uVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_coupon_0070c0a4);
      if (extraout_EDX_02 == *(int *)(local_8 + 0x44)) {
        if (uVar4 <= *(uint *)(local_8 + 0x40)) {
LAB_0070be72:
          uVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_place_0070c0b8);
          iVar7 = (int)*(uint *)PTR_DAT_00787210 >> 0x1f;
          if (iVar7 == extraout_EDX_03) {
            if (uVar4 < *(uint *)PTR_DAT_00787210) {
LAB_0070be9c:
              local_44 = 1;
              local_40 = 0;
              FUN_006ebda4(local_8,0x104,local_64,&local_c,1);
              FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0x104),local_64,local_10);
              iVar7 = *(int *)(local_8 + 0x44);
              uVar4 = *(uint *)(local_8 + 0x40);
              uVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_coupon_0070c0a4);
              *(uint *)(local_8 + 0x40) = uVar4 - uVar5;
              *(uint *)(local_8 + 0x44) = (iVar7 - extraout_EDX_04) - (uint)(uVar4 < uVar5);
              (**(code **)*DAT_0078dc08)(DAT_0078dc08,0);
              goto LAB_0070bf48;
            }
          }
          else if (extraout_EDX_03 < iVar7) goto LAB_0070be9c;
        }
      }
      else if (extraout_EDX_02 <= *(int *)(local_8 + 0x44)) goto LAB_0070be72;
      (**(code **)(*local_10 + 0x4c))(local_10,u_coupon_0070c0a4,&local_74);
      FUN_00405c00(&local_70,&DAT_0070c0c8,local_74);
      FUN_00405564(&local_6c,local_70);
      FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
    }
    else {
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_0070c05c,0xff0000);
    }
  }
LAB_0070bf48:
  puVar1 = puStack_90;
  *in_FS_OFFSET = uStack_98;
  puStack_90 = (undefined1 *)0x70bf64;
  FUN_00407300(&local_10,uStack_98,puVar1);
LAB_0070bf64:
  puVar1 = puStack_84;
  *in_FS_OFFSET = uStack_8c;
  puStack_84 = &LAB_0070bfb4;
  puStack_88 = (undefined1 *)0x70bf7e;
  FUN_00405a00(&local_74,2,puVar1);
  puStack_88 = (undefined1 *)0x70bf86;
  FUN_004052dc(&local_6c);
  puStack_88 = (undefined1 *)0x70bf8e;
  FUN_004059e8(&local_68);
  puStack_88 = (undefined1 *)0x70bf9c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x70bfa4;
  FUN_00407300(&local_10);
  puStack_88 = (undefined1 *)0x70bfac;
  FUN_004052dc(&local_c);
  return;
}

