// rea decompile_all
// name: FUN_006ac0fc
// address: 0x6ac0fc
// body: available
// range: 0x6ac0fc-0x6ac48e inclusive
// range: 0x6ac499-0x6ac4e7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ac138 (push 0x6ac4e8 followed by fs-segment stack chaining); handler 0x6ac4e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ac146 (push 0x6ac48f followed by fs-segment stack chaining); handler 0x6ac48f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ac0fc(undefined4 param_1)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int iVar4;
  int iVar5;
  int *in_FS_OFFSET;
  bool bVar6;
  undefined4 *puVar7;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  undefined4 local_60;
  undefined1 local_5c [56];
  int local_24;
  int local_20;
  int local_1c;
  uint local_18;
  uint local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = (int *)0x0;
  local_6c = (int *)0x0;
  local_68 = (int *)0x0;
  local_64 = (int *)0x0;
  local_60 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_80 = (undefined1 *)0x6ac12d;
  local_8 = param_1;
  FUN_00405e38(local_5c,PTR_DAT_006cc510);
  puStack_84 = &LAB_006ac4e8;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  puStack_90 = &LAB_006ac48f;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  local_18 = 0;
  puStack_8c = local_5c + 0x58;
  puStack_80 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCMyHistory_006ac53c,
               s_http___mc_qzone_qq_com_cgi_bin_c_006ac500);
  iVar4 = 0;
  do {
    iVar4 = iVar4 + 1;
    puVar7 = &local_c;
    FUN_0069a0c4(local_8,0x33,local_5c,puVar7,1);
    FUN_00405b74(&local_60,local_c);
    FUN_005e5b04(local_60,&local_10);
    if (local_10 != (int *)0x0) break;
  } while (iVar4 < 4);
  iVar4 = (**(code **)(*local_10 + 0x90))();
  if (-1 < *(int *)(iVar4 + 8) + -1) {
    local_14 = 0;
    local_24 = *(int *)(iVar4 + 8);
    do {
      uVar2 = (**(code **)(*local_10 + 0x90))();
      FUN_005ecadc(uVar2,local_14,&local_64);
      uVar3 = (**(code **)(*local_64 + 0x34))(local_64,&DAT_006ac54c);
      if (extraout_EDX == 0) {
        if (9999 < uVar3) {
LAB_006ac1f7:
          uVar2 = (**(code **)(*local_10 + 0x90))();
          FUN_005ecadc(uVar2,local_14,&local_68);
          iVar4 = (**(code **)(*local_68 + 0x34))(local_68,&DAT_006ac54c);
          local_1c = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,iVar4 + -10000);
          uVar2 = (**(code **)(*local_10 + 0x90))();
          FUN_005ecadc(uVar2,local_14,&local_6c);
          uVar2 = (**(code **)(*local_6c + 0x34))(local_6c,u_harvest_006ac558);
          *(undefined4 *)(local_1c + 0x70) = uVar2;
          *(undefined4 *)(local_1c + 0x74) = extraout_EDX_00;
          uVar2 = (**(code **)(*local_10 + 0x90))();
          FUN_005ecadc(uVar2,local_14,&local_70);
          uVar2 = (**(code **)(*local_70 + 0x34))(local_70,u_scrounge_006ac56c);
          *(undefined4 *)(local_1c + 0x78) = uVar2;
          *(undefined4 *)(local_1c + 0x7c) = extraout_EDX_01;
          if (*(int *)(local_1c + 0x74) == 0) {
            if (*(int *)(local_1c + 0x70) != 0) {
LAB_006ac2a4:
              FUN_004052dc(local_1c + 0x80);
              iVar4 = 3;
              while( true ) {
                if (*(char *)(local_1c + 0x49) == '\0') {
                  if (iVar4 == 1) {
                    local_18 = 5;
                  }
                  else if (iVar4 == 2) {
                    local_18 = 8;
                  }
                  else if (iVar4 == 3) {
                    local_18 = 10;
                  }
                }
                else if (iVar4 == 1) {
                  local_18 = 8;
                }
                else if (iVar4 == 2) {
                  local_18 = 0xc;
                }
                else if (iVar4 == 3) {
                  local_18 = 0x14;
                }
                if ((int)local_18 >> 0x1f == *(int *)(local_1c + 0x74)) break;
                if ((int)local_18 >> 0x1f <= *(int *)(local_1c + 0x74)) goto LAB_006ac322;
LAB_006ac362:
                iVar4 = iVar4 + -1;
                if (iVar4 == 0) goto LAB_006ac36b;
              }
              if (*(uint *)(local_1c + 0x70) < local_18) goto LAB_006ac362;
LAB_006ac322:
              iVar5 = 1;
              do {
                if (iVar4 < iVar5) {
                  FUN_004055a4(local_1c + 0x80,&DAT_006ac594);
                }
                else {
                  FUN_004055a4(local_1c + 0x80,&DAT_006ac588);
                  *(int *)(local_1c + 0x84) = *(int *)(local_1c + 0x84) + 1;
                }
                iVar5 = iVar5 + 1;
              } while (iVar5 != 4);
LAB_006ac36b:
              if (*(int *)(local_1c + 0x80) == 0) {
                FUN_00405330(local_1c + 0x80,&DAT_006ac5a0);
              }
              FUN_0040565c(local_1c + 0x80,3);
            }
          }
          else if (0 < *(int *)(local_1c + 0x74)) goto LAB_006ac2a4;
        }
      }
      else if (-1 < extraout_EDX) goto LAB_006ac1f7;
      local_14 = local_14 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
  if (-1 < iVar4 + -1) {
    local_14 = 0;
    local_24 = iVar4;
    do {
      uVar3 = local_14;
      bVar6 = (local_14 & 0x7fffffff) == 0;
      FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + local_14 * 0x90),
                   &DAT_006ac5c8);
      if (bVar6) {
        *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x84 + uVar3 * 0x90) = 0xffffffff;
      }
      if ((0 < *(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x6c + uVar3 * 0x90)) &&
         (local_20 = FUN_006ac5d4(local_8,*(undefined4 *)
                                           (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x6c +
                                           local_14 * 0x90)), local_20 != 0)) {
        piVar1 = (int *)(local_20 + 8);
        *piVar1 = *piVar1 + 1;
        bVar6 = *piVar1 == 0;
        FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar3 * 0x90),
                     &DAT_006ac5c8);
        if (!bVar6) {
          *(int *)(local_20 + 0xc) = *(int *)(local_20 + 0xc) + 1;
        }
      }
      local_14 = local_14 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  iVar4 = iStack_94;
  *in_FS_OFFSET = (int)puVar7;
  iStack_94 = 0x6ac4a1;
  FUN_00407300(&local_10,puVar7,iVar4);
  *in_FS_OFFSET = (int)puStack_90;
  puStack_88 = &LAB_006ac4ef;
  puStack_8c = (undefined1 *)0x6ac4c1;
  FUN_00405f54(&local_70,PTR_DAT_005e53f8,4);
  puStack_8c = (undefined1 *)0x6ac4c9;
  FUN_004059e8(&local_60);
  puStack_8c = (undefined1 *)0x6ac4d7;
  FUN_00405f08(local_5c,PTR_DAT_006cc510);
  puStack_8c = (undefined1 *)0x6ac4df;
  FUN_00407300(&local_10);
  puStack_8c = (undefined1 *)0x6ac4e7;
  FUN_004052dc(&local_c);
  return;
}

