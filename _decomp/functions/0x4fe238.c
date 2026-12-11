// rea decompile_all
// name: FUN_004fe238
// address: 0x4fe238
// body: available
// range: 0x4fe238-0x4fe3c1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fe238(int param_1,UINT *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  BOOL BVar4;
  int iVar5;
  int iVar6;
  UINT UVar7;
  undefined1 auStack_18 [4];
  int local_14;
  
  UVar7 = param_2[1];
  if (UVar7 == 3) {
    FUN_004fda5c(param_1,0,1);
    iVar6 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    iVar6 = iVar6 + *(int *)(param_1 + 0x189);
    iVar2 = FUN_004fd0b8(param_1);
    iVar5 = *(int *)(param_1 + 0x18d);
    iVar3 = GetSystemMetrics(0x32);
    FUN_004fe4a0(param_1,iVar6,iVar2 + iVar5 + iVar3);
  }
  else if (((UVar7 - 8 < 2) || (UVar7 - 0x14 < 2)) || (UVar7 - 0x65 < 3)) {
    FUN_004fe3c4(param_1,UVar7);
  }
  else {
    BVar4 = IsIconic(*(HWND *)(param_1 + 0x54));
    if (BVar4 == 0) {
      FUN_004fda5c(param_1,0,1);
      BVar4 = IsZoomed(*(HWND *)(param_1 + 0x54));
      if (BVar4 != 0) {
        FUN_004fdb24(param_1,0,(int)*(short *)((int)param_2 + 10),auStack_18);
        iVar5 = FUN_00530854(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
        iVar6 = FUN_004fadf0(param_1,1);
        if (local_14 <= iVar5 + iVar6) {
          cVar1 = FUN_004fb088(param_1);
          if (cVar1 == '\0') {
            SetFocus(*(HWND *)(param_1 + 0x54));
            return;
          }
          return;
        }
      }
      if (((param_2[1] == 2) &&
          (iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c)),
          *(char *)(*(int *)(*(int *)(iVar5 + 0x6c) + 0x24) + 6) != '\0')) &&
         ((iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c)),
          *(char *)(*(int *)(*(int *)(iVar5 + 0x6c) + 0x24) + 8) != -1 &&
          (BVar4 = IsIconic(*(HWND *)(param_1 + 0x54)), BVar4 == 0)))) {
        *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
        *(undefined1 *)(param_1 + 0xa8) = 1;
        FUN_004fb9a0(param_1);
        FUN_004f7390(param_1);
        return;
      }
      UVar7 = CallWindowProcA(*(WNDPROC *)(param_1 + 0x50),*(HWND *)(param_1 + 0x54),*param_2,
                              param_2[1],param_2[2]);
      param_2[3] = UVar7;
    }
    else {
      SendMessageA(*(HWND *)(param_1 + 0x54),0x112,0xf012,0);
    }
  }
  return;
}

