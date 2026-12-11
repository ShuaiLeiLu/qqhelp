// rea decompile_all
// name: FUN_004db518
// address: 0x4db518
// body: available
// range: 0x4db518-0x4db763 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004db518(int param_1,HWND param_2,int param_3,undefined1 param_4)

{
  bool bVar1;
  char cVar2;
  HDC hDC;
  BOOL BVar3;
  undefined2 uVar5;
  undefined4 uVar4;
  undefined2 extraout_var;
  byte bVar6;
  int aiStackY_17fc [1516];
  tagRECT local_30;
  undefined4 local_20;
  undefined4 auStack_1c [3];
  tagPOINT local_10;
  undefined4 local_8;
  
  bVar6 = 0;
  local_8 = 0;
  if ((DAT_0077addc == 0) && (DAT_0077add8 == 0)) {
    local_8 = FUN_004e5c34(param_1,param_2,0x113,&param_4,param_3);
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (param_3 == 0xfff2) {
    if (*(char *)(param_1 + 0x84) == '\0') {
      GetCursorPos(&local_10);
      cVar2 = FUN_00407b88(&DAT_0078cba0,&local_10);
      if (cVar2 == '\0') {
        KillTimer(param_2,DAT_0077add8);
        DAT_0077add8 = 0;
        DAT_0077adbc = -1;
        DAT_0077adc4 = -1;
        DAT_0077adc8 = -1;
        FUN_004d9580(param_1,param_2,0xffffffff,0);
      }
      else {
        if (DAT_0077adbc == 0) {
          DAT_0077adc8 = FUN_004da778(*(undefined4 *)(param_1 + 0x7c),param_2,&DAT_0078cba0,
                                      local_10.y,local_10.x);
          uVar4 = *(undefined4 *)(param_1 + 0x7c);
        }
        else {
          DAT_0077adc8 = FUN_004da7bc(*(undefined4 *)(param_1 + 0x80),param_2,&DAT_0078cba0,
                                      local_10.y,local_10.x);
          uVar4 = *(undefined4 *)(param_1 + 0x80);
        }
        if (DAT_0077adc4 != DAT_0077adc8) {
          local_20 = DAT_0078cba0;
          auStack_1c[(uint)bVar6 * -2] = (&DAT_0078cba4)[(uint)bVar6 * -2];
          auStack_1c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
               (&DAT_0078cba8)[(uint)bVar6 * -2 + (uint)bVar6 * -2];
          (auStack_1c + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1] =
               (&DAT_0078cba8 + (uint)bVar6 * -2 + (uint)bVar6 * -2)[(uint)bVar6 * -2 + 1];
          FUN_004da884(uVar4,&local_20);
          GetWindowRect(param_2,&local_30);
          FUN_00407c24(&local_20,-local_30.left,-local_30.top);
          hDC = GetWindowDC(param_2);
          FUN_004d9a50(uVar4,param_2,hDC,0xffffffff,0xffffffff,&local_20);
          ReleaseDC(param_2,hDC);
        }
        DAT_0077adc4 = DAT_0077adc8;
      }
    }
  }
  else if (param_3 == 0xfffd) {
    KillTimer(param_2,DAT_0077addc);
    DAT_0077addc = SetTimer(param_2,0xfffe,0x37,(TIMERPROC)0x0);
    local_8 = 0;
  }
  else if (param_3 == 0xfffe) {
    GetCursorPos(&local_10);
    BVar3 = ScreenToClient(param_2,&local_10);
    uVar5 = (undefined2)((uint)BVar3 >> 0x10);
    if (local_10.x < 0) {
      uVar5 = 0;
      local_10.x = 0;
    }
    if (local_10.y < 0) {
      uVar5 = 0;
      local_10.y = 0;
    }
    uVar4 = FUN_00408bd0(CONCAT22(uVar5,(undefined2)local_10.x),
                         CONCAT22(extraout_var,(undefined2)local_10.y));
    FUN_004da898(param_1,param_2,1,uVar4);
    if (DAT_0077adc0 != -1) {
      *(undefined1 *)(param_1 + 0x5c) = 1;
      FUN_004dacd0(param_2,DAT_0077add4,DAT_0077adc0,0);
      *(undefined1 *)(param_1 + 0x5c) = 0;
    }
    local_8 = 0;
  }
  else if (!bVar1) {
    local_8 = FUN_004e5c34(param_1,param_2,0x113,&param_4,param_3);
  }
  return local_8;
}

