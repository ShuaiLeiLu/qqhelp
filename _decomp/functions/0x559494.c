// rea decompile_all
// name: FUN_00559494
// address: 0x559494
// body: available
// range: 0x559494-0x5595e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00559494(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  char cVar2;
  HWND pHVar3;
  HDC hdc;
  int iVar4;
  undefined4 uVar5;
  tagRECT *ptVar6;
  BOOL bErase;
  undefined1 auStack_50 [8];
  tagRECT tStack_48;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 local_28 [8];
  undefined1 local_20 [16];
  
  uVar5 = 0;
  if (5 < *(int *)PTR_DAT_00786a64) {
    pHVar3 = GetCapture();
    if ((pHVar3 == (HWND)0x0) && ((char)param_1[0x9e] != '\0')) {
      FUN_00517da0(local_28);
      FUN_00459cf4(param_1,local_28,auStack_50);
      (**(code **)(*param_1 + 0x44))(param_1,local_20);
      cVar2 = FUN_00407b88(local_20,auStack_50);
      if (cVar2 != '\0') {
        cVar2 = FUN_00407b88(param_3,auStack_50);
        if (cVar2 != '\0') {
          ptVar6 = &tStack_48;
          hdc = (HDC)FUN_00436ed0(param_1[0x84]);
          GetClipBox(hdc,ptVar6);
          uStack_38 = FUN_0043db50(*param_3,tStack_48.left);
          uStack_34 = FUN_0043db50(param_3[1],tStack_48.top);
          uStack_30 = FUN_0043da8c(param_3[2],tStack_48.right);
          uStack_2c = FUN_0043da8c(param_3[3],tStack_48.bottom);
          cVar2 = FUN_00407b88(&uStack_38,auStack_50);
          if (cVar2 != '\0') {
            iVar1 = param_1[0xf9];
            if (-1 < iVar1) {
              iVar4 = FUN_00496560(param_1[0x8b]);
              if (iVar1 < iVar4) {
                iVar4 = FUN_004963cc(param_2);
                if (iVar4 != param_1[0xf9]) {
                  uVar5 = FUN_00496590(param_1[0x8b],param_1[0xf9]);
                  FUN_004963e8(uVar5,0,&tStack_48);
                  bErase = -1;
                  ptVar6 = &tStack_48;
                  pHVar3 = (HWND)FUN_00460b1c(param_1);
                  InvalidateRect(pHVar3,ptVar6,bErase);
                }
              }
            }
            iVar4 = FUN_004963cc(param_2);
            param_1[0xf9] = iVar4;
            uVar5 = CONCAT31((int3)((uint)iVar1 >> 8),1);
          }
        }
      }
    }
  }
  return uVar5;
}

