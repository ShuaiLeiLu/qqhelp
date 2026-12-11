// rea decompile_all
// name: FUN_004e87f4
// address: 0x4e87f4
// body: available
// range: 0x4e87f4-0x4e8989 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e87f4(int param_1)

{
  int *piVar1;
  int y1;
  int x1;
  HDC hdcSrc;
  int cy;
  HDC hdc;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int x;
  int y;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  DWORD rop;
  undefined4 uVar10;
  int iStack_90;
  int iStack_8c;
  undefined1 auStack_88 [12];
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  int iStack_70;
  int iStack_6c;
  char cStack_48;
  undefined1 uStack_47;
  undefined1 auStack_40 [16];
  undefined1 auStack_30 [8];
  undefined1 auStack_28 [36];
  
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x6c));
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
  (**(code **)(*piVar1 + 0x40))(piVar1,*(undefined4 *)(param_1 + 0x1c));
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
  (**(code **)(*piVar1 + 0x34))(piVar1,*(undefined4 *)(param_1 + 0x20));
  FUN_004d5f98(param_1);
  FUN_004e898c(param_1,auStack_88);
  uStack_47 = 0;
  FUN_0050c810(&uStack_78,*(undefined4 *)(param_1 + 0x3c),0);
  FUN_00407b80(*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x28),&iStack_90);
  if (cStack_48 == '\x02') {
    rop = 0xcc0020;
    y1 = iStack_8c + iStack_6c;
    x1 = iStack_90 + iStack_70;
    FUN_0043b8dc(uStack_78);
    hdcSrc = (HDC)FUN_00436ed0();
    cy = FUN_0055aa68(auStack_88,0);
    iVar4 = *(int *)(param_1 + 0x1c);
    y = 0;
    x = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,x,y,iVar4,cy,hdcSrc,x1,y1,rop);
  }
  else {
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),auStack_40,uStack_7c);
    puVar8 = auStack_40;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    uVar2 = FUN_00436ed0();
    FUN_00510860(uVar2,puVar8,uStack_74);
  }
  uVar10 = 0;
  uVar2 = *(undefined4 *)(param_1 + 0x20);
  puVar8 = auStack_40;
  uVar3 = FUN_0055aa68(auStack_88,0);
  iVar4 = (int)uVar3 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
  }
  FUN_00407b64(0,iVar4,*(undefined4 *)(param_1 + 0x1c),puVar8,uVar2);
  puVar8 = auStack_40;
  uVar3 = FUN_0055aa68(auStack_88,0);
  iVar4 = (int)uVar3 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
  }
  FUN_00407b80(iStack_90,iVar4 + iStack_8c,auStack_30,puVar8,uVar10);
  puVar9 = auStack_30;
  uVar2 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
  uVar7 = 1;
  uVar6 = 0;
  uVar5 = 0;
  FUN_0050c930(&uStack_78,auStack_28);
  FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),auStack_28,0,uVar5,uVar6,uVar7,uVar2,puVar9,puVar8,
               uVar10);
  if (*(int *)(param_1 + 8) != 0) {
    FUN_004e8a4c(param_1,auStack_88);
  }
  *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 0;
  return;
}

