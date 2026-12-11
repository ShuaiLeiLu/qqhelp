// rea decompile_all
// name: FUN_004c153c
// address: 0x4c153c
// body: available
// range: 0x4c153c-0x4c1797 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c174e (push 0x4c1798 followed by fs-segment stack chaining); handler 0x4c1798 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c153c(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_f0 [128];
  int iVar10;
  int iVar11;
  undefined1 *puVar12;
  COLORREF CVar13;
  undefined1 *puVar14;
  undefined1 local_54 [16];
  ICONINFO local_44;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int *local_14;
  int *local_10;
  HICON local_c;
  undefined4 local_8;
  
  puVar14 = local_54 + 0x50;
  local_8 = param_1;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  FUN_0043c8ec(local_10,1);
  uVar4 = (**(code **)(*local_8 + 0x2c))();
  (**(code **)(*local_10 + 0x40))(local_10,uVar4);
  uVar4 = (**(code **)(*local_8 + 0x20))();
  (**(code **)(*local_10 + 0x34))(local_10,uVar4);
  uVar4 = (**(code **)(*local_8 + 0x20))();
  uVar5 = (**(code **)(*local_8 + 0x2c))();
  local_14 = (int *)FUN_00515d88(uVar5,uVar4);
  (**(code **)(*local_14 + 0x20))();
  uVar4 = (**(code **)(*local_14 + 0x2c))();
  FUN_0042742c(0,0,uVar4);
  puVar12 = local_54;
  FUN_0043b8dc(local_14);
  uVar4 = FUN_00436ed0();
  FUN_00510860(uVar4,puVar12,param_2);
  (**(code **)(*local_14 + 0x20))();
  uVar4 = (**(code **)(*local_14 + 0x2c))();
  FUN_0042742c(0,0,uVar4);
  puVar12 = local_54;
  uVar4 = FUN_0043b8dc(local_14);
  (**(code **)(*local_8 + 0x14))(local_8,uVar4,puVar12);
  cVar3 = FUN_0043b9c8(local_8);
  if (cVar3 != '\a') {
    FUN_0043c8ec(local_8,7);
    cVar3 = FUN_0050b4d0(local_8,&local_18,&local_28);
    if (cVar3 != '\0') {
      iVar6 = (**(code **)(*local_8 + 0x20))();
      if (-1 < iVar6 + -1) {
        iVar9 = 0;
        local_30 = iVar6;
        do {
          local_20 = local_28 * iVar9 + local_18;
          iVar6 = (**(code **)(*local_8 + 0x2c))();
          if (-1 < iVar6 + -1) {
            iVar8 = 0;
            do {
              piVar1 = (int *)(local_20 + iVar8 * 4);
              if (*piVar1 == 0xff00ff) {
                *(undefined1 *)((int)piVar1 + 3) = 0;
              }
              else {
                *(undefined1 *)((int)piVar1 + 3) = 0xff;
              }
              iVar8 = iVar8 + 1;
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
          }
          iVar9 = iVar9 + 1;
          local_30 = local_30 + -1;
        } while (local_30 != 0);
      }
    }
  }
  cVar3 = FUN_0050b4d0(local_8,&local_18,&local_28);
  if (cVar3 != '\0') {
    cVar3 = FUN_0050b4d0(local_14,&local_1c,&local_2c);
    if (cVar3 != '\0') {
      iVar6 = (**(code **)(*local_8 + 0x20))();
      if (-1 < iVar6 + -1) {
        iVar9 = 0;
        local_30 = iVar6;
        do {
          local_20 = local_28 * iVar9 + local_18;
          local_24 = local_2c * iVar9 + local_1c;
          iVar6 = (**(code **)(*local_8 + 0x2c))();
          if (-1 < iVar6 + -1) {
            iVar8 = 0;
            do {
              puVar2 = (undefined4 *)(local_20 + iVar8 * 4);
              *(undefined4 *)(local_24 + iVar8 * 4) = *puVar2;
              if (*(char *)((int)puVar2 + 3) == '\0') {
                CVar13 = 0xffffff;
                iVar10 = iVar8;
                iVar11 = iVar9;
                FUN_0043b8dc(local_10);
                pHVar7 = (HDC)FUN_00436ed0();
                SetPixelV(pHVar7,iVar10,iVar11,CVar13);
              }
              else {
                CVar13 = 0;
                iVar10 = iVar8;
                iVar11 = iVar9;
                FUN_0043b8dc(local_10);
                pHVar7 = (HDC)FUN_00436ed0();
                SetPixelV(pHVar7,iVar10,iVar11,CVar13);
              }
              iVar8 = iVar8 + 1;
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
          }
          iVar9 = iVar9 + 1;
          local_30 = local_30 + -1;
        } while (local_30 != 0);
      }
    }
  }
  uVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_f0 + 0x84;
  local_44.fIcon = -1;
  local_44.hbmColor = (HBITMAP)(**(code **)(*local_14 + 100))();
  local_44.hbmMask = (HBITMAP)(**(code **)(*local_10 + 100))();
  local_c = CreateIconIndirect(&local_44);
  *in_FS_OFFSET = uVar4;
  FUN_00414340(&local_10,uVar4,puVar14);
  FUN_00414340(&local_14);
  return;
}

