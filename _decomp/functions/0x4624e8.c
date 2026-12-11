// rea decompile_all
// name: FUN_004624e8
// address: 0x4624e8
// body: available
// range: 0x4624e8-0x4625a7 inclusive
// range: 0x4625af-0x4625b3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46252d (push 0x4625a8 followed by fs-segment stack chaining); handler 0x4625a8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004624e8(int param_1)

{
  UINT flags;
  int cx;
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  int cy;
  undefined4 uVar2;
  int cInitial;
  int cGrow;
  undefined1 auStack_1a [6];
  POINT local_10;
  HIMAGELIST local_8;
  
  if (*(short *)(param_1 + 0x68) == -1) {
    return;
  }
  cGrow = 1;
  cInitial = 0xe;
  flags = (**(code **)PTR_DAT_00786acc)();
  cy = 0xd;
  cx = (**(code **)PTR_DAT_00786acc)();
  local_8 = ImageList_Create(cx,cy,flags,cInitial,cGrow);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_1a + -0xe;
  uVar1 = FUN_004787f0(*(undefined4 *)PTR_DAT_007876e4,(int)*(short *)(param_1 + 0x68));
  FUN_0043e2e4(local_8,uVar1);
  uVar1 = FUN_004787f0(*(undefined4 *)PTR_DAT_007876e4,(int)*(short *)(param_1 + 0x68));
  FUN_0043e2e4(local_8,uVar1);
  ImageList_SetDragCursorImage(local_8,0,0,0);
  ImageList_GetDragImage((POINT *)0x0,&local_10);
  ImageList_SetDragCursorImage(local_8,1,local_10.x,local_10.y);
  *in_FS_OFFSET = uVar2;
  ImageList_Destroy(local_8);
  return;
}

