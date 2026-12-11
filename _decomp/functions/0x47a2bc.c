// rea decompile_all
// name: FUN_0047a2bc
// address: 0x47a2bc
// body: available
// range: 0x47a2bc-0x47a3bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047a2bc(int param_1)

{
  BOOL BVar1;
  HWND pHVar2;
  uint uVar3;
  int iVar4;
  int X;
  undefined4 extraout_ECX;
  int Y;
  int cy;
  UINT uFlags;
  undefined4 uVar5;
  undefined4 uVar6;
  
  BVar1 = IsIconic(*(HWND *)(param_1 + 0x30));
  if (BVar1 == 0) {
    return;
  }
  SetActiveWindow(*(HWND *)(param_1 + 0x30));
  if ((*(int *)(param_1 + 0x44) != 0) &&
     ((*(char *)(param_1 + 0x5b) != '\0' || (*(char *)(*(int *)(param_1 + 0x44) + 0x57) != '\0'))))
  {
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
    BVar1 = IsWindowEnabled(pHVar2);
    if (BVar1 != 0) {
      DefWindowProcA(*(HWND *)(param_1 + 0x30),0x112,0xf120,0);
      goto LAB_0047a325;
    }
  }
  FUN_00479184(*(undefined4 *)(param_1 + 0x30),9);
LAB_0047a325:
  uVar6 = 0x40;
  uVar5 = 0;
  uFlags = 0;
  cy = 1;
  uVar3 = (**(code **)PTR_DAT_00786acc)();
  iVar4 = (int)uVar3 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
  }
  Y = 0;
  uVar3 = (**(code **)PTR_DAT_00786acc)();
  X = (int)uVar3 >> 1;
  if (X < 0) {
    X = X + (uint)((uVar3 & 1) != 0);
  }
  SetWindowPos(*(HWND *)(param_1 + 0x30),(HWND)0x0,X,Y,iVar4,cy,uFlags);
  iVar4 = *(int *)(param_1 + 0x44);
  if (((iVar4 != 0) && (*(char *)(iVar4 + 0x22b) == '\x01')) && (*(char *)(iVar4 + 0x57) == '\0')) {
    FUN_00474dc0(iVar4,0,extraout_ECX,uVar5,uVar6);
    FUN_004771e4(*(undefined4 *)(param_1 + 0x44));
  }
  FUN_004798f0(param_1);
  if (*(int *)(DAT_0078af30 + 100) != 0) {
    pHVar2 = (HWND)FUN_00460b1c(*(int *)(DAT_0078af30 + 100));
    SetFocus(pHVar2);
  }
  if (*(short *)(param_1 + 0x122) != 0) {
    (**(code **)(param_1 + 0x120))(*(undefined4 *)(param_1 + 0x124),param_1);
  }
  return;
}

