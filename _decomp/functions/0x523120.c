// rea decompile_all
// name: FUN_00523120
// address: 0x523120
// body: available
// range: 0x523120-0x5234cd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x523143 (push 0x5234ce followed by fs-segment stack chaining); handler 0x5234ce lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00523120(int *param_1,LPCSTR param_2,char param_3,uint param_4,UINT param_5,int *param_6,
                 int param_7)

{
  byte *pbVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  tagRECT *ptVar10;
  COLORREF CVar11;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  tagRECT local_48;
  int local_38;
  undefined4 local_34;
  undefined1 local_2d;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  char local_5;
  
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  local_4c = 0;
  puStack_60 = &LAB_005234ce;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  local_5 = param_3;
  uVar4 = FUN_0055aa68(param_6,1);
  uVar5 = FUN_0055aa54(param_6,1);
  local_c = (int *)FUN_00515d88(uVar5,uVar4);
  iVar6 = FUN_0043b8dc(param_1);
  uVar4 = *(undefined4 *)(iVar6 + 0xc);
  iVar6 = FUN_0043b8dc(local_c);
  (**(code **)(**(int **)(iVar6 + 0xc) + 8))(*(int **)(iVar6 + 0xc),uVar4);
  CVar11 = 0;
  FUN_0043b8dc(local_c);
  pHVar7 = (HDC)FUN_00436ed0();
  SetTextColor(pHVar7,CVar11);
  CVar11 = 0xffffff;
  FUN_0043b8dc(local_c);
  pHVar7 = (HDC)FUN_00436ed0();
  SetBkColor(pHVar7,CVar11);
  uVar4 = (**(code **)(*local_c + 0x20))();
  ptVar10 = &local_48;
  uVar5 = (**(code **)(*local_c + 0x2c))();
  FUN_00407b64(0,0,uVar5,ptVar10,uVar4);
  if (*(char *)(param_7 + 8) == '\0') {
    FUN_0043b8dc(local_c);
    uVar4 = FUN_00436ed0();
    FUN_004054d4(&local_4c,param_2);
    FUN_00510dcc(uVar4,local_4c,&local_48,param_5);
  }
  else {
    ptVar10 = &local_48;
    iVar6 = FUN_0040ddbc(param_2);
    FUN_0043b8dc(local_c);
    pHVar7 = (HDC)FUN_00436ed0();
    DrawTextA(pHVar7,param_2,iVar6,ptVar10,param_5);
  }
  iVar6 = (**(code **)(*local_c + 0x20))();
  iVar6 = iVar6 + -1;
  local_10 = (**(code **)(*local_c + 0x2c))();
  local_10 = local_10 + -1;
  iVar8 = (**(code **)(*param_1 + 0x20))();
  if (iVar8 + -1 < param_6[1] + iVar6) {
    iVar6 = (**(code **)(*param_1 + 0x20))();
    iVar6 = (iVar6 + -1) - param_6[1];
  }
  iVar8 = (**(code **)(*param_1 + 0x2c))();
  if (iVar8 + -1 < *param_6 + local_10) {
    iVar8 = (**(code **)(*param_1 + 0x2c))();
    local_10 = (iVar8 + -1) - *param_6;
  }
  if (param_6[1] < 0) {
    iVar8 = -param_6[1];
  }
  else {
    iVar8 = 0;
  }
  if (*param_6 < 0) {
    local_14 = -*param_6;
  }
  else {
    local_14 = 0;
  }
  local_2d = 0xff;
  local_34 = param_4;
  cVar3 = FUN_0050b4d0(local_c,&local_18,&local_28);
  if (cVar3 != '\0') {
    cVar3 = FUN_0050b4d0(param_1,&local_1c,&local_2c);
    if (cVar3 != '\0') {
      if (local_5 == '\0') {
        if (iVar8 <= iVar6) {
          local_38 = (iVar6 - iVar8) + 1;
          do {
            local_20 = local_28 * iVar8 + local_18;
            local_24 = (param_6[1] + iVar8) * local_2c + local_1c;
            if (local_14 <= local_10) {
              iVar9 = (local_10 - local_14) + 1;
              iVar6 = local_14;
              do {
                if ((*(int *)(local_20 + iVar6 * 4) != 0xffffff) &&
                   (*(int *)(local_20 + iVar6 * 4) != -1)) {
                  pbVar1 = (byte *)(local_24 + (*param_6 + iVar6) * 4);
                  pbVar1[2] = (byte)(((uint)pbVar1[2] - (local_34 & 0xff)) *
                                     (uint)*(byte *)(local_20 + 2 + iVar6 * 4) +
                                     (local_34 & 0xff) * 0x100 >> 8);
                  pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)local_34._1_1_) *
                                     (uint)*(byte *)(local_20 + 1 + iVar6 * 4) +
                                     (uint)local_34._1_1_ * 0x100 >> 8);
                  *pbVar1 = (byte)(((uint)*pbVar1 - (uint)local_34._2_1_) *
                                   (uint)*(byte *)(local_20 + iVar6 * 4) +
                                   (uint)local_34._2_1_ * 0x100 >> 8);
                  pbVar1[3] = 0xff;
                }
                iVar6 = iVar6 + 1;
                iVar9 = iVar9 + -1;
              } while (iVar9 != 0);
            }
            iVar8 = iVar8 + 1;
            local_38 = local_38 + -1;
          } while (local_38 != 0);
        }
      }
      else if (iVar8 <= iVar6) {
        local_38 = (iVar6 - iVar8) + 1;
        do {
          local_20 = local_28 * iVar8 + local_18;
          local_24 = (param_6[1] + iVar8) * local_2c + local_1c;
          if (local_14 <= local_10) {
            iVar9 = (local_10 - local_14) + 1;
            iVar6 = local_14;
            do {
              if ((*(int *)(local_20 + iVar6 * 4) != 0xffffff) &&
                 (*(int *)(local_20 + iVar6 * 4) != -1)) {
                pbVar1 = (byte *)(local_24 + (*param_6 + iVar6) * 4);
                pbVar1[2] = (byte)(((uint)pbVar1[2] - (local_34 & 0xff)) *
                                   (uint)*(byte *)(local_20 + 2 + iVar6 * 4) +
                                   (local_34 & 0xff) * 0x100 >> 8);
                pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)local_34._1_1_) *
                                   (uint)*(byte *)(local_20 + 1 + iVar6 * 4) +
                                   (uint)local_34._1_1_ * 0x100 >> 8);
                *pbVar1 = (byte)(((uint)*pbVar1 - (uint)local_34._2_1_) *
                                 (uint)*(byte *)(local_20 + iVar6 * 4) +
                                 (uint)local_34._2_1_ * 0x100 >> 8);
                pbVar1[3] = 0xff;
              }
              iVar6 = iVar6 + 1;
              iVar9 = iVar9 + -1;
            } while (iVar9 != 0);
          }
          iVar8 = iVar8 + 1;
          local_38 = local_38 + -1;
        } while (local_38 != 0);
        local_38 = 0;
      }
    }
  }
  FUN_00414340(&local_c);
  puVar2 = puStack_5c;
  *in_FS_OFFSET = uStack_64;
  puStack_5c = &LAB_005234d5;
  puStack_60 = (undefined1 *)0x5234cd;
  FUN_004052dc(&local_4c,uStack_64,puVar2);
  return;
}

