// rea decompile_all
// name: FUN_004e8a4c
// address: 0x4e8a4c
// body: available
// range: 0x4e8a4c-0x4e8b5d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e8a4c(int param_1,int *param_2)

{
  int y1;
  int x1;
  HDC hdcSrc;
  int cy;
  int cx;
  HDC hdc;
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int y;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  DWORD rop;
  int *piVar9;
  int local_54;
  int local_50;
  int iStack_4c;
  int iStack_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  char local_14;
  undefined1 local_13;
  
  local_54 = *param_2;
  local_50 = param_2[1];
  iStack_4c = param_2[2];
  iStack_48 = param_2[3];
  local_13 = 0;
  FUN_0050c810(&local_44,*(undefined4 *)(param_1 + 0x3c),0);
  if (local_14 == '\x02') {
    rop = 0xcc0020;
    y1 = *(int *)(param_1 + 0x28) + local_50 + local_38;
    x1 = *(int *)(param_1 + 0x24) + local_54 + local_3c;
    FUN_0043b8dc(local_44);
    hdcSrc = (HDC)FUN_00436ed0();
    cy = FUN_0055aa68(&local_54,0);
    cx = FUN_0055aa54(&local_54,0);
    iVar1 = local_54;
    y = local_50;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,iVar1,y,cx,cy,hdcSrc,x1,y1,rop);
  }
  else {
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    uVar5 = FUN_00436ed0();
    FUN_00510860(uVar5,&local_54,local_40);
  }
  iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  FUN_00436648(*(undefined4 *)(iVar1 + 0x14),1);
  uVar5 = 0x25;
  uVar2 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x14);
  piVar9 = &local_54;
  if ((uVar2 & 0x2000) == 0x2000) {
    uVar5 = 0x20025;
  }
  uVar8 = *(undefined4 *)(param_1 + 0x6c);
  uVar7 = 0;
  uVar6 = 0;
  uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  uVar4 = FUN_0040579c(*(undefined4 *)(param_1 + 8));
  FUN_00511c04(uVar3,uVar4,1,uVar6,uVar7,uVar8,uVar5,piVar9);
  return;
}

