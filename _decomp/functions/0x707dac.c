// rea decompile_all
// name: FUN_00707dac
// address: 0x707dac
// body: available
// range: 0x707dac-0x7081b5 inclusive
// range: 0x7081c0-0x708211 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x707dff (push 0x708212 followed by fs-segment stack chaining); handler 0x708212 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x707e0d (push 0x7081b6 followed by fs-segment stack chaining); handler 0x7081b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00707dac(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar3;
  int iVar4;
  int *in_FS_OFFSET;
  bool bVar5;
  undefined4 *puVar6;
  int iStack_b8;
  undefined1 *puStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_24;
  int local_20;
  uint local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_90 = (int *)0x0;
  local_94 = (int *)0x0;
  local_88 = (int *)0x0;
  local_8c = (int *)0x0;
  local_80 = (int *)0x0;
  local_84 = (int *)0x0;
  local_7c = (int *)0x0;
  local_78 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_a4 = (undefined1 *)0x707df4;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_a8 = &LAB_00708212;
  puStack_ac = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_ac;
  puStack_b4 = &LAB_007081b6;
  iStack_b8 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_b8;
  local_1c = 0;
  local_18 = 0;
  puStack_b0 = local_74 + 0x70;
  puStack_a4 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMyHistory_00708280,
               s_http___farm_qzone_qq_com_cgi_bin_00708228);
  local_6c = *(undefined4 *)(param_1 + 0x20);
  local_68 = *(undefined4 *)(param_1 + 0x24);
  local_64 = *(undefined4 *)(param_1 + 0x28);
  local_60 = *(undefined4 *)(param_1 + 0x2c);
  iVar3 = 0;
  do {
    iVar3 = iVar3 + 1;
    puVar6 = &local_8;
    FUN_006ebda4(param_1,0x37,local_74,puVar6,1);
    FUN_00405b74(&local_78,local_8);
    FUN_005e5b04(local_78,&local_c);
    if (local_c != (int *)0x0) break;
  } while (iVar3 < 4);
  (**(code **)(*local_c + 0x24))(local_c,u_repertory_00708290,&local_7c);
  iVar3 = (**(code **)(*local_7c + 0x90))();
  if (-1 < *(int *)(iVar3 + 8) + -1) {
    local_10 = 0;
    local_24 = *(int *)(iVar3 + 8);
    do {
      (**(code **)(*local_c + 0x24))(local_c,u_repertory_00708290,&local_84);
      uVar2 = (**(code **)(*local_84 + 0x90))();
      FUN_005ecadc(uVar2,local_10,&local_80);
      uVar2 = (**(code **)(*local_80 + 0x34))(local_80,&DAT_007082a8);
      local_14 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar2);
      if (local_14 != 0) {
        (**(code **)(*local_c + 0x24))(local_c,u_repertory_00708290,&local_8c);
        uVar2 = (**(code **)(*local_8c + 0x90))();
        FUN_005ecadc(uVar2,local_10,&local_88);
        uVar2 = (**(code **)(*local_88 + 0x34))(local_88,u_harvestNumber_007082b4);
        *(undefined4 *)(local_14 + 0x138) = uVar2;
        *(undefined4 *)(local_14 + 0x13c) = extraout_EDX;
        (**(code **)(*local_c + 0x24))(local_c,u_repertory_00708290,&local_94);
        uVar2 = (**(code **)(*local_94 + 0x90))();
        FUN_005ecadc(uVar2,local_10,&local_90);
        uVar2 = (**(code **)(*local_90 + 0x34))(local_90,u_scroungeNumber_007082d4);
        *(undefined4 *)(local_14 + 0x140) = uVar2;
        *(undefined4 *)(local_14 + 0x144) = extraout_EDX_00;
        if (*(int *)(local_14 + 0x13c) == 0) {
          if (*(int *)(local_14 + 0x138) != 0) {
LAB_00707fc1:
            FUN_004052dc(local_14 + 0x148);
            iVar3 = 3;
            while( true ) {
              if (iVar3 == 1) {
                local_1c = *(int *)(local_14 + 0x58) * *(int *)(local_14 + 0x5c) * 3;
                local_18 = (int)local_1c >> 0x1f;
              }
              else if (iVar3 == 2) {
                local_1c = *(int *)(local_14 + 0x58) * *(int *)(local_14 + 0x5c) * 7;
                local_18 = (int)local_1c >> 0x1f;
              }
              else if (iVar3 == 3) {
                local_1c = *(int *)(local_14 + 0x58) * *(int *)(local_14 + 0x5c) * 0xb;
                local_18 = (int)local_1c >> 0x1f;
              }
              *(undefined4 *)(local_14 + 0x14c) = 0;
              if (*(int *)(local_14 + 0x13c) == local_18) break;
              if (local_18 <= *(int *)(local_14 + 0x13c)) goto LAB_00708052;
LAB_00708092:
              iVar3 = iVar3 + -1;
              if (iVar3 == 0) goto LAB_0070809b;
            }
            if (*(uint *)(local_14 + 0x138) < local_1c) goto LAB_00708092;
LAB_00708052:
            iVar4 = 1;
            do {
              if (iVar3 < iVar4) {
                FUN_004055a4(local_14 + 0x148,&DAT_00708308);
              }
              else {
                FUN_004055a4(local_14 + 0x148,&DAT_007082fc);
                *(int *)(local_14 + 0x14c) = *(int *)(local_14 + 0x14c) + 1;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 != 4);
LAB_0070809b:
            if (*(int *)(local_14 + 0x148) == 0) {
              FUN_00405330(local_14 + 0x148,&DAT_00708314);
            }
            FUN_0040565c(local_14 + 0x148,3);
          }
        }
        else if (0 < *(int *)(local_14 + 0x13c)) goto LAB_00707fc1;
      }
      local_10 = local_10 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
  if (-1 < iVar3 + -1) {
    bVar5 = iVar3 == 0;
    local_10 = 0;
    local_24 = iVar3;
    do {
      iVar3 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + local_10 * 4);
      FUN_004056e8(*(undefined4 *)(iVar3 + 0x148),&DAT_0070833c);
      if (bVar5) {
        *(undefined4 *)(iVar3 + 0x14c) = 0xffffffff;
      }
      iVar3 = *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + local_10 * 4) + 0x134);
      if ((0 < iVar3) && (local_20 = FUN_00708768(DAT_0078dc08,iVar3), local_20 != 0)) {
        piVar1 = (int *)(local_20 + 8);
        *piVar1 = *piVar1 + 1;
        bVar5 = *piVar1 == 0;
        FUN_004056e8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + local_10 * 4) + 0x148),
                     &DAT_0070833c);
        if (!bVar5) {
          *(int *)(local_20 + 0xc) = *(int *)(local_20 + 0xc) + 1;
        }
      }
      local_10 = local_10 + 1;
      local_24 = local_24 + -1;
      bVar5 = local_24 == 0;
    } while (!bVar5);
  }
  iVar3 = iStack_b8;
  *in_FS_OFFSET = (int)puVar6;
  iStack_b8 = 0x7081c8;
  FUN_00407300(&local_c,puVar6,iVar3);
  *in_FS_OFFSET = (int)puStack_b4;
  puStack_ac = &LAB_00708219;
  puStack_b0 = (undefined1 *)0x7081eb;
  FUN_00405f54(&local_94,PTR_DAT_005e53f8,7);
  puStack_b0 = (undefined1 *)0x7081f3;
  FUN_004059e8(&local_78);
  puStack_b0 = (undefined1 *)0x708201;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_b0 = (undefined1 *)0x708209;
  FUN_00407300(&local_c);
  puStack_b0 = (undefined1 *)0x708211;
  FUN_004052dc(&local_8);
  return;
}

