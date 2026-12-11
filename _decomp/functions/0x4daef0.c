// rea decompile_all
// name: FUN_004daef0
// address: 0x4daef0
// body: available
// range: 0x4daef0-0x4db13d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004daef0(int param_1,HWND param_2,int param_3,undefined4 param_4)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  byte bVar7;
  HDC apHStackY_17f0 [1512];
  HDC local_38;
  int local_28;
  tagRECT local_24;
  undefined4 local_14;
  undefined4 auStack_10 [3];
  
  bVar7 = 0;
  uVar6 = 0;
  iVar4 = (int)(short)param_4;
  sVar2 = FUN_00408b00(param_4);
  DAT_0077add0 = param_2;
  if (param_3 == 6) {
    DAT_0077add4 = 0x114;
    DAT_0077adb8 = 0;
    local_28 = *(int *)(param_1 + 0x7c);
    FUN_004d7c10(param_1,param_2,&local_14);
    iVar5 = (int)(short)param_4;
    sVar3 = FUN_00408b00(param_4);
    DAT_0077adcc = FUN_004da778(local_28,param_2,&local_14,(int)sVar3,iVar5);
  }
  else {
    if (param_3 != 7) {
      DAT_0077adcc = 0xffffffff;
      uVar6 = FUN_004e5c34(param_1,param_2,0xa1,&param_4,param_3);
      return uVar6;
    }
    DAT_0077add4 = 0x115;
    DAT_0077adb8 = 1;
    local_28 = *(int *)(param_1 + 0x80);
    FUN_004d7cb0(param_1,param_2,&local_14);
    iVar5 = (int)(short)param_4;
    sVar3 = FUN_00408b00(param_4);
    DAT_0077adcc = FUN_004da7bc(local_28,param_2,&local_14,(int)sVar3,iVar5);
  }
  if (DAT_0077adcc == 0) {
    if ((*(byte *)(local_28 + 4) & 1) != 0) {
      return 0;
    }
    FUN_004dadcc();
  }
  else if (DAT_0077adcc == 1) {
    if ((*(byte *)(local_28 + 4) & 2) != 0) {
      return 0;
    }
    FUN_004dadcc();
  }
  else if (DAT_0077adcc - 2U < 2) {
    FUN_004dadcc();
  }
  else if (DAT_0077adcc == 5) {
    cVar1 = FUN_004d7e08(local_28);
    if (cVar1 == '\0') {
      return 0;
    }
    FUN_004da884(local_28,&local_14);
    FUN_004d7ef8(local_28,&local_14,&DAT_0078cb84,&DAT_0078cb88);
    DAT_0078cb8c = local_14;
    (&DAT_0078cb90)[(uint)bVar7 * -2] = auStack_10[(uint)bVar7 * -2];
    (&DAT_0078cb94)[(uint)bVar7 * -2 + (uint)bVar7 * -2] =
         auStack_10[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    (&DAT_0078cb94 + (uint)bVar7 * -2 + (uint)bVar7 * -2)[(uint)bVar7 * -2 + 1] =
         (auStack_10 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
    uVar6 = 0;
    *(undefined1 *)(param_1 + 0x84) = 1;
    *(undefined4 *)(local_28 + 0x3d) = *(undefined4 *)(local_28 + 0x39);
    if (param_3 == 7) {
      _DAT_0078cb9c = sVar2 - _DAT_0078cb88;
    }
    else {
      _DAT_0078cb9c = iVar4 - _DAT_0078cb88;
    }
    DAT_0077adb0 = *(undefined4 *)(local_28 + 0x39);
    GetWindowRect(param_2,&local_24);
    FUN_00407c24(&local_14,-local_24.left,-local_24.top);
    local_38 = GetWindowDC(param_2);
    FUN_004d9a50(local_28,param_2,local_38,0xffffffff,5,&local_14);
    ReleaseDC(param_2,local_38);
  }
  else {
    uVar6 = FUN_004e5c34(param_1,param_2,0xa1,&param_4,param_3);
  }
  if (DAT_0077adcc != -1) {
    SetCapture(param_2);
  }
  return uVar6;
}

