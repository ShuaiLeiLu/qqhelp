// rea decompile_all
// name: FUN_0054c080
// address: 0x54c080
// body: available
// range: 0x54c080-0x54c1b8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


HRGN FUN_0054c080(int param_1,undefined4 param_2,undefined4 param_3)

{
  HWND hWnd;
  BOOL BVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  HRGN hrgnDst;
  uint uVar8;
  HRGN hrgnSrc2;
  int *piVar9;
  int local_60 [4];
  undefined1 local_50 [4];
  int local_4c;
  undefined1 local_40 [8];
  int local_38;
  undefined1 local_30 [12];
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  if (*(int *)(param_1 + 0x18) == 0) {
    hrgnDst = (HRGN)0x0;
  }
  else {
    local_10 = param_3;
    local_c = param_2;
    local_8 = param_1;
    hWnd = (HWND)FUN_0054bb18(param_1);
    BVar1 = IsZoomed(hWnd);
    if (BVar1 == 0) {
      hrgnDst = (HRGN)0x0;
    }
    else {
      uVar2 = FUN_0054bb18(local_8);
      iVar3 = FUN_00530800(uVar2,local_8,0);
      iVar4 = FUN_00530968(local_8);
      FUN_0054bb70(local_8,local_30);
      iVar5 = ((*(int *)(*(int *)(local_8 + 0x18) + 0x4c) - iVar3) - iVar4) - local_24;
      piVar9 = &local_20;
      FUN_0054bb70(local_8,local_40);
      iVar6 = ((*(int *)(*(int *)(local_8 + 0x18) + 0x48) - iVar3) - iVar4) - local_38;
      FUN_0054bb70(local_8,local_50);
      iVar7 = local_4c + 4;
      FUN_0054bb70(local_8,local_60);
      FUN_00407b64(local_60[0] + iVar4 + iVar3,iVar7,iVar6,piVar9,iVar5);
      hrgnDst = CreateRectRgn(local_20,local_1c,local_18,local_14);
    }
    uVar8 = FUN_0054c1bc(local_8);
    if ((uVar8 & 0x1180) == 0) {
      uVar8 = FUN_0054c1bc(local_8);
      if ((uVar8 & 0x200) != 0x200) {
        if (hrgnDst == (HRGN)0x0) {
          hrgnDst = CreateRectRgn(0,0,*(int *)(*(int *)(local_8 + 0x18) + 0x48),
                                  *(int *)(*(int *)(local_8 + 0x18) + 0x4c));
        }
        hrgnSrc2 = (HRGN)FUN_0054bc84();
        CombineRgn(hrgnDst,hrgnDst,hrgnSrc2,3);
        DeleteObject(hrgnSrc2);
      }
    }
  }
  return hrgnDst;
}

