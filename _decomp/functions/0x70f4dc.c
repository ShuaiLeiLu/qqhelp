// rea decompile_all
// name: FUN_0070f4dc
// address: 0x70f4dc
// body: available
// range: 0x70f4dc-0x70f836 inclusive
// range: 0x70f841-0x70f88f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70f51e (push 0x70f890 followed by fs-segment stack chaining); handler 0x70f890 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70f52c (push 0x70f837 followed by fs-segment stack chaining); handler 0x70f837 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0070f4dc(undefined4 param_1,int param_2,int param_3,char param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 uStack_c8;
  undefined1 *puStack_c4;
  undefined1 *puStack_c0;
  undefined4 local_b0;
  undefined4 local_ac [2];
  undefined4 local_a4 [2];
  undefined4 local_9c;
  undefined1 local_98;
  undefined4 *local_94;
  undefined1 local_90;
  int local_8c;
  undefined1 local_88;
  undefined4 *local_84;
  undefined1 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_54;
  int local_50;
  int local_3c;
  int local_38;
  int local_24;
  int local_20;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_b0 = 0;
  local_7c = 0;
  local_78 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  puStack_c0 = (undefined1 *)0x70f513;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_c4 = &LAB_0070f890;
  uStack_c8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c8;
  puStack_d0 = &LAB_0070f837;
  uStack_d4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d4;
  local_24 = 0;
  iVar4 = 0;
  puStack_cc = local_74 + 0x70;
  puStack_c0 = local_74 + 0x70;
  local_1c = (int *)FUN_006c3a50(*(undefined4 *)PTR_DAT_00787630,local_c);
  if (local_1c == (int *)0x0) {
    if ((param_4 != '\0') &&
       (iVar2 = FUN_00406858(*(undefined4 *)(DAT_0078dc08 + 0x13c)), -1 < iVar2 + -1)) {
      iVar3 = 0;
      do {
        if ((0 < *(int *)(*(int *)(DAT_0078dc08 + 0x13c) + 4 + iVar3 * 8)) &&
           (**(int **)(*(int *)(DAT_0078dc08 + 0x13c) + iVar3 * 8) == local_c)) {
          local_24 = *(int *)(DAT_0078dc08 + 0x13c) + iVar3 * 8;
          iVar4 = *(int *)(local_24 + 4);
          break;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_006f94d8(local_8,local_c,local_10 - iVar4);
  }
  else {
    if (((0 < local_1c[0x19]) && (param_4 != '\0')) &&
       (iVar2 = FUN_00406858(*(undefined4 *)(DAT_0078dc08 + 0x13c)), -1 < iVar2 + -1)) {
      iVar3 = 0;
      do {
        if ((0 < *(int *)(*(int *)(DAT_0078dc08 + 0x13c) + (iVar3 * 2 + 1) * 4)) &&
           (**(int **)(*(int *)(DAT_0078dc08 + 0x13c) + iVar3 * 8) == *local_1c)) {
          local_24 = *(int *)(DAT_0078dc08 + 0x13c) + iVar3 * 8;
          iVar4 = *(int *)(local_24 + 4);
          break;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0070f4dc(local_8,*local_1c,local_10 * 4 - iVar4,param_4);
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCSeedsMix_0070f8e8,
                 s_http___nc_qzone_qq_com_cgi_bin_c_0070f8a8);
    iVar4 = FUN_0043d9a8();
    local_20 = iVar4;
    if (-1 < iVar4 + -1) {
      iVar2 = 0;
      do {
        local_6c = 0;
        local_68 = 0;
        local_64 = 0;
        local_60 = 0;
        local_54 = *local_1c;
        local_50 = local_54 >> 0x1f;
        if (iVar2 == local_20 + -1) {
          local_3c = local_10 % 1000;
          iVar3 = local_3c >> 0x1f;
          local_38 = iVar3;
        }
        else {
          local_3c = 1000;
          local_38 = 0;
          iVar3 = local_50;
        }
        uVar6 = 1;
        FUN_006ebda4(local_8,CONCAT22((short)((uint)iVar3 >> 0x10),0xd5),local_74,(short)&local_14,1
                    );
        FUN_00405b74(&local_78,local_14);
        FUN_005e5b04(local_78,&local_18);
        iVar3 = (**(code **)(*local_18 + 0x34))(local_18,u_code_0070f8fc);
        if ((extraout_EDX == 0) && (iVar3 == 1)) {
          puVar5 = &local_7c;
          iVar3 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,local_1c[0x1a]);
          local_9c = *(undefined4 *)(iVar3 + 0x10);
          local_98 = 0xb;
          local_a4[0] = (**(code **)(*local_18 + 0x34))(local_18,&PTR_DAT_0070f90c,*local_18,puVar5)
          ;
          local_94 = local_a4;
          local_90 = 0x10;
          local_8c = local_1c[4];
          local_88 = 0xb;
          (**(code **)(*local_18 + 0x34))(local_18,&PTR_DAT_0070f90c,*local_18,4,0);
          local_ac[0] = FUN_004063fc();
          local_84 = local_ac;
          local_80 = 0x10;
          FUN_0040e878(&DAT_0070f91c,&local_9c,3,uVar6);
          FUN_006d28f8(PTR_DAT_006cc754,local_7c,0xff);
        }
        else {
          (**(code **)(*local_18 + 0x4c))(local_18,u_direction_0070f940,&local_b0);
          iVar3 = FUN_00405d80(&DAT_0070f958,local_b0);
          if (0 < iVar3) {
            FUN_006d28f8(PTR_DAT_006cc754,&DAT_0070f970,0xff);
            break;
          }
        }
        iVar2 = iVar2 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  puVar1 = puStack_cc;
  *in_FS_OFFSET = uStack_d4;
  puStack_cc = (undefined1 *)0x70f849;
  FUN_00407300(&local_18,uStack_d4,puVar1);
  puVar1 = puStack_c0;
  *in_FS_OFFSET = uStack_c8;
  puStack_c0 = &LAB_0070f897;
  puStack_c4 = (undefined1 *)0x70f861;
  FUN_004059e8(&local_b0,uStack_c8,puVar1);
  puStack_c4 = (undefined1 *)0x70f869;
  FUN_004052dc(&local_7c);
  puStack_c4 = (undefined1 *)0x70f871;
  FUN_004059e8(&local_78);
  puStack_c4 = (undefined1 *)0x70f87f;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_c4 = (undefined1 *)0x70f887;
  FUN_00407300(&local_18);
  puStack_c4 = (undefined1 *)0x70f88f;
  FUN_004052dc(&local_14);
  return;
}

