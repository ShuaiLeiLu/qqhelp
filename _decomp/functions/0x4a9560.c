// rea decompile_all
// name: FUN_004a9560
// address: 0x4a9560
// body: available
// range: 0x4a9560-0x4a97a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a9585 (push 0x4a97aa followed by fs-segment stack chaining); handler 0x4a97aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a9560(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  char cVar3;
  HWND hWnd;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  undefined1 *puVar4;
  int iVar5;
  int Y;
  undefined1 *puVar6;
  int cx;
  int cy;
  UINT uFlags;
  undefined1 *puVar7;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 6;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_004a97aa;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_00777a5c == 0) {
    local_2c = (undefined1 *)0x4a95a1;
    DAT_00777a5c = FUN_00472e74(PTR_PTR_004a91e0,1,*(undefined4 *)PTR_DAT_007870d0);
    puVar4 = local_20;
  }
  local_20 = puVar4;
  *(undefined4 *)(DAT_00777a5c + 0x344) = param_1;
  local_2c = &LAB_004a97c0;
  local_30 = 0x4a95bd;
  FUN_0040d5f8(40999,&local_c);
  local_30 = local_c;
  local_34 = &LAB_004a97c0;
  FUN_0040565c(&local_8,3);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x334),local_8);
  FUN_0045a1b0(*(undefined4 *)(DAT_00777a5c + 0x334),&local_10);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x330),local_10);
  iVar1 = *(int *)(DAT_00777a5c + 0x344);
  if (*(char *)(*(int *)(iVar1 + 0x198) + 0xd) != '\0') {
    uFlags = 0x13;
    cy = 0;
    cx = 0;
    Y = 0;
    iVar5 = 0;
    hWndInsertAfter = (HWND)0xffffffff;
    hWnd = (HWND)FUN_00460b1c(DAT_00777a5c);
    SetWindowPos(hWnd,hWndInsertAfter,iVar5,Y,cx,cy,uFlags);
  }
  iVar1 = *(int *)(iVar1 + 0x198);
  iVar5 = *(int *)(iVar1 + 8);
  if (*(int *)(iVar5 + 0xc) != 0) {
    cVar3 = (**(code **)(**(int **)(iVar5 + 0xc) + 0x1c))();
    if (cVar3 == '\0') {
      piVar2 = *(int **)(*(int *)(DAT_00777a5c + 0x2fc) + 0x168);
      (**(code **)(*piVar2 + 8))(piVar2,*(undefined4 *)(iVar1 + 8));
    }
  }
  FUN_004aaebc(0x16,(int)register0x00000010 + -0x14);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x314),unaff_EBX);
  FUN_004aaebc(0,(int)register0x00000010 + -0x18);
  FUN_0045a1e0(DAT_00777a5c,unaff_ESI);
  FUN_004aaebc(1,(int)register0x00000010 + -0x1c);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x304),unaff_EDI);
  puVar7 = &LAB_004a97c0;
  FUN_004aaebc(3,&local_24);
  FUN_0040565c(&local_20,3);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x308),local_20);
  puVar6 = &LAB_004a97c0;
  FUN_004aaebc(4,&local_2c);
  puVar4 = &LAB_004a97c0;
  FUN_0040565c(&local_28,3);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x30c),local_28);
  FUN_004aaebc(5,&local_30);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x310),local_30);
  FUN_004aaebc(0x12,&local_34);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x324),local_34);
  FUN_004aaebc(0x11,(int)register0x00000010 + -0x38);
  FUN_0045a1e0(*(undefined4 *)(DAT_00777a5c + 0x328),puVar7);
  FUN_004771e4(DAT_00777a5c);
  *in_FS_OFFSET = puVar4;
  FUN_00405300((int)register0x00000010 + -0x38,10,puVar6,&LAB_004a97b1);
  FUN_004052dc(&local_10);
  FUN_00405300(&local_c,2);
  return;
}

