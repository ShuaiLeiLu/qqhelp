// rea decompile_all
// name: FUN_004d2e9c
// address: 0x4d2e9c
// body: available
// range: 0x4d2e9c-0x4d2fc6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d2e9c(int param_1,int param_2)

{
  char cVar1;
  HIMAGELIST p_Var2;
  int iVar3;
  int iVar4;
  int iVar5;
  HICON hIcon;
  undefined4 uVar6;
  int iVar7;
  COLORREF CVar8;
  UINT flags;
  
  cVar1 = FUN_004673b4(param_1);
  if (cVar1 != '\0') {
    CVar8 = 0xffffffff;
    p_Var2 = (HIMAGELIST)FUN_00467588(param_2);
    ImageList_SetBkColor(p_Var2,CVar8);
    cVar1 = FUN_004d4304(param_1);
    if (cVar1 == '\0') {
      FUN_00467c50(param_1);
      CVar8 = 0xffffffff;
      p_Var2 = (HIMAGELIST)FUN_00467588(param_1);
      ImageList_SetBkColor(p_Var2,CVar8);
      iVar3 = FUN_00467978(param_2);
      if (-1 < iVar3 + -1) {
        iVar7 = 0;
        do {
          flags = 1;
          iVar4 = iVar7;
          p_Var2 = (HIMAGELIST)FUN_00467588(param_2);
          hIcon = ImageList_GetIcon(p_Var2,iVar4,flags);
          uVar6 = FUN_00467588(param_1);
          FUN_0043e2e4(uVar6,hIcon);
          DestroyIcon(hIcon);
          iVar7 = iVar7 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    else {
      FUN_00429b24(*(undefined4 *)(param_1 + 0x80));
      iVar3 = FUN_00429bc8(*(undefined4 *)(param_2 + 0x80));
      if (-1 < iVar3 + -1) {
        iVar7 = 0;
        do {
          iVar4 = FUN_00429a58(*(undefined4 *)(param_1 + 0x80));
          iVar5 = FUN_004d47d8(*(undefined4 *)(param_2 + 0x80),iVar7);
          *(undefined1 *)(iVar4 + 0xc) = *(undefined1 *)(iVar5 + 0xc);
          iVar5 = FUN_004d47d8(*(undefined4 *)(param_2 + 0x80),iVar7);
          FUN_00405330(iVar4 + 0x10,*(undefined4 *)(iVar5 + 0x10));
          iVar5 = FUN_004d47d8(*(undefined4 *)(param_2 + 0x80),iVar7);
          *(undefined1 *)(iVar4 + 0xd) = *(undefined1 *)(iVar5 + 0xd);
          iVar5 = FUN_004d47d8(*(undefined4 *)(param_2 + 0x80),iVar7);
          FUN_0042c2c4(*(undefined4 *)(iVar4 + 0x1c),*(undefined4 *)(iVar5 + 0x1c));
          iVar7 = iVar7 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      FUN_004d3358(param_1);
    }
  }
  return;
}

