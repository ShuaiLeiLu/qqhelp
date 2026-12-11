// rea decompile_all
// name: FUN_004fcf0c
// address: 0x4fcf0c
// body: available
// range: 0x4fcf0c-0x4fd0b5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fcf0c(int param_1,HDC param_2)

{
  int iVar1;
  int iVar2;
  BOOL BVar3;
  int cx;
  int cy;
  HDC pHVar4;
  int cy_00;
  int iVar5;
  DWORD DVar6;
  int local_20;
  int local_1c;
  int local_14;
  
  if (*(int *)(param_1 + 0xbc) == 0) {
    iVar1 = FUN_00530854(*(undefined4 *)(param_1 + 0x54),0,1);
    iVar2 = FUN_004fadf0(param_1,1);
    iVar1 = iVar1 + iVar2;
    BVar3 = IsIconic(*(HWND *)(param_1 + 0x54));
    if (BVar3 != 0) {
      iVar1 = iVar1 + 1;
    }
    if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) != '\0') {
      FUN_004fb9a0(param_1);
      iVar2 = *(int *)(param_1 + 0x6c);
      *(undefined1 *)(iVar2 + 0x80) = 0;
      *(undefined1 *)(iVar2 + 0x28) = 0;
    }
    FUN_004fe874(param_1,&local_20);
    cx = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    cy = FUN_00530854(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    DVar6 = 0xcc0020;
    iVar2 = local_20;
    iVar5 = local_1c;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    cy_00 = FUN_004fb090(param_1);
    BitBlt(param_2,0,0,*(int *)(param_1 + 0x199),cy_00,pHVar4,iVar2,iVar5,DVar6);
    DVar6 = 0xcc0020;
    iVar5 = local_1c + iVar1;
    iVar2 = local_20;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(param_2,0,iVar1,cx,*(int *)(param_1 + 0x19d),pHVar4,iVar2,iVar5,DVar6);
    DVar6 = 0xcc0020;
    iVar2 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    iVar5 = (*(int *)(param_1 + 0x19d) - iVar2) - local_14;
    iVar2 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    iVar2 = iVar2 + local_20;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(param_2,cx,*(int *)(param_1 + 0x19d) - cy,*(int *)(param_1 + 0x199) - cx,cy,pHVar4,iVar2,
           iVar5,DVar6);
    DVar6 = 0xcc0020;
    iVar2 = iVar1;
    iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    iVar5 = iVar5 - cx;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(param_2,*(int *)(param_1 + 0x199) - cx,iVar1,cx,*(int *)(param_1 + 0x19d),pHVar4,iVar5,
           iVar2,DVar6);
  }
  return;
}

