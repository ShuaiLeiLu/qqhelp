// rea decompile_all
// name: FUN_004dcd20
// address: 0x4dcd20
// body: available
// range: 0x4dcd20-0x4dd041 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_004dcd20(int *param_1,char param_2,int param_3,char param_4,undefined4 *param_5,
                  int param_6,int param_7)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  uint uVar5;
  int extraout_ECX;
  char extraout_DL;
  char cVar6;
  undefined4 extraout_EDX;
  undefined4 uVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined4 uStack_28;
  
  cVar6 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00404724();
    param_3 = extraout_ECX;
    cVar6 = extraout_DL;
  }
  if (param_3 == 0) goto LAB_004dd013;
  if (param_4 == '\0') {
    cVar2 = FUN_00404544(param_1,PTR_PTR_004d5874);
    if (cVar2 == '\0') goto LAB_004dcd62;
  }
  else {
LAB_004dcd62:
    cVar2 = FUN_00404544(param_1,PTR_PTR_004d5964);
    if (cVar2 == '\0') {
      cVar2 = FUN_00404544(param_1,PTR_PTR_004d5b44);
      if ((cVar2 == '\0') && (bVar8 = *(int *)PTR_DAT_007876b8 == 0, !bVar8)) {
        FUN_004056e8(param_5[1],s_DIALOG_004dd04c);
        if (!bVar8) {
          if (param_7 == 0) {
            (**(code **)PTR_DAT_00786bf4)();
          }
          else if ((*(int *)(param_7 + 0x50) != 10) || (*(int *)PTR_DAT_00786a64 < 6)) {
            if (*(int *)(param_7 + 0x44) == 0) {
              (**(code **)PTR_DAT_00786bf4)();
            }
            else {
              cVar2 = FUN_0055afe0(*(undefined4 *)(param_7 + 0x44),s_UseXPThemes_004dd060);
              if (cVar2 == '\0') {
                (**(code **)PTR_DAT_00786bf4)();
              }
            }
          }
        }
      }
    }
  }
  param_1[0x15] = param_3;
  param_1[0x29] = -1;
  param_1[0x1c] = 0;
  param_1[0x16] = param_6;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  if (param_7 == 0) {
    *(undefined1 *)((int)param_1 + 0x69) = 1;
    (**(code **)(*param_1 + 0x14))();
    iVar4 = FUN_00404568(param_1[0x1b],PTR_PTR_0056b50c);
    if (param_5[1] != 0) {
      FUN_0056e244(param_1[0x1b],param_5[1]);
    }
    *(undefined4 *)(param_1[0x1b] + 0x44) = *param_5;
    if (*(int *)(param_1[0x1b] + 0x44) != 0) {
      cVar2 = FUN_0055afe0(*(undefined4 *)(param_1[0x1b] + 0x44),s_PanelBorder_004dd074);
      if (cVar2 != '\0') {
        FUN_0056e244(param_1[0x1b],s_TRANSPARENT_004dd088);
      }
    }
    uVar7 = *param_5;
    iVar1 = param_1[0x1b];
    *(undefined4 *)(iVar1 + 0x48) = uVar7;
    FUN_0056e0fc(iVar1,CONCAT31((int3)((uint)uVar7 >> 8),*(undefined1 *)(param_5 + 2)) ^ 1);
    FUN_0056e0d8(param_1[0x1b],
                 CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)((int)param_5 + 9)) ^ 1);
    if (-1 < (int)param_5[6]) {
      FUN_00570700(*(undefined4 *)(iVar4 + 0x84),param_5[6]);
    }
    if (-1 < (int)param_5[4]) {
      FUN_00570700(*(undefined4 *)(iVar4 + 0x88),param_5[4]);
    }
    if (-1 < (int)param_5[5]) {
      FUN_00570744(*(undefined4 *)(iVar4 + 0x84),param_5[5]);
    }
    if (-1 < (int)param_5[3]) {
      FUN_00570744(*(undefined4 *)(iVar4 + 0x88),param_5[3]);
    }
  }
  else {
    param_1[0x1b] = param_7;
  }
  if ((*PTR_PTR_00787098 == '\0') && (*(char *)(param_1[0x1b] + 0xc) == '\0')) {
    uVar7 = 0;
  }
  else {
    uVar7 = 1;
  }
  FUN_0056e0fc(param_1[0x1b],uVar7);
  if (*(char *)((int)param_1 + 0x69) != '\0') {
    *(undefined4 *)(param_1[0x1b] + 0x50) = 0xe7;
  }
  if (*(int *)(param_1[0x1b] + 8) == 0) {
    if (param_5[1] == 0) {
      FUN_0056e244(param_1[0x1b],&DAT_004dd09c);
    }
    else {
      FUN_0056e244(param_1[0x1b],param_5[1]);
    }
  }
  (**(code **)(*param_1 + 8))();
  *(undefined1 *)((int)param_1 + 0x5d) = 0;
  *(undefined1 *)(param_1 + 1) = DAT_0078cb74;
  FUN_004d7828(param_1,param_3,param_4);
  if (*(int *)(param_1[0x1b] + 0x44) == 0) {
    *(undefined1 *)(param_1 + 0x2c) = 0;
    goto LAB_004dd013;
  }
  param_1[0x10] = *(int *)(*(int *)(param_1[0x1b] + 0x44) + 0x50);
  cVar2 = FUN_00404544(*(undefined4 *)(param_1[0x1b] + 0x44),PTR_LAB_00444034);
  if (cVar2 == '\0') {
LAB_004dcfdb:
    uVar3 = 0;
  }
  else {
    uVar5 = GetWindowLongA((HWND)param_1[0x15],-0x10);
    if ((uVar5 & 4) == 4) goto LAB_004dcfdb;
    uVar3 = 1;
  }
  *(undefined1 *)(param_1 + 0x2c) = uVar3;
  iVar4 = *(int *)(param_1[0x1b] + 0x44);
  cVar2 = FUN_00404544(iVar4,PTR_PTR_0048d6f0);
  if (cVar2 == '\0') {
    *(uint *)(iVar4 + 0x50) = *(uint *)(iVar4 + 0x50) | _DAT_004dd0a4;
  }
LAB_004dd013:
  *(undefined1 *)(param_1 + 0x30) = 0;
  (**(code **)*param_1)();
  if (cVar6 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_28;
  }
  return param_1;
}

