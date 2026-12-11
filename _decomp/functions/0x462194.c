// rea decompile_all
// name: FUN_00462194
// address: 0x462194
// body: available
// range: 0x462194-0x46236c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4621c6 (push 0x46236d followed by fs-segment stack chaining); handler 0x46236d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00462194(int *param_1,int *param_2,undefined4 param_3)

{
  undefined *puVar1;
  int iVar2;
  HWND pHVar3;
  DWORD DVar4;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  UINT uFlags;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 local_24 [8];
  int local_1c;
  int local_18;
  int iStack_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puVar1 = PTR_DAT_007876e4;
  puStack_34 = local_24 + 0x20;
  local_1c = *param_2;
  local_18 = param_2[1];
  iStack_14 = param_2[2];
  local_10 = param_2[3];
  *(undefined1 *)(param_1 + 0x84) = 1;
  puStack_38 = &LAB_0046236d;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = param_1;
  FUN_0045a1e0(param_1,param_3);
  local_10 = local_10 + 4;
  FUN_0045b42c(local_8,&local_1c);
  iVar2 = FUN_004782b8(*(undefined4 *)puVar1);
  if (iVar2 < local_8[0x13] + local_18) {
    local_18 = FUN_004782b8(*(undefined4 *)puVar1);
    local_18 = local_18 - local_8[0x13];
  }
  iVar2 = FUN_004782c4(*(undefined4 *)puVar1);
  if (iVar2 < local_8[0x12] + local_1c) {
    local_1c = FUN_004782c4(*(undefined4 *)puVar1);
    local_1c = local_1c - local_8[0x12];
  }
  iVar2 = FUN_004782ac(*(undefined4 *)puVar1);
  if (local_1c < iVar2) {
    local_1c = FUN_004782ac(*(undefined4 *)puVar1);
  }
  iVar2 = FUN_004782a0(*(undefined4 *)puVar1);
  if (local_10 < iVar2) {
    local_10 = FUN_004782a0(*(undefined4 *)puVar1);
  }
  uFlags = 0x10;
  iVar2 = local_8[0x13];
  cx = local_8[0x12];
  hWndInsertAfter = (HWND)0xffffffff;
  X = local_1c;
  Y = local_18;
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  SetWindowPos(pHVar3,hWndInsertAfter,X,Y,cx,iVar2,uFlags);
  DVar4 = GetTickCount();
  if ((((0xfa < DVar4 - local_8[0x85]) && (iVar2 = FUN_0040559c(param_3), iVar2 < 100)) &&
      (DAT_00776d3c != (code *)0x0)) && (SystemParametersInfoA(0x1016,0,&local_c,0), local_c != 0))
  {
    SystemParametersInfoA(0x1018,0,&local_c,0);
    if (local_c == 0) {
      FUN_0046547c(DAT_0078ae8c,local_24);
    }
    FUN_00460b1c(local_8);
    (*DAT_00776d3c)();
  }
  FUN_0045e218(local_8,*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x30));
  iVar2 = 4;
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  ShowWindow(pHVar3,iVar2);
  (**(code **)(*local_8 + 0x7c))();
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00462374;
  puStack_38 = (undefined1 *)0x462359;
  DVar4 = GetTickCount();
  local_8[0x85] = DVar4;
  *(undefined1 *)(local_8 + 0x84) = 0;
  return;
}

