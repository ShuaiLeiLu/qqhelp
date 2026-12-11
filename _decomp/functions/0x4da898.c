// rea decompile_all
// name: FUN_004da898
// address: 0x4da898
// body: available
// range: 0x4da898-0x4daa2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004da898(int param_1,HWND param_2,undefined4 param_3,DWORD param_4)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  tagRECT local_3c;
  undefined1 local_2c [16];
  DWORD local_1c;
  int local_18;
  int local_14;
  int local_10;
  HDC local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_8 = param_3;
  if (*(char *)(param_1 + 0x84) != '\0') {
    param_4 = GetMessagePos();
    iVar4 = (int)(short)param_4;
    sVar1 = FUN_00408b00(param_4);
    if (DAT_0077adb8 == 0) {
      uVar2 = FUN_004d9c88(*(undefined4 *)(param_1 + 0x7c),param_2,iVar4,(int)sVar1);
      return uVar2;
    }
    if (DAT_0077adb8 == 1) {
      uVar2 = FUN_004da0d4(*(undefined4 *)(param_1 + 0x80),param_2,iVar4,(int)sVar1);
      return uVar2;
    }
  }
  if (DAT_0077adcc == -1) {
    uVar2 = FUN_004e5c34(param_1,param_2,0x200,&param_4,local_8);
  }
  else {
    iVar4 = *(int *)(param_1 + 0x7c);
    local_1c = GetMessagePos();
    GetWindowRect(param_2,&local_3c);
    local_18 = (int)(short)local_1c;
    sVar1 = FUN_00408b00(local_1c);
    local_14 = (int)sVar1;
    if (DAT_0077adb8 == 0) {
      iVar4 = *(int *)(param_1 + 0x7c);
    }
    else if (DAT_0077adb8 == 1) {
      iVar4 = *(int *)(param_1 + 0x80);
    }
    FUN_004da54c(param_1,*(undefined2 *)(iVar4 + 0x1a),param_2,local_2c);
    iVar3 = FUN_004da800(iVar4,param_2,local_2c,local_14,local_18);
    if ((DAT_0077adcc + 1U < 5) || (DAT_0077adcc == 5)) {
      FUN_004da884(iVar4,local_2c);
      FUN_00407c24(local_2c,-local_3c.left,-local_3c.top);
      local_c = GetWindowDC(param_2);
      if (iVar3 == DAT_0077adcc) {
        DAT_0077adc0 = DAT_0077adcc;
        if (iVar3 != local_10) {
          FUN_004d9a50(iVar4,param_2,local_c,0xffffffff,iVar3,local_2c);
        }
      }
      else {
        DAT_0077adc0 = -1;
        if (iVar3 != local_10) {
          FUN_004d9a50(iVar4,param_2,local_c,0xffffffff,0xffffffff,local_2c);
        }
      }
      ReleaseDC(param_2,local_c);
    }
    uVar2 = 0;
  }
  return uVar2;
}

