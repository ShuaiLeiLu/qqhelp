// rea decompile_all
// name: FUN_006a91c8
// address: 0x6a91c8
// body: available
// range: 0x6a91c8-0x6a984f inclusive
// range: 0x6a985a-0x6a98d9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a920c (push 0x6a98da followed by fs-segment stack chaining); handler 0x6a98da lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a921e (push 0x6a9850 followed by fs-segment stack chaining); handler 0x6a9850 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a91c8(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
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
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_4c [4];
  int local_48;
  int local_44;
  undefined4 local_38;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int *local_18;
  undefined4 local_14;
  undefined1 local_d;
  int local_c;
  undefined4 local_8;
  
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  local_20 = 0;
  local_24 = 0;
  puStack_84 = (undefined1 *)0x6a9201;
  local_c = param_3;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc510);
  puStack_88 = &LAB_006a98da;
  local_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_8c;
  local_d = 0;
  puStack_94 = &LAB_006a9850;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  puStack_90 = local_4c + 0x48;
  puStack_84 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCReSearch_006a9934,
               s_http___mc_qzone_qq_com_cgi_bin_c_006a98f8);
  local_5c = 0;
  local_58 = 0;
  if (param_5 == 0) {
    if (local_c == 0) {
      iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
      if (-1 < iVar2 + -1) {
        uVar4 = 0;
        do {
          bVar5 = (uVar4 & 0x7fffffff) == 0;
          FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar4 * 0x90)
                       ,&DAT_006a9948);
          if (!bVar5) {
            if (param_2 == 0) {
              if (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4b + uVar4 * 0x90) != '\0') {
                bVar5 = (uVar4 & 0x7fffffff) == 0;
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + uVar4 * 0x90),
                             &DAT_006a995c);
                if (((bVar5) &&
                    (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4c + uVar4 * 0x90) <=
                     *(int *)(DAT_0078d9f8 + 0xb4))) &&
                   (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x54 + uVar4 * 0x90) == 0)) {
                  local_1c = FUN_00406858(local_20);
                  FUN_00406a34(&local_20,PTR_DAT_006a91a4,1,local_1c + 1);
                  *(undefined4 *)(local_20 + local_1c * 4) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar4 * 0x90);
                }
              }
            }
            else if ((param_2 == 1) &&
                    (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4b + uVar4 * 0x90) != '\0'
                    )) {
              bVar5 = (uVar4 & 0x7fffffff) == 0;
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + uVar4 * 0x90),
                           &DAT_006a9968);
              if ((bVar5) &&
                 ((*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4c + uVar4 * 0x90) <=
                   *(int *)(DAT_0078d9f8 + 0xb8) &&
                  (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x54 + uVar4 * 0x90) == 0)))) {
                local_1c = FUN_00406858(local_24);
                FUN_00406a34(&local_24,PTR_DAT_006a91a4,1,local_1c + 1);
                *(undefined4 *)(local_24 + local_1c * 4) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar4 * 0x90);
              }
            }
          }
          uVar4 = uVar4 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      if (param_2 == 0) {
        iVar2 = FUN_00406858(local_20);
        if (iVar2 == 0) {
          iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
          if (-1 < iVar2 + -1) {
            uVar4 = 0;
            do {
              if (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4b + uVar4 * 0x90) != '\0') {
                bVar5 = (uVar4 & 0x7fffffff) == 0;
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + uVar4 * 0x90),
                             &DAT_006a995c);
                if (((bVar5) &&
                    (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4c + uVar4 * 0x90) <=
                     *(int *)(DAT_0078d9f8 + 0xb4))) &&
                   (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x54 + uVar4 * 0x90) == 0)) {
                  local_1c = FUN_00406858(local_20);
                  FUN_00406a34(&local_20,PTR_DAT_006a91a4,1,local_1c + 1);
                  *(undefined4 *)(local_20 + local_1c * 4) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar4 * 0x90);
                }
              }
              uVar4 = uVar4 + 1;
              iVar2 = iVar2 + -1;
            } while (iVar2 != 0);
          }
        }
        uVar3 = FUN_00406860(local_20);
        local_c = FUN_0043dc3c(local_20,uVar3);
      }
      else if (param_2 == 1) {
        iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
        if (-1 < iVar2 + -1) {
          uVar4 = 0;
          do {
            if (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4b + uVar4 * 0x90) != '\0') {
              bVar5 = (uVar4 & 0x7fffffff) == 0;
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + uVar4 * 0x90),
                           &DAT_006a9968);
              if (((bVar5) &&
                  (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4c + uVar4 * 0x90) <=
                   *(int *)(DAT_0078d9f8 + 0xb8))) &&
                 (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x54 + uVar4 * 0x90) == 0)) {
                local_1c = FUN_00406858(local_24);
                FUN_00406a34(&local_24,PTR_DAT_006a91a4,1,local_1c + 1);
                *(undefined4 *)(local_24 + local_1c * 4) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar4 * 0x90);
              }
            }
            uVar4 = uVar4 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        uVar3 = FUN_00406860(local_24);
        local_c = FUN_0043dc3c(local_24,uVar3);
      }
    }
    local_28 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,local_c);
    if ((local_28 == 0) || (*(char *)(local_28 + 0x4b) == '\0')) {
      *in_FS_OFFSET = uStack_98;
      goto LAB_006a987e;
    }
    if (param_2 == 0) {
      if (*(int *)(DAT_0078d9f8 + 0xb4) < *(int *)(local_28 + 0x4c)) {
        *in_FS_OFFSET = uStack_98;
        goto LAB_006a987e;
      }
    }
    else if (*(int *)(DAT_0078d9f8 + 0xb8) < *(int *)(local_28 + 0x4c)) {
      *in_FS_OFFSET = uStack_98;
      goto LAB_006a987e;
    }
  }
  local_48 = local_c;
  local_44 = param_2;
  FUN_0040d0a8(param_5,&local_68);
  FUN_00405374(local_4c,local_68);
  local_38 = param_4;
  FUN_0069a0c4(local_8,0x5b,local_64,&local_14,1);
  FUN_00405b74(&local_6c,local_14);
  FUN_005e5b04(local_6c,&local_18);
  local_d = 1;
  if (param_5 == 0) {
    iVar2 = (**(code **)(*local_18 + 0x34))(local_18,u_ecode_006a9970);
    if ((extraout_EDX == 0) && (iVar2 == 0)) {
      FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,local_c);
      FUN_0040565c(&local_70,3);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_70,0xff);
    }
    else {
      iVar2 = (**(code **)(*local_18 + 0x34))(local_18,u_ecode_006a9970);
      if ((extraout_EDX_00 == -1) && (iVar2 == -0x2aff)) {
        FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,local_c);
        FUN_0040565c(&local_74,3);
        FUN_006e23a0(PTR_DAT_006cc7a8,local_74,0xff);
        FUN_006b7c94(DAT_0078d9f8,1);
      }
    }
  }
  else {
    iVar2 = (**(code **)(*local_18 + 0x34))(local_18,u_ecode_006a9970);
    if ((extraout_EDX_01 == 0) && (iVar2 == 0)) {
      if (param_2 == 0) {
        FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a99d0,0xff);
      }
      else if (param_2 == 1) {
        FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a99f0,0xff);
      }
    }
  }
  puVar1 = puStack_90;
  *in_FS_OFFSET = uStack_98;
  puStack_90 = (undefined1 *)0x6a9868;
  FUN_00406b60(&local_20,PTR_DAT_006a91a4,puVar1);
  puStack_90 = (undefined1 *)0x6a9876;
  FUN_00406b60(&local_24,PTR_DAT_006a91a4);
  puStack_90 = (undefined1 *)0x6a987e;
  FUN_00407300(&local_18);
LAB_006a987e:
  puVar1 = puStack_84;
  *in_FS_OFFSET = local_8c;
  puStack_84 = &LAB_006a98e1;
  puStack_88 = (undefined1 *)0x6a9898;
  FUN_00405300(&local_74,2,puVar1);
  puStack_88 = (undefined1 *)0x6a98a0;
  FUN_004059e8(&local_6c);
  puStack_88 = (undefined1 *)0x6a98a8;
  FUN_004052dc(&local_68);
  puStack_88 = (undefined1 *)0x6a98b6;
  FUN_00405f08(local_64,PTR_DAT_006cc510);
  puStack_88 = (undefined1 *)0x6a98c9;
  FUN_00405f54(&local_24,PTR_DAT_006a91a4,2);
  puStack_88 = (undefined1 *)0x6a98d1;
  FUN_00407300(&local_18);
  puStack_88 = (undefined1 *)0x6a98d9;
  FUN_004052dc(&local_14);
  return;
}

