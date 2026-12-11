// rea decompile_all
// name: FUN_0055a214
// address: 0x55a214
// body: available
// range: 0x55a214-0x55a3b5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55a238 (push 0x55a3b6 followed by fs-segment stack chaining); handler 0x55a3b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055a214(int param_1,undefined4 param_2,byte param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6,DWORD_PTR param_7,uint param_8)

{
  undefined1 *puVar1;
  HWND hWnd;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  MSGBOXPARAMSA local_3c;
  undefined4 local_14;
  undefined4 local_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_50 = &LAB_0055a3b6;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  if (param_3 == 0) {
    uVar2 = 0x30;
  }
  else if (param_3 == 1) {
    uVar2 = 0x10;
  }
  else if (param_3 == 2) {
    uVar2 = 0x40;
  }
  else if (param_3 == 3) {
    uVar2 = 0x20;
  }
  else {
    uVar2 = 0;
  }
  local_9 = param_3;
  local_8 = param_2;
  if (param_1 == 0) {
    puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00405374(&local_10,(&PTR_s_Warning_0077af98)[param_3]);
  }
  else {
    FUN_00405374(&local_10,param_1);
  }
  if ((param_8 & 4) == 0) {
    if (((param_8 & 0x10) == 0) && ((param_8 & 0x40) == 0)) {
      if (((param_8 & 1) == 0) && ((param_8 & 2) == 0)) {
        if ((param_8 & 0x20) != 0) {
          uVar2 = uVar2 | 5;
        }
      }
      else if ((param_8 & 8) == 0) {
        uVar2 = uVar2 | 4;
      }
      else {
        uVar2 = uVar2 | 3;
      }
    }
    else {
      uVar2 = uVar2 | 2;
    }
  }
  else if ((param_8 & 8) != 0) {
    uVar2 = uVar2 | 1;
  }
  if ((param_8 & 0x400) != 0) {
    uVar2 = uVar2 | 0x4000;
  }
  *(undefined4 *)PTR_DAT_00786444 = param_6;
  *(undefined4 *)PTR_DAT_007865fc = param_5;
  FUN_00479888(*(undefined4 *)PTR_DAT_007870d0);
  FUN_00403aac(&local_3c,0x28,0);
  local_3c.cbSize = 0x28;
  local_3c.dwContextHelpId = param_7;
  local_3c.dwStyle = uVar2;
  local_3c.lpszCaption = (LPCSTR)FUN_0040579c(local_10);
  local_3c.lpszText = (LPCSTR)FUN_0040579c(local_8);
  local_3c.hwndOwner = *(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30);
  local_3c.lpfnMsgBoxCallback = (MSGBOXCALLBACK)&LAB_0055a1f4;
  hWnd = GetActiveWindow();
  local_14 = FUN_004715f4(0);
  MessageBoxIndirectA(&local_3c);
  FUN_004716a8(local_14);
  if (hWnd != (HWND)0x0) {
    SetFocus((HWND)0x0);
    SetFocus(hWnd);
  }
  FUN_004798b4(*(undefined4 *)PTR_DAT_007870d0);
  puVar1 = puStack_4c;
  *(undefined4 *)PTR_DAT_00786444 = 0xffffffff;
  *(undefined4 *)PTR_DAT_007865fc = 0xffffffff;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_0055a3bd;
  puStack_50 = (undefined1 *)0x55a3b5;
  FUN_004052dc(&local_10,uStack_54,puVar1);
  return;
}

