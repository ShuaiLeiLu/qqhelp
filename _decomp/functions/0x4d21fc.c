// rea decompile_all
// name: FUN_004d21fc
// address: 0x4d21fc
// body: available
// range: 0x4d21fc-0x4d23be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d21fc(int *param_1,int param_2,ushort param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  WPARAM wParam;
  HWND hWnd;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined2 extraout_var;
  byte bVar6;
  int aiStackY_1840 [1520];
  UINT Msg;
  LPARAM lParam;
  undefined4 uVar7;
  undefined4 *puVar8;
  int *piVar9;
  undefined4 local_64 [4];
  ushort local_52;
  int local_50 [4];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int aiStack_30 [6];
  undefined1 local_17;
  int local_14;
  int *local_c;
  int local_8;
  
  bVar6 = 0;
  puVar8 = aiStack_30 + 0xb;
  piVar9 = local_50;
  if ((param_3 & 0x40) == 0) {
    if ((param_3 & 8) == 0) {
      local_14 = 0;
    }
    else {
      local_14 = 2;
    }
  }
  else {
    local_14 = 1;
  }
  local_52 = param_3;
  local_c = param_1;
  local_8 = param_2;
  cVar1 = FUN_00404544(param_1,DAT_007750d8);
  if (cVar1 == '\0') {
    lParam = 0;
    wParam = FUN_00408bc8(0,CONCAT22(extraout_var,0x25));
    Msg = 0xa100;
    hWnd = (HWND)FUN_00460b1c(local_c);
    iVar3 = SendMessageA(hWnd,Msg,wParam,lParam);
  }
  else {
    iVar3 = local_c[0xbf];
  }
  if (iVar3 == 0) {
    local_17 = 0;
    local_38 = 0;
    local_3c = 0xffffffff;
    goto LAB_004d2304;
  }
  iVar4 = FUN_0056d940(iVar3);
  if (iVar4 == 0) {
LAB_004d2297:
    local_17 = 0;
  }
  else {
    iVar4 = FUN_0056d940(iVar3);
    if (*(char *)(*(int *)(iVar4 + 0x80) + 6) == '\0') goto LAB_004d2297;
    local_17 = 1;
  }
  local_38 = FUN_0056d940(iVar3);
  if ((local_14 == 0) && (*(int *)(*(int *)(iVar3 + 0x44) + 0x30) != 0)) {
    iVar4 = FUN_0056d940(iVar3);
    if (*(int *)(*(int *)(iVar4 + 0x7894) + 0x40 + *(int *)(iVar3 + 0x34) * 300) == 100) {
      uVar7 = 0;
      uVar5 = FUN_0056d940(iVar3);
      local_3c = FUN_0056c598(local_c,*(undefined4 *)(iVar3 + 0x34),uVar5,uVar7);
      goto LAB_004d2304;
    }
  }
  local_3c = *(undefined4 *)(iVar3 + 0x34);
LAB_004d2304:
  if (((local_52 & 4) == 0) || (local_c[0x8e] == 0)) {
    local_50[2] = local_c[0x8c];
  }
  else {
    local_50[2] = local_c[0x8e];
  }
  local_40 = 0;
  local_50[3] = *(undefined4 *)(local_8 + 0x16c);
  FUN_004d20dc(local_64);
  local_34 = local_64[0];
  aiStack_30[(uint)bVar6 * -2] = local_50[(uint)bVar6 * -2 + -4];
  aiStack_30[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
       local_50[(uint)bVar6 * -2 + (uint)bVar6 * -2 + -3];
  (aiStack_30 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1] =
       (local_50 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + -3)[(uint)bVar6 * -2 + 1];
  piVar9[0xb] = 1;
  uVar2 = (**(code **)(*local_c + 0x50))(local_c,*local_c,puVar8);
  *(undefined1 *)(piVar9 + 0xc) = uVar2;
  piVar9[0xd] = 0;
  *(bool *)(piVar9 + 0xe) = piVar9[0xf] == 2;
  *(undefined1 *)(piVar9 + 0x10) = DAT_004d23c0;
  *(undefined1 *)((int)piVar9 + 0x41) = 0;
  *piVar9 = param_4;
  if ((piVar9[0xf] == 2) &&
     ((piVar9[6] == 0 || (*(char *)(*(int *)(piVar9[6] + 0xbc) + 5) != '\0')))) {
    OffsetRect((LPRECT)(piVar9 + 7),1,1);
  }
  FUN_004d1598(piVar9);
  return;
}

