// rea decompile_all
// name: FUN_004d7828
// address: 0x4d7828
// body: available
// range: 0x4d7828-0x4d79a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d7828(HANDLE param_1,undefined4 param_2,char param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  
  *(undefined1 *)((int)param_1 + 0x5c) = 0;
  *(undefined4 *)((int)param_1 + 0x54) = param_2;
  iVar1 = FUN_004f6c74(PTR_DAT_004d4ab4,1);
  *(int *)((int)param_1 + 0x7c) = iVar1;
  *(HANDLE *)(iVar1 + 0x20) = param_1;
  iVar1 = FUN_004f6c74(PTR_DAT_004d4ab4,1);
  *(int *)((int)param_1 + 0x80) = iVar1;
  *(HANDLE *)(iVar1 + 0x20) = param_1;
  iVar1 = *(int *)((int)param_1 + 0x7c);
  *(undefined4 *)(iVar1 + 0x25) = 0x1c;
  *(undefined4 *)(iVar1 + 0x29) = 0x17;
  GetScrollInfo(*(HWND *)((int)param_1 + 0x54),0,(LPSCROLLINFO)(iVar1 + 0x25));
  iVar1 = *(int *)((int)param_1 + 0x80);
  *(undefined4 *)(iVar1 + 0x25) = 0x1c;
  *(undefined4 *)(iVar1 + 0x29) = 0x17;
  GetScrollInfo(*(HWND *)((int)param_1 + 0x54),1,(LPSCROLLINFO)(iVar1 + 0x25));
  uVar2 = GetWindowLongA(*(HWND *)((int)param_1 + 0x54),-0x14);
  *(bool *)((int)param_1 + 0x85) = (uVar2 & 0x4000) == 0x4000;
  uVar2 = GetWindowLongA(*(HWND *)((int)param_1 + 0x54),-0x10);
  SetPropA(*(HWND *)((int)param_1 + 0x54),s_ACSBSC_004d79a4,param_1);
  if ((uVar2 & 0x100000) != 0) {
    *(undefined2 *)(*(int *)((int)param_1 + 0x7c) + 4) = 8;
  }
  if ((uVar2 & 0x200000) != 0) {
    *(undefined2 *)(*(int *)((int)param_1 + 0x80) + 4) = 8;
  }
  *(undefined2 *)(*(int *)((int)param_1 + 0x7c) + 0x1a) = 0;
  *(undefined2 *)(*(int *)((int)param_1 + 0x80) + 0x1a) = 1;
  iVar1 = *(int *)((int)param_1 + 0x7c);
  *(undefined4 *)(iVar1 + 8) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0xc) = 0xffffffff;
  iVar1 = *(int *)((int)param_1 + 0x80);
  *(undefined4 *)(iVar1 + 8) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0xc) = 0xffffffff;
  *(undefined1 *)((int)param_1 + 0x98) = 0;
  FUN_004d7758(param_1,param_2);
  FUN_004d76f8(*(undefined4 *)((int)param_1 + 0x54),CONCAT22(extraout_var_00,3),
               CONCAT22(extraout_var,(undefined2)DAT_0077adb4));
  iVar1 = FUN_004d76b4(*(undefined4 *)((int)param_1 + 0x54));
  if (iVar1 != 0) {
    uVar3 = FUN_004d76cc(*(undefined4 *)((int)param_1 + 0x54),CONCAT22(extraout_var_01,1));
    *(undefined4 *)((int)param_1 + 0x80) = uVar3;
    uVar3 = FUN_004d76cc(*(undefined4 *)((int)param_1 + 0x54),0);
    *(undefined4 *)((int)param_1 + 0x7c) = uVar3;
    if (param_3 != '\0') {
      FUN_004d7514(*(undefined4 *)((int)param_1 + 0x54),1);
    }
  }
  return;
}

