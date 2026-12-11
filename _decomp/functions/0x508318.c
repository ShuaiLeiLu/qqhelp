// rea decompile_all
// name: FUN_00508318
// address: 0x508318
// body: available
// range: 0x508318-0x508565 inclusive
// range: 0x508588-0x50858c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5083a0 (push 0x508566 followed by fs-segment stack chaining); handler 0x508566 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00508318(int *param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  HWND pHVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  HDC hDC;
  undefined1 local_40 [2];
  undefined1 auStack_3e [14];
  undefined1 local_30 [12];
  tagRECT local_24;
  int local_14;
  HDC local_10;
  int local_c;
  undefined4 local_8;
  
  puVar6 = local_30 + 0x2c;
  puVar7 = local_30 + 0x2c;
  if (((*(byte *)(param_1[0xc] + 0x1c) & 8) != 0) || ((*(byte *)(param_1 + 7) & 1) != 0)) {
    return;
  }
  local_10 = *(HDC *)(param_2 + 4);
  local_c = param_2;
  local_8 = param_1;
  if (local_10 == (HDC)0x0) {
    pHVar3 = (HWND)FUN_00460b1c(param_1);
    local_10 = GetDC(pHVar3);
    local_14 = SaveDC(local_10);
  }
  else {
    local_14 = 0;
  }
  FUN_00436f50(local_8[0x82],local_10);
  FUN_004369bc(local_8[0x82]);
  uVar8 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_40 + -0x10;
  if (*(char *)((int)local_8 + 0x225) == '\0') {
    cVar1 = FUN_0051d444();
    if (cVar1 == '\0') {
      FUN_0050552c(local_8,&local_24);
      (**(code **)(*local_8 + 0x44))(local_8,local_40);
      puVar6 = local_40;
      uVar2 = FUN_004358a0(local_8[0x1c]);
      FUN_00510860(local_10,puVar6,uVar2);
      DrawEdge(local_10,&local_24,5,0xf);
      puVar6 = puVar7;
    }
    else {
      FUN_00407b64(0,0,local_8[0x12],&local_24,local_8[0x13]);
      FUN_00442808(*(undefined4 *)PTR_DAT_007874bc,0x2b,local_30);
      puVar6 = local_30;
      uVar5 = 1;
      uVar4 = 0;
      uVar2 = FUN_00460b1c(local_8);
      FUN_0044262c(*(undefined4 *)PTR_DAT_007874bc,uVar2,local_10,uVar4,uVar5,puVar6);
      FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,local_10,local_30,0,&local_24);
      FUN_0050552c(local_8,&local_24);
      FUN_00442808(*(undefined4 *)PTR_DAT_007874bc,0x2a,local_30);
      puVar6 = local_30;
      uVar5 = 0;
      uVar4 = 0;
      uVar2 = FUN_00460b1c(local_8);
      FUN_0044262c(*(undefined4 *)PTR_DAT_007874bc,uVar2,local_10,uVar4,uVar5,puVar6);
      FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,local_10,local_30,0,&local_24);
      puVar6 = puVar7;
    }
  }
  else {
    cVar1 = FUN_0051d444();
    if (cVar1 == '\0') {
      FUN_00510860(local_10,&local_24,local_8[0x1c]);
    }
    else {
      FUN_00442808(*(undefined4 *)PTR_DAT_007874bc,0x2b,local_30);
      puVar7 = local_30;
      uVar5 = 0;
      uVar4 = 0;
      uVar2 = FUN_00460b1c(local_8);
      FUN_0044262c(*(undefined4 *)PTR_DAT_007874bc,uVar2,local_10,uVar4,uVar5,puVar7);
    }
  }
  FUN_005092e4(local_8,local_10);
  *in_FS_OFFSET = uVar8;
  FUN_00436da4(local_8[0x82],uVar8,puVar6);
  if (*(HDC *)(local_c + 4) != local_10) {
    RestoreDC(local_10,local_14);
    hDC = local_10;
    pHVar3 = (HWND)FUN_00460b1c(local_8);
    ReleaseDC(pHVar3,hDC);
  }
  return;
}

