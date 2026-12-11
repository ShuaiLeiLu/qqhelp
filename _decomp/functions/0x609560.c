// rea decompile_all
// name: FUN_00609560
// address: 0x609560
// body: available
// range: 0x609560-0x6095bc inclusive
// range: 0x6095de-0x6096f0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00609560(int param_1)

{
  char cVar1;
  int iVar2;
  HGDIOBJ ho;
  longlong lVar3;
  undefined4 uVar4;
  HDC hdc;
  HBITMAP pHVar5;
  
  FUN_00403aac(param_1 + 0x1d,0x428,0);
  FUN_006092d4(param_1);
  cVar1 = *(char *)(param_1 + 0x45d);
  if (cVar1 == '\0') {
LAB_0060959f:
    switch(*(undefined1 *)(param_1 + 0x45c)) {
    case 1:
    case 4:
    case 8:
      FUN_006094fc(*(undefined1 *)(param_1 + 0x45c),1);
      break;
    case 2:
      FUN_006094fc(4,1);
      break;
    case 0x10:
      FUN_006094fc(8,1);
    }
  }
  else {
    if (cVar1 != '\x02') {
      if ((byte)(cVar1 - 3U) < 2) goto LAB_0060959f;
      if (cVar1 != '\x06') goto switchD_006095b6_caseD_0;
    }
    FUN_006094fc(0x18,0);
  }
switchD_006095b6_caseD_0:
  *(uint *)(param_1 + 0x448) =
       ((uint)*(ushort *)(param_1 + 0x2b) * *(int *)(param_1 + 0x454) + 0x1f & 0xffffffe0) >> 3;
  if ((*(char *)(param_1 + 0x45d) == '\x06') || (*(char *)(param_1 + 0x45d) == '\x04')) {
    lVar3 = (longlong)*(int *)(param_1 + 0x454) * (longlong)*(int *)(param_1 + 0x458);
    uVar4 = FUN_00402ee0((int)lVar3,(int)((ulonglong)lVar3 >> 0x20));
    *(undefined4 *)(param_1 + 0x450) = uVar4;
    FUN_00403aac(uVar4,*(int *)(param_1 + 0x454) * *(int *)(param_1 + 0x458),0);
  }
  hdc = CreateCompatibleDC((HDC)0x0);
  *(HDC *)(param_1 + 0x18) = hdc;
  pHVar5 = CreateDIBSection(hdc,(BITMAPINFO *)(param_1 + 0x1d),0,(void **)(param_1 + 0x44c),
                            (HANDLE)0x0,0);
  *(HBITMAP *)(param_1 + 0x14) = pHVar5;
  iVar2 = *(int *)(param_1 + 0xc);
  ho = *(HGDIOBJ *)(iVar2 + 0x128);
  if (ho != (HGDIOBJ)0x0) {
    DeleteObject(ho);
    *(undefined4 *)(iVar2 + 0x128) = 0;
  }
  FUN_00408b1c(*(undefined4 *)(param_1 + 0x44c),
               *(int *)(param_1 + 0x448) * *(int *)(param_1 + 0x458));
  return;
}

