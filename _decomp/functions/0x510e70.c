// rea decompile_all
// name: FUN_00510e70
// address: 0x510e70
// body: available
// range: 0x510e70-0x5113ca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x510eb8 (push 0x5113cb followed by fs-segment stack chaining); handler 0x5113cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00510e70(int *param_1,LPCSTR param_2,int *param_3,int *param_4,uint param_5,int param_6,
                 uint param_7,UINT param_8)

{
  byte *pbVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  HDC pHVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  int aiStackY_184c [1507];
  LPCSTR pCVar9;
  tagRECT *ptVar10;
  undefined8 uVar11;
  undefined1 *puVar12;
  UINT UVar13;
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined1 local_80 [16];
  tagRECT local_70;
  int local_60;
  int local_5c [3];
  tagRECT local_50;
  int local_40;
  int local_3c [4];
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int *local_8;
  
  bVar8 = 0;
  puStack_a4 = (undefined1 *)(local_3c + 0xe);
  local_94 = 0;
  local_90 = 0;
  local_8c = 0;
  local_88 = 0;
  local_84 = 0;
  local_40 = *param_3;
  local_3c[0] = param_3[1];
  local_3c[1] = param_3[2];
  local_3c[2] = param_3[3];
  puStack_a8 = &LAB_005113cb;
  uStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ac;
  local_8 = param_1;
  FUN_00407c24(&local_40,1,1);
  local_50.left = local_40;
  local_5c[(uint)bVar8 * -2 + 4] = local_3c[(uint)bVar8 * -2];
  local_5c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 5] =
       local_3c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
  (local_5c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 5)[(uint)bVar8 * -2 + 1] =
       (local_3c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
  local_28 = param_5;
  InflateRect(&local_50,param_6 + 4,param_6 + 4);
  if (*param_4 != 0) {
    iVar3 = (**(code **)(*(int *)*param_4 + 0x2c))();
    iVar4 = FUN_0055aa54(&local_50,0);
    if (iVar3 == iVar4) {
      iVar3 = (**(code **)(*(int *)*param_4 + 0x20))();
      iVar4 = FUN_0055aa68(&local_50,0);
      if (iVar3 == iVar4) goto LAB_005111f9;
    }
  }
  if (*param_4 == 0) {
    iVar3 = FUN_0043b30c(PTR_LAB_00434d90,1);
    *param_4 = iVar3;
  }
  FUN_0043c8ec(*param_4,3);
  uVar5 = FUN_0055aa54(&local_50,1);
  (**(code **)(*(int *)*param_4 + 0x40))((int *)*param_4,uVar5);
  uVar5 = FUN_0055aa68(&local_50,1);
  (**(code **)(*(int *)*param_4 + 0x34))((int *)*param_4,uVar5);
  iVar3 = FUN_0043b8dc(*param_4);
  FUN_0043652c(*(undefined4 *)(iVar3 + 0x14),0xffffff);
  uVar5 = (**(code **)(*(int *)*param_4 + 0x20))();
  uVar11 = CONCAT44(uVar5,local_80);
  uVar5 = (**(code **)(*(int *)*param_4 + 0x2c))();
  FUN_00407b64(0,0,uVar5,uVar11);
  puVar12 = local_80;
  uVar5 = FUN_0043b8dc(*param_4);
  FUN_00436904(uVar5,puVar12);
  iVar3 = FUN_0043b8dc(local_8);
  uVar5 = *(undefined4 *)(iVar3 + 0xc);
  iVar3 = FUN_0043b8dc(*param_4);
  (**(code **)(**(int **)(iVar3 + 0xc) + 8))(*(int **)(iVar3 + 0xc),uVar5);
  iVar3 = FUN_0043b8dc(*param_4);
  FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),0);
  iVar3 = FUN_0043b8dc(*param_4);
  FUN_00436648(*(undefined4 *)(iVar3 + 0x14),1);
  iVar3 = FUN_0055aa68(&local_40,0);
  uVar11 = CONCAT44(iVar3 + param_6 + 4,&local_60);
  iVar3 = FUN_0055aa54(&local_40,0);
  FUN_00407b64(param_6 + 4,param_6 + 4,iVar3 + param_6 + 4,uVar11);
  if ((param_7 & 1) == 1) {
    FUN_00407b64(local_60 + -1,local_5c[0],local_5c[1] + -1,&local_70,local_5c[2]);
    ptVar10 = &local_70;
    UVar13 = param_8;
    FUN_004054d4(&local_84,param_2);
    iVar3 = FUN_0040559c(local_84);
    pCVar9 = param_2;
    FUN_0043b8dc(*param_4);
    pHVar6 = (HDC)FUN_00436ed0();
    DrawTextA(pHVar6,pCVar9,iVar3,ptVar10,UVar13);
  }
  if ((param_7 & 2) == 2) {
    FUN_00407b64(local_60,local_5c[0] + -1,local_5c[1],&local_70,local_5c[2] + -1);
    ptVar10 = &local_70;
    UVar13 = param_8;
    FUN_004054d4(&local_88,param_2);
    iVar3 = FUN_0040559c(local_88);
    pCVar9 = param_2;
    FUN_0043b8dc(*param_4);
    pHVar6 = (HDC)FUN_00436ed0();
    DrawTextA(pHVar6,pCVar9,iVar3,ptVar10,UVar13);
  }
  if ((param_7 & 4) == 4) {
    FUN_00407b64(local_60 + 1,local_5c[0],local_5c[1] + 1,&local_70,local_5c[2]);
    ptVar10 = &local_70;
    UVar13 = param_8;
    FUN_004054d4(&local_8c,param_2);
    iVar3 = FUN_0040559c(local_8c);
    pCVar9 = param_2;
    FUN_0043b8dc(*param_4);
    pHVar6 = (HDC)FUN_00436ed0();
    DrawTextA(pHVar6,pCVar9,iVar3,ptVar10,UVar13);
  }
  if ((param_7 & 8) == 8) {
    FUN_00407b64(local_60,local_5c[0] + 1,local_5c[1],&local_70,local_5c[2] + 1);
    ptVar10 = &local_70;
    UVar13 = param_8;
    FUN_004054d4(&local_90,param_2);
    iVar3 = FUN_0040559c(local_90);
    pCVar9 = param_2;
    FUN_0043b8dc(*param_4);
    pHVar6 = (HDC)FUN_00436ed0();
    DrawTextA(pHVar6,pCVar9,iVar3,ptVar10,UVar13);
  }
  local_70.left = local_60;
  *(int *)(local_80 + (uint)bVar8 * -8 + 0x14) = local_5c[(uint)bVar8 * -2];
  *(int *)(local_80 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 0x18) =
       local_5c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
  *(int *)((int)(local_80 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 0x18) + ((uint)bVar8 * -2 + 1) * 4
          ) = (local_5c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
  ptVar10 = &local_70;
  FUN_004054d4(&local_94,param_2);
  iVar3 = FUN_0040559c(local_94);
  FUN_0043b8dc(*param_4);
  pHVar6 = (HDC)FUN_00436ed0();
  DrawTextA(pHVar6,param_2,iVar3,ptVar10,param_8);
  FUN_00511624(*param_4);
LAB_005111f9:
  if (*param_4 != 0) {
    cVar2 = FUN_0050b4d0(*param_4,&local_14,&local_20);
    if (cVar2 != '\0') {
      cVar2 = FUN_0050b4d0(local_8,&local_c,&local_1c);
      if (cVar2 != '\0') {
        iVar3 = (**(code **)(*(int *)*param_4 + 0x20))();
        if (-1 < iVar3 + -1) {
          local_24 = 0;
          local_2c = iVar3;
          do {
            iVar3 = ((local_3c[0] + local_24) - param_6) + -4;
            if (-1 < iVar3) {
              iVar4 = (**(code **)(*local_8 + 0x20))();
              if (iVar3 < iVar4) {
                local_10 = (((local_3c[0] + local_24) - param_6) + -4) * local_1c + local_c;
                local_18 = local_20 * local_24 + local_14;
                iVar3 = (**(code **)(*(int *)*param_4 + 0x2c))();
                if (-1 < iVar3 + -1) {
                  iVar4 = 0;
                  local_3c[3] = iVar3;
                  do {
                    if ((*(char *)(local_18 + iVar4) != -1) &&
                       (iVar3 = ((local_40 + iVar4) - param_6) + -4, -1 < iVar3)) {
                      iVar7 = (**(code **)(*local_8 + 0x2c))();
                      if (iVar3 < iVar7) {
                        bVar8 = *(byte *)(local_18 + iVar4);
                        pbVar1 = (byte *)(local_10 + -0x10 + ((local_40 + iVar4) - param_6) * 4);
                        pbVar1[3] = pbVar1[3] +
                                    (char)((0xff - (uint)pbVar1[3]) * (0xff - (uint)bVar8) >> 8);
                        pbVar1[2] = (byte)((0xff - (uint)bVar8) * (local_28 & 0xff) +
                                           (uint)pbVar1[2] * (uint)bVar8 >> 8);
                        pbVar1[1] = (byte)((0xff - (uint)bVar8) * (local_28 >> 8 & 0xff) +
                                           (uint)pbVar1[1] * (uint)bVar8 >> 8);
                        *pbVar1 = (byte)((0xff - (uint)bVar8) * (local_28 >> 0x10 & 0xff) +
                                         (uint)*pbVar1 * (uint)bVar8 >> 8);
                      }
                    }
                    iVar4 = iVar4 + 1;
                    local_3c[3] = local_3c[3] + -1;
                  } while (local_3c[3] != 0);
                }
              }
            }
            local_24 = local_24 + 1;
            local_2c = local_2c + -1;
          } while (local_2c != 0);
        }
      }
    }
  }
  puVar12 = puStack_a4;
  *in_FS_OFFSET = uStack_ac;
  puStack_a4 = &LAB_005113d2;
  puStack_a8 = (undefined1 *)0x5113ca;
  FUN_00405300(&local_94,5,puVar12);
  return;
}

