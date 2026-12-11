// rea decompile_all
// name: FUN_004ff2b8
// address: 0x4ff2b8
// body: available
// range: 0x4ff2b8-0x4ff49d inclusive
// range: 0x4ff4f7-0x4ff4fb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ff382 (push 0x4ff4f0 followed by fs-segment stack chaining); handler 0x4ff4f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ff3f5 (push 0x4ff49e followed by fs-segment stack chaining); handler 0x4ff49e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ff2b8(int param_1)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  HWND pHVar4;
  HDC hdc;
  int iVar5;
  undefined4 uVar6;
  HDC hdcSrc;
  int cx;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  int x1;
  int y1;
  int *piVar8;
  DWORD rop;
  undefined4 uVar9;
  undefined1 *puVar10;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puVar10 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = *(int **)(*(int *)(param_1 + 0x4c) + 0x44);
  if ((((piVar2 != (int *)0x0) && ((*(byte *)(piVar2 + 7) & 8) == 0)) &&
      (*(int *)(param_1 + 0x50) != 0)) && (*PTR_PTR_007876a4 == '\0')) {
    puStack_1c = (undefined1 *)0x4ff2ff;
    cVar1 = (**(code **)(*piVar2 + 0x50))();
    if (cVar1 == '\0') {
      puStack_1c = (undefined1 *)0x4ff30d;
      FUN_00451b1c(param_1,0);
      *(undefined4 *)(param_1 + 0x50) = 0;
      puStack_1c = (undefined1 *)0x4ff322;
      FUN_0056d9ec(*(undefined4 *)(param_1 + 0x4c),0);
    }
    else {
      puStack_1c = (undefined1 *)0x4ff333;
      piVar2 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
      iVar5 = *(int *)(param_1 + 0x54) * 0xff;
      iVar3 = iVar5 / *(int *)(param_1 + 0x50);
      uVar7 = 0xffU - iVar3 & 0xff;
      if (0xff < uVar7) {
        puStack_1c = (undefined1 *)0x4ff369;
        thunk_FUN_004030dc(iVar3,iVar5 % *(int *)(param_1 + 0x50));
      }
      puStack_1c = (undefined1 *)0x4ff377;
      FUN_0050b450(piVar2,*(undefined4 *)(param_1 + 0x58));
      puStack_20 = &LAB_004ff4f0;
      uStack_24 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_24;
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00512d98(piVar2,*(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x4c),uVar7);
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x44));
      hdc = GetDC(pHVar4);
      iVar5 = SaveDC(hdc);
      if (iVar5 < 0) {
        iVar5 = thunk_FUN_004030dc();
      }
      iVar3 = *(int *)(*(int *)(param_1 + 0x4c) + 0x44);
      if (((iVar3 != 0) && ((*(byte *)(iVar3 + 0x1c) & 8) == 0)) && (*(int *)(param_1 + 0x50) != 0))
      {
        uVar9 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)register0x00000010 + -0x30;
        piVar8 = piVar2;
        uVar6 = FUN_00408bc8(0,0x18);
        iVar3 = FUN_0045b388(iVar3,0xa100,uVar6,piVar8);
        if (iVar3 == 0) {
          rop = 0xcc0020;
          y1 = 0;
          x1 = 0;
          FUN_0043b8dc(piVar2);
          hdcSrc = (HDC)FUN_00436ed0();
          iVar3 = (**(code **)(*piVar2 + 0x20))();
          cx = (**(code **)(*piVar2 + 0x2c))();
          BitBlt(hdc,0,0,cx,iVar3,hdcSrc,x1,y1,rop);
        }
        *in_FS_OFFSET = uVar9;
        iVar3 = *(int *)(*(int *)(param_1 + 0x4c) + 0x44);
        if ((iVar3 != 0) && ((*(byte *)(iVar3 + 0x1c) & 8) == 0)) {
          if (iVar5 < 0) {
            iVar5 = thunk_FUN_004030dc(iVar5,uVar9,puVar10);
          }
          RestoreDC(hdc,iVar5);
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x44));
          ReleaseDC(pHVar4,hdc);
        }
        return;
      }
      FUN_00404cfc();
    }
  }
  return;
}

