// rea decompile_all
// name: FUN_0050c810
// address: 0x50c810
// body: available
// range: 0x50c810-0x50c92e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0050c810(int param_1,HWND param_2,undefined1 param_3)

{
  char cVar1;
  WPARAM wParam;
  int iVar2;
  undefined2 extraout_var;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  undefined4 auStackY_17fc [1519];
  tagPOINT local_2b;
  undefined4 local_20;
  undefined4 auStack_1c [3];
  
  bVar6 = 0;
  uVar3 = 0;
  cVar1 = *(char *)(param_1 + 0x31);
  *(undefined1 *)(param_1 + 0x30) = 0;
  *(undefined1 *)(param_1 + 0x31) = param_3;
  FUN_00407b64(0,0,0,&local_20,0);
  puVar4 = (undefined4 *)(param_1 + 0x24 + (uint)bVar6 * -8);
  *(undefined4 *)(param_1 + 0x20) = local_20;
  puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
  *puVar4 = auStack_1c[(uint)bVar6 * -2];
  *puVar5 = auStack_1c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  puVar5[(uint)bVar6 * -2 + 1] =
       (auStack_1c + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
  iVar2 = param_1;
  wParam = FUN_00408bc8(0,CONCAT22(extraout_var,0x22));
  SendMessageA(param_2,0xa100,wParam,iVar2);
  if (*(char *)(param_1 + 0x30) == '\0') {
    if (cVar1 == '\0') {
      if (*(int *)PTR_DAT_00786e3c == 0) {
        *(undefined4 *)(param_1 + 4) = 0xff00000f;
      }
      else {
        uVar3 = FUN_0055ecc4(*(undefined4 *)PTR_DAT_00786e3c);
        *(undefined4 *)(param_1 + 4) = uVar3;
      }
      *(undefined1 *)(param_1 + 0x30) = 1;
      uVar3 = 0;
    }
    else {
      iVar2 = SaveDC(*(HDC *)(param_1 + 0x34));
      GetViewportOrgEx(*(HDC *)(param_1 + 0x34),&local_2b);
      SetViewportOrgEx(*(HDC *)(param_1 + 0x34),local_2b.x - *(int *)(param_1 + 8),
                       local_2b.y - *(int *)(param_1 + 0xc),(LPPOINT)0x0);
      FUN_00407c24(param_1 + 0x10,*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc));
      IntersectClipRect(*(HDC *)(param_1 + 0x34),*(int *)(param_1 + 0x10),*(int *)(param_1 + 0x14),
                        *(int *)(param_1 + 0x18),*(int *)(param_1 + 0x1c));
      SendMessageA(param_2,0x14,*(WPARAM *)(param_1 + 0x34),0);
      SendMessageA(param_2,0xf,*(WPARAM *)(param_1 + 0x34),0);
      RestoreDC(*(HDC *)(param_1 + 0x34),iVar2);
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

