// rea decompile_all
// name: FUN_004e8ca0
// address: 0x4e8ca0
// body: available
// range: 0x4e8ca0-0x4e8eb3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004e8ca0(int param_1,int *param_2)

{
  HDC hdc;
  HDC hdcSrc;
  int iVar1;
  LRESULT LVar2;
  int iVar3;
  BOOL BVar4;
  DWORD rop;
  undefined4 local_40 [3];
  undefined4 local_34;
  char local_20;
  undefined1 local_1c [16];
  
  iVar1 = *param_2;
  if (iVar1 < 0xf2) {
    if ((iVar1 != 0xf1) && (iVar1 != 10)) {
      if (iVar1 == 0xf) {
        iVar1 = FUN_004e8b98(param_1,param_2);
        return iVar1;
      }
      if (iVar1 == 0x14) {
        BVar4 = 0;
        if (*(char *)(param_1 + 0x78) != '\0') {
          FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
                       param_1 + 0x1c,param_1 + 0x2c);
          FUN_0056cddc(*(undefined4 *)(param_1 + 0x54),local_40);
          hdc = (HDC)param_2[1];
          if (hdc == (HDC)0x0) {
            hdc = GetDC(*(HWND *)(param_1 + 0x54));
          }
          if (local_20 == '\0') {
            FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),local_1c,
                         *(undefined4 *)(param_1 + 0x20));
            BVar4 = FUN_00510860(hdc,local_1c,local_34);
          }
          else {
            rop = 0xcc0020;
            iVar1 = *(int *)(param_1 + 0x28);
            iVar3 = *(int *)(param_1 + 0x24);
            FUN_0043b8dc(local_40[0]);
            hdcSrc = (HDC)FUN_00436ed0();
            BVar4 = BitBlt(hdc,0,0,*(int *)(param_1 + 0x1c),*(int *)(param_1 + 0x20),hdcSrc,iVar3,
                           iVar1,rop);
          }
          if (hdc != (HDC)param_2[1]) {
            BVar4 = ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
          }
        }
        param_2[3] = 1;
        return BVar4;
      }
      if (iVar1 == 0x85) {
        return 0;
      }
      goto LAB_004e8e39;
    }
  }
  else if (iVar1 != 0xf3) {
    if (iVar1 == 0xa100) {
      if ((ushort)(*(short *)((int)param_2 + 6) - 0x1dU) < 2) {
        *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x28) = 0;
        SendMessageA(*(HWND *)(param_1 + 0x54),0xf,0,0);
      }
      goto LAB_004e8e39;
    }
    if (iVar1 != 0xb012) goto LAB_004e8e39;
  }
  BVar4 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
  if (BVar4 != 0) {
    SendMessageA(*(HWND *)(param_1 + 0x54),0xb,0,0);
    FUN_004e54ec(param_1,param_2);
    SendMessageA(*(HWND *)(param_1 + 0x54),0xb,1,0);
    LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0xf,0,0);
    return LVar2;
  }
LAB_004e8e39:
  FUN_004e54ec(param_1,param_2);
  iVar1 = *param_2;
  if (iVar1 - 7U < 2) {
    iVar3 = SendMessageA(*(HWND *)(param_1 + 0x54),0xf,0,0);
  }
  else if (iVar1 == 0x84) {
    BVar4 = IsWindowEnabled(*(HWND *)(param_1 + 0x54));
    iVar3 = 0;
    if ((BVar4 != 0) &&
       (iVar3 = *(int *)(*(int *)PTR_DAT_00786e3c + 0x70), iVar3 != *(int *)(param_1 + 0x54))) {
      iVar3 = FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,*(undefined4 *)(param_1 + 0x54));
    }
  }
  else {
    iVar3 = iVar1 + -0x102;
    if ((iVar1 - 0x100U < 2) && ((short)param_2[1] == 0x20)) {
      iVar3 = SendMessageA(*(HWND *)(param_1 + 0x54),0xf,0,0);
    }
  }
  return iVar3;
}

