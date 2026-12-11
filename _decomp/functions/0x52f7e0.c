// rea decompile_all
// name: FUN_0052f7e0
// address: 0x52f7e0
// body: available
// range: 0x52f7e0-0x52f924 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x52f8a3 (push 0x52f925 followed by fs-segment stack chaining); handler 0x52f925 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052f7e0(HWND param_1)

{
  HWND pHVar1;
  uint uVar2;
  HDC hdcSrc;
  HDC hdc;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  int x;
  int y;
  int cx;
  int x1;
  undefined1 *puVar5;
  int y1;
  DWORD rop;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  undefined1 local_34 [2];
  undefined1 auStack_32 [14];
  tagRECT local_24;
  int *local_14;
  HDC local_10;
  int *local_c;
  HWND local_8;
  
  local_8 = param_1;
  local_c = (int *)FUN_00472e74(PTR_PTR_004701fc,1,0);
  local_c[3] = 0x100;
  iVar8 = -0x14;
  pHVar1 = (HWND)FUN_00460b1c(local_c);
  uVar2 = GetWindowLongA(pHVar1,iVar8);
  uVar2 = uVar2 | 0x8000080;
  iVar8 = -0x14;
  pHVar1 = (HWND)FUN_00460b1c(local_c);
  SetWindowLongA(pHVar1,iVar8,uVar2);
  FUN_00473cc8(local_c,0);
  FUN_00474648(local_c,0);
  GetWindowRect(local_8,&local_24);
  FUN_0055aa54(&local_24,0);
  FUN_0055aa68(&local_24,0);
  (**(code **)(*local_c + 0x84))(local_c,local_24.left,local_24.top);
  local_14 = (int *)FUN_00515d88(local_c[0x12],local_c[0x13]);
  hdcSrc = GetWindowDC(local_8);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_34 + -0x18;
  rop = 0xcc0020;
  y1 = 0;
  x1 = 0;
  iVar8 = local_c[0x13];
  cx = local_c[0x12];
  y = 0;
  x = 0;
  local_10 = hdcSrc;
  FUN_0043b8dc(local_14);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,cx,iVar8,hdcSrc,x1,y1,rop);
  uVar6 = 0x1fffffff;
  uVar3 = (**(code **)(*local_14 + 0x20))();
  puVar5 = local_34;
  uVar4 = (**(code **)(*local_14 + 0x2c))();
  FUN_00407b64(0,0,uVar4,puVar5,uVar3);
  FUN_00523bc4(local_14,local_34,0xff,uVar6);
  *in_FS_OFFSET = uVar7;
  ReleaseDC(local_8,local_10);
  return;
}

