// rea decompile_all
// name: FUN_0072cdb0
// address: 0x72cdb0
// body: available
// range: 0x72cdb0-0x72d09b inclusive
// range: 0x72d0a6-0x72d0c7 inclusive
// range: 0x72d0d2-0x72d141 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72ce09 (push 0x72d142 followed by fs-segment stack chaining); handler 0x72d142 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72ce17 (push 0x72d0c8 followed by fs-segment stack chaining); handler 0x72d0c8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72cfad (push 0x72d09c followed by fs-segment stack chaining); handler 0x72d09c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072cdb0(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  int iStack_c8;
  undefined1 *puStack_c4;
  undefined1 *puStack_c0;
  undefined4 *puStack_bc;
  undefined4 uStack_b8;
  int iStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined4 local_90;
  undefined4 local_8c;
  int *local_88;
  int *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int *local_74;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_90 = 0;
  local_8c = 0;
  local_88 = (int *)0x0;
  local_84 = (int *)0x0;
  local_80 = 0;
  local_7c = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_a0 = (undefined1 *)0x72cdf0;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_a0 = (undefined1 *)0x72cdfe;
  FUN_00405e38(&local_78,PTR_DAT_005e580c);
  puStack_a4 = &LAB_0072d142;
  puStack_a8 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_a8;
  puStack_b0 = &LAB_0072d0c8;
  iStack_b4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_b4;
  uStack_b8 = 0x72ce30;
  puStack_ac = local_6c + 0x68;
  puStack_a0 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishHistory_0072d19c,
               s_http___nc_qzone_qq_com_cgi_bin_c_0072d158);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  iVar6 = 0;
  do {
    iVar6 = iVar6 + 1;
    uStack_b8 = 1;
    puStack_bc = &local_c;
    puStack_c0 = (undefined1 *)0x72ce64;
    FUN_006ebda4(local_8,0x20,local_6c);
    puStack_c0 = (undefined1 *)0x72ce6f;
    FUN_00405b74(&local_7c,local_c);
    puStack_c0 = (undefined1 *)0x72ce7a;
    FUN_005e5b04(local_7c,&local_10);
    uVar8 = local_10 == (int *)0x0;
    if (!(bool)uVar8) break;
    uVar8 = iVar6 == 3;
  } while (iVar6 < 4);
  puStack_c0 = (undefined1 *)0x72ce95;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0072d1b0,&local_80);
  puStack_c0 = (undefined1 *)0x72cea2;
  FUN_00405cb0(local_80,&DAT_0072d1c0);
  if ((bool)uVar8) {
    puStack_c0 = (undefined1 *)0x72ceb5;
    iVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_0072d1c8);
    iVar6 = *(int *)(iVar6 + 8);
    if (-1 < iVar6 + -1) {
      iVar7 = 0;
      do {
        puStack_c0 = (undefined1 *)0x72ced1;
        uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_0072d1c8);
        puStack_c0 = (undefined1 *)0x72cedb;
        FUN_005ecadc(uVar4,iVar7,&local_84);
        puStack_c0 = (undefined1 *)0x72cee8;
        uVar4 = (**(code **)(*local_84 + 0x34))(local_84,&PTR_DAT_0072d1d8);
        puStack_c0 = (undefined1 *)0x72cef6;
        local_1c = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar4);
        if (local_1c != 0) {
          puStack_c0 = (undefined1 *)0x72cf0c;
          uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_0072d1c8);
          puStack_c0 = (undefined1 *)0x72cf19;
          FUN_005ecadc(uVar4,iVar7,&local_88);
          puStack_c0 = (undefined1 *)0x72cf29;
          iVar5 = (**(code **)(*local_88 + 0x34))(local_88,&DAT_0072d1e4);
          if (iVar5 == 0) {
            *(undefined4 *)(local_1c + 0x6c) = 0;
          }
          else if (iVar5 - 1U < 4) {
            *(undefined4 *)(local_1c + 0x6c) = 1;
          }
          else if (iVar5 - 5U < 5) {
            *(undefined4 *)(local_1c + 0x6c) = 2;
          }
          else {
            *(undefined4 *)(local_1c + 0x6c) = 3;
          }
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    puStack_c0 = (undefined1 *)0x72cf81;
    (**(code **)(*local_10 + 0x24))(local_10,u_flag_0072d1f0,&local_8c);
    puStack_c0 = (undefined1 *)0x72cf8f;
    FUN_00407318(&local_10,local_8c);
    puStack_c0 = (undefined1 *)0x72cf9a;
    cVar3 = FUN_005e5b6c(local_10,&local_78);
    if (cVar3 != '\0') {
      do {
        puStack_c4 = &LAB_0072d09c;
        iStack_c8 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_c8;
        puStack_c0 = local_6c + 0x68;
        FUN_00405564(&local_90,local_78);
        iVar6 = FUN_0040d2cc(local_90);
        local_14 = 0;
        local_18 = 0;
        iVar7 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 8));
        if (-1 < iVar7 + -1) {
          iVar5 = 0;
          do {
            iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar5 * 4);
            if (iVar6 == *(int *)(iVar1 + 0x68)) {
              local_18 = local_18 + 1;
              local_14 = local_14 + *(int *)(iVar1 + 0x6c);
            }
            iVar5 = iVar5 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
        }
        iVar7 = (**(code **)(*local_74 + 0x80))();
        if (iVar7 == 0) {
          if ((local_18 * 3) / 5 <= local_14) {
            FUN_0072cb80(local_8,iVar6,1);
          }
        }
        else if (iVar7 == 2) {
          iVar7 = local_18 * 3 >> 1;
          if (iVar7 < 0) {
            iVar7 = iVar7 + (uint)((local_18 * 3 & 1U) != 0);
          }
          if (iVar7 <= local_14) {
            FUN_0072cb80(local_8,iVar6,2);
          }
        }
        else if ((iVar7 == 6) && (local_18 * 3 <= local_14)) {
          FUN_0072cb80(local_8,iVar6,3);
        }
        puVar2 = puStack_c0;
        *in_FS_OFFSET = iStack_c8;
        puStack_c0 = (undefined1 *)0x72d0ae;
        cVar3 = FUN_005e5c14(&local_78,iStack_c8,puVar2);
      } while (cVar3 != '\0');
      puStack_c0 = (undefined1 *)0x72d0be;
      FUN_005e5c8c(&local_78);
    }
  }
  iVar6 = iStack_b4;
  *in_FS_OFFSET = (int)puStack_bc;
  iStack_b4 = 0x72d0da;
  FUN_00407300(&local_10,puStack_bc,iVar6);
  puVar2 = puStack_a8;
  *in_FS_OFFSET = (int)puStack_b0;
  puStack_a8 = &LAB_0072d149;
  puStack_ac = (undefined1 *)0x72d0f2;
  FUN_004052dc(&local_90,puStack_b0,puVar2);
  puStack_ac = (undefined1 *)0x72d108;
  FUN_00405f54(&local_8c,PTR_DAT_005e53f8,3);
  puStack_ac = (undefined1 *)0x72d115;
  FUN_00405a00(&local_80,2);
  puStack_ac = (undefined1 *)0x72d123;
  FUN_00405f08(&local_78,PTR_DAT_005e580c);
  puStack_ac = (undefined1 *)0x72d131;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_ac = (undefined1 *)0x72d139;
  FUN_00407300(&local_10);
  puStack_ac = (undefined1 *)0x72d141;
  FUN_004052dc(&local_c);
  return;
}

