// rea decompile_all
// name: FUN_004580c0
// address: 0x4580c0
// body: available
// range: 0x4580c0-0x45838d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004580c0(int *param_1)

{
  undefined1 uVar1;
  char cVar2;
  int iVar3;
  HWND pHVar4;
  undefined4 uVar5;
  HCURSOR pHVar6;
  uint uVar7;
  int *piVar8;
  int *piVar9;
  byte bVar10;
  int iVar11;
  char cVar12;
  int local_1c;
  bool local_18 [4];
  int local_14;
  int local_10;
  
  bVar10 = 0;
  if (((DAT_0078aec8 == '\0') &&
      (uVar7 = DAT_0078aeb8 - *param_1 >> 0x1f,
      (int)((DAT_0078aeb8 - *param_1 ^ uVar7) - uVar7) < DAT_0078aec4)) &&
     (uVar7 = DAT_0078aebc - param_1[1] >> 0x1f,
     (int)((DAT_0078aebc - param_1[1] ^ uVar7) - uVar7) < DAT_0078aec4)) {
    return;
  }
  iVar3 = FUN_00457f8c(param_1,&local_1c,*(undefined1 *)(DAT_0078aea8 + 0x9b),DAT_0078aea8);
  if ((DAT_0078aec8 == '\0') && (DAT_0078aecc != 0)) {
    iVar11 = DAT_0078aebc;
    pHVar4 = GetDesktopWindow();
    FUN_00462640(DAT_0078aecc,pHVar4,DAT_0078aeb8,iVar11);
  }
  cVar12 = DAT_0078aec8;
  local_18[0] = *(char *)(DAT_0078aea8 + 0x9b) != '\0';
  if (local_18[0]) {
    DAT_0078aec8 = '\x02';
  }
  else {
    DAT_0078aec8 = '\x01';
  }
  local_18[0] = local_18[0] && cVar12 != '\0';
  if (iVar3 != DAT_0078aeac[1]) {
    FUN_00457fe4(1);
    if (DAT_0078aeac == (int *)0x0) {
      return;
    }
    DAT_0078aeac[1] = iVar3;
    DAT_0078aeac[2] = local_1c;
    piVar8 = DAT_0078aeac;
    DAT_0078aeac[3] = *param_1;
    piVar8[4] = param_1[1];
    FUN_00457fe4(0);
    if (DAT_0078aeac == (int *)0x0) {
      return;
    }
  }
  piVar8 = DAT_0078aeac;
  DAT_0078aeac[3] = *param_1;
  piVar8[4] = param_1[1];
  if (DAT_0078aeac[1] != 0) {
    FUN_00459cf4(DAT_0078aeac[1],param_1,&local_14);
    piVar8 = DAT_0078aeac;
    DAT_0078aeac[5] = local_14;
    piVar8[6] = local_10;
  }
  iVar11 = param_1[1];
  uVar5 = FUN_00457fe4(CONCAT31((int3)((uint)iVar11 >> 8),2));
  cVar12 = (char)iVar11;
  uVar5 = (**(code **)(*DAT_0078aeac + 4))(DAT_0078aeac,uVar5,*param_1);
  if (DAT_0078aecc != 0) {
    if ((iVar3 == 0) || ((*(byte *)(iVar3 + 0x51) & 0x20) != 0)) {
      FUN_004625fc(DAT_0078aecc,uVar5);
      if (*(char *)(DAT_0078aecc + 0x6a) == '\0') {
        iVar11 = param_1[1];
        pHVar4 = GetDesktopWindow();
        FUN_00462640(DAT_0078aecc,pHVar4,*param_1,iVar11);
      }
      else {
        FUN_00462728(DAT_0078aecc,*param_1,param_1[1]);
      }
    }
    else {
      FUN_0046279c(DAT_0078aecc);
      pHVar6 = (HCURSOR)FUN_004787f0(*(undefined4 *)PTR_DAT_007876e4,(int)(short)uVar5);
      SetCursor(pHVar6);
    }
  }
  pHVar6 = (HCURSOR)FUN_004787f0(*(undefined4 *)PTR_DAT_007876e4,(int)(short)uVar5);
  SetCursor(pHVar6);
  if (DAT_0078aec8 == '\x02') {
    if (iVar3 == 0) {
      iVar11 = param_1[1];
      FUN_004045b4(DAT_0078aeac[0xe],DAT_0078aeac,*param_1,iVar11);
    }
    else {
      iVar3 = FUN_00458020();
      DAT_0078aeac[0x16] = iVar3;
      if (iVar3 == 0) {
        iVar11 = 0x45830a;
        uVar1 = FUN_004045b4(DAT_0078aeac[1],DAT_0078aeac + 5);
        *(undefined1 *)(DAT_0078aeac + 0x15) = uVar1;
      }
      else {
        FUN_00459cf4(iVar3,param_1,local_18);
        iVar11 = 0x458331;
        uVar1 = FUN_004045b4(iVar3,local_18);
        *(undefined1 *)(DAT_0078aeac + 0x15) = uVar1;
      }
    }
    if ((DAT_0078aeac != (int *)0x0) &&
       (cVar2 = FUN_0040c8e0(DAT_0078aeac + 0x11,DAT_0078aeac + 0x17,0x10,iVar11), cVar2 == '\0')) {
      if (cVar12 != '\0') {
        (**(code **)(*DAT_0078aeac + 0x34))();
      }
      (**(code **)(*DAT_0078aeac + 0x30))();
      piVar9 = DAT_0078aeac + (uint)bVar10 * -2 + 0x18;
      piVar8 = DAT_0078aeac + (uint)bVar10 * -2 + 0x12;
      DAT_0078aeac[0x17] = DAT_0078aeac[0x11];
      *piVar9 = *piVar8;
      piVar9[(uint)bVar10 * -2 + 1] = piVar8[(uint)bVar10 * -2 + 1];
      (piVar9 + (uint)bVar10 * -2 + 1)[(uint)bVar10 * -2 + 1] =
           (piVar8 + (uint)bVar10 * -2 + 1)[(uint)bVar10 * -2 + 1];
    }
  }
  return;
}

