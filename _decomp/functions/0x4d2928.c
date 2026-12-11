// rea decompile_all
// name: FUN_004d2928
// address: 0x4d2928
// body: available
// range: 0x4d2928-0x4d2bcb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d2928(int param_1,int *param_2,int param_3,int *param_4,undefined1 param_5,int param_6,
                 int param_7,undefined4 param_8,undefined4 param_9,int param_10,int param_11)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  HDC pHVar4;
  int cy;
  int cx;
  HDC pHVar5;
  int iVar6;
  LONG x;
  LONG y;
  undefined4 uVar7;
  DWORD DVar8;
  undefined4 uVar9;
  tagRECT local_30;
  int local_20;
  int local_1c;
  int local_10;
  int local_c;
  int *local_8;
  
  local_c = param_3;
  local_8 = param_2;
  iVar2 = (**(code **)(*param_2 + 0x2c))();
  if (iVar2 != 0) {
    cVar1 = FUN_004673b4(param_1);
    if ((cVar1 != '\0') && (-1 < param_10)) {
      iVar2 = *(int *)(param_1 + 0x34) / param_6;
      if (param_6 <= param_7) {
        param_7 = param_6 + -1;
      }
      FUN_0042742c(local_c,param_11,local_c + iVar2,&local_20,param_11 + *(int *)(param_1 + 0x30));
      FUN_0042742c(0,0,iVar2,&local_30,*(undefined4 *)(param_1 + 0x30));
      *param_4 = iVar2;
      param_4[1] = *(int *)(param_1 + 0x30);
      OffsetRect(&local_30,iVar2 * param_7,0);
      local_10 = 0;
      cVar1 = FUN_00404544(param_1,PTR_PTR_004d274c);
      if (cVar1 == '\0') {
        cVar1 = FUN_00404544(param_1,DAT_007750d8);
        if (cVar1 == '\0') {
          local_10 = FUN_00515d88(*(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x30));
          DVar8 = 0xcc0020;
          iVar2 = local_20;
          iVar6 = local_1c;
          FUN_0043b8dc(local_8);
          pHVar4 = (HDC)FUN_00436ed0();
          cy = FUN_0055aa68(&local_30,0);
          cx = FUN_0055aa54(&local_30,0);
          x = local_30.left;
          y = local_30.top;
          FUN_0043b8dc(local_10);
          pHVar5 = (HDC)FUN_00436ed0();
          BitBlt(pHVar5,x,y,cx,cy,pHVar4,iVar2,iVar6,DVar8);
          uVar9 = 0;
          uVar7 = 1;
          uVar3 = FUN_0043b8dc(local_10);
          FUN_00467e90(param_1,uVar3,0,uVar7,param_10,uVar9);
          DVar8 = 0xcc0020;
          FUN_0043b8dc(local_10);
          pHVar4 = (HDC)FUN_00436ed0();
          iVar2 = FUN_0055aa68(&local_30,0);
          iVar6 = FUN_0055aa54(&local_30,0);
          FUN_0043b8dc(local_8);
          pHVar5 = (HDC)FUN_00436ed0();
          BitBlt(pHVar5,local_20,local_1c,iVar6,iVar2,pHVar4,local_30.left,local_30.top,DVar8);
        }
        else if (*(char *)(param_1 + 0x80) == '\0') {
          local_10 = FUN_00515d88(*(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x30));
          FUN_004d4984(param_1,param_10,local_10);
          if (local_10 != 0) {
            FUN_005135c4(&local_20,&local_30,local_8,param_5,param_9,param_8,0,PTR_DAT_00786d20,
                         local_10);
          }
        }
        else {
          iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x68));
          if (param_10 < iVar2) {
            if (*(int *)(*(int *)(param_1 + 0x68) + param_10 * 4) == 0) {
              uVar3 = FUN_004d3d40(*(undefined4 *)(param_1 + 0x7c),param_10,
                                   *(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x30));
              *(undefined4 *)(*(int *)(param_1 + 0x68) + param_10 * 4) = uVar3;
            }
            FUN_005135c4(&local_20,&local_30,local_8,param_5,param_9,param_8,0,PTR_DAT_00786d20,
                         *(undefined4 *)(*(int *)(param_1 + 0x68) + param_10 * 4));
          }
        }
      }
      else {
        local_10 = FUN_004d3d40(param_1,param_10,*(undefined4 *)(param_1 + 0x34),
                                *(undefined4 *)(param_1 + 0x30));
        if (local_10 != 0) {
          FUN_005135c4(&local_20,&local_30,local_8,param_5,param_9,param_8,0,PTR_DAT_00786d20,
                       local_10);
        }
      }
      if (local_10 != 0) {
        FUN_00414340(&local_10);
      }
    }
  }
  return;
}

