// rea decompile_all
// name: FUN_004e6d38
// address: 0x4e6d38
// body: available
// range: 0x4e6d38-0x4e6e90 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e6d38(int *param_1)

{
  uint uVar1;
  HDC hdc;
  BOOL BVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  tagRECT tStack_18;
  
  FUN_004d5f98(param_1);
  (**(code **)(*param_1 + 0x28))(param_1,&tStack_18);
  uVar5 = 0x41;
  uVar1 = FUN_004e6d0c(param_1);
  if ((uVar1 & 0x2000) == 0x2000) {
    uVar5 = 0x51;
  }
  uVar1 = GetWindowLongA((HWND)param_1[0x15],-0x14);
  if ((uVar1 & 0x2000) == 0x2000) {
    uVar5 = uVar5 | 0x20000;
  }
  iVar7 = 1;
  FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
  hdc = (HDC)FUN_00436ed0();
  SetBkMode(hdc,iVar7);
  FUN_004e6f40(param_1,&tStack_18,uVar5);
  BVar2 = IsWindowEnabled((HWND)param_1[0x15]);
  if (BVar2 != 0) {
    iVar7 = FUN_0056d940(param_1[0x1b]);
    if (*(char *)(*(int *)(iVar7 + 0xbc) + 4) != '\0') {
      uVar1 = SendMessageA((HWND)param_1[0x15],0xf2,0,0);
      if (((uVar1 & 8) == 8) && (param_1[2] != 0)) {
        InflateRect(&tStack_18,2,1);
        if (tStack_18.top < 3) {
          tStack_18.top = 3;
        }
        if (param_1[8] + -3 < tStack_18.bottom) {
          tStack_18.bottom = param_1[8] + -3;
        }
        iVar7 = FUN_0056d940(param_1[0x1b]);
        iVar7 = FUN_0043da8c(1,*(undefined4 *)
                                (*(int *)(iVar7 + 0x7894) + 8 + *(int *)(param_1[0x1b] + 0x34) * 300
                                ));
        uVar8 = 0x1fffffff;
        iVar3 = FUN_0056d940(param_1[0x1b]);
        uVar6 = *(undefined4 *)
                 (*(int *)(iVar3 + 0x7894) + *(int *)(param_1[0x1b] + 0x34) * 300 + 0x10 +
                 iVar7 * 0x38);
        uVar4 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
        FUN_00517188(uVar4,&tStack_18,uVar6,uVar8);
      }
    }
  }
  return;
}

