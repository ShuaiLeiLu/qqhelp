// rea decompile_all
// name: FUN_004fcbbc
// address: 0x4fcbbc
// body: available
// range: 0x4fcbbc-0x4fccb4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fcbbc(int param_1,undefined4 param_2,int *param_3)

{
  int cx;
  int cy;
  int iVar1;
  LRESULT LVar2;
  HICON hIcon;
  HDC hdc;
  undefined4 uVar3;
  int yTop;
  HICON hIcon_00;
  UINT istepIfAniCur;
  HBRUSH hbrFlickerFreeDraw;
  UINT diFlags;
  int *local_14;
  
  local_14 = param_3;
  local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  cx = GetSystemMetrics(0x31);
  cy = GetSystemMetrics(0x32);
  (**(code **)(*local_14 + 0x40))(local_14,cx);
  (**(code **)(*local_14 + 0x34))(local_14,cy);
  iVar1 = FUN_0043b8dc(local_14);
  FUN_0043652c(*(undefined4 *)(iVar1 + 0x14),0xff00ff);
  LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0x7f,0,0);
  *(LRESULT *)(param_1 + 0x174) = LVar2;
  if (LVar2 == 0) {
    LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0x7f,1,0);
    *(LRESULT *)(param_1 + 0x174) = LVar2;
  }
  if (*(HANDLE *)(param_1 + 0x174) != (HANDLE)0x0) {
    hIcon = CopyImage(*(HANDLE *)(param_1 + 0x174),1,cx,cy,0x4000);
    diFlags = 3;
    hbrFlickerFreeDraw = (HBRUSH)0x0;
    istepIfAniCur = 0;
    yTop = 0;
    iVar1 = 0;
    hIcon_00 = hIcon;
    FUN_0043b8dc(local_14);
    hdc = (HDC)FUN_00436ed0();
    DrawIconEx(hdc,iVar1,yTop,hIcon_00,cx,cy,istepIfAniCur,hbrFlickerFreeDraw,diFlags);
    DestroyIcon(hIcon);
    if (*(int *)(param_1 + 0x170) == 0) {
      uVar3 = FUN_0043b30c(PTR_LAB_00434d90,1);
      *(undefined4 *)(param_1 + 0x170) = uVar3;
    }
    (**(code **)(**(int **)(param_1 + 0x170) + 8))(*(int **)(param_1 + 0x170),local_14);
  }
  FUN_00414340(&local_14);
  return;
}

