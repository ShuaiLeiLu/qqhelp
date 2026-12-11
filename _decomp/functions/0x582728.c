// rea decompile_all
// name: FUN_00582728
// address: 0x582728
// body: available
// range: 0x582728-0x582857 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x582757 (push 0x582858 followed by fs-segment stack chaining); handler 0x582858 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00582728(HWND param_1,undefined4 param_2,undefined4 param_3,WPARAM param_4)

{
  undefined1 *puVar1;
  HWND hWnd;
  LPARAM LVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_28;
  undefined4 local_24;
  tagRECT local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_58 = (undefined1 *)0x582744;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_58 = (undefined1 *)0x58274c;
  FUN_0040578c(local_c);
  puStack_5c = &LAB_00582858;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  hWnd = (HWND)FUN_00408c38(s_Tooltips_Class32_0058286c,0,0x40,0,DAT_00788668,0,0,0,0,0,0);
  if (hWnd != (HWND)0x0) {
    SetWindowPos(hWnd,(HWND)0xffffffff,0,0,0,0,0x13);
    local_48 = 0x2c;
    local_44 = 0x21;
    local_28 = DAT_00788668;
    local_24 = FUN_0040579c(local_8);
    SendMessageA(hWnd,0x404,0,(LPARAM)&local_48);
    if ((3 < (int)param_4) || ((int)param_4 < 0)) {
      param_4 = 0;
    }
    LVar2 = FUN_0040579c(local_c);
    SendMessageA(hWnd,0x420,param_4,LVar2);
    GetWindowRect(param_1,&local_1c);
    iVar4 = local_1c.bottom - local_1c.top >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((local_1c.bottom - local_1c.top & 1U) != 0);
    }
    iVar3 = local_1c.right - local_1c.left >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_1c.right - local_1c.left & 1U) != 0);
    }
    LVar2 = FUN_00408af4(CONCAT22((short)((uint)iVar3 >> 0x10),(short)iVar3 + (short)local_1c.left),
                         CONCAT22((short)((uint)iVar4 >> 0x10),(short)iVar4 + (short)local_1c.top));
    SendMessageA(hWnd,0x412,0,LVar2);
    SendMessageA(hWnd,0x411,1,(LPARAM)&local_48);
  }
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_0058285f;
  puStack_5c = (undefined1 *)0x582857;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

