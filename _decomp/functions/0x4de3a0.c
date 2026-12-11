// rea decompile_all
// name: FUN_004de3a0
// address: 0x4de3a0
// body: available
// range: 0x4de3a0-0x4de5f6 inclusive
// range: 0x4de612-0x4de64f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4de3c9 (push 0x4de5f7 followed by fs-segment stack chaining); handler 0x4de5f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004de3a0(int param_1,UINT *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  BOOL BVar4;
  UINT UVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_c4 [128];
  undefined1 *puVar6;
  undefined4 uVar7;
  int local_18;
  int local_14;
  uint local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar6 = auStackY_c4 + 0xc0;
  local_8 = param_1;
  cVar1 = FUN_004de964(param_1);
  if (cVar1 != '\x03') {
    if (*(WNDPROC *)(local_8 + 0xd0) == (WNDPROC)0x0) {
      return;
    }
    if (*(int *)(local_8 + 200) == 0) {
      return;
    }
    UVar5 = CallWindowProcA(*(WNDPROC *)(local_8 + 0xd0),*(HWND *)(local_8 + 200),*param_2,
                            param_2[1],param_2[2]);
    param_2[3] = UVar5;
    return;
  }
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_c4 + 0x94;
  UVar5 = *param_2;
  if ((int)UVar5 < 0x83) {
    if (UVar5 == 0x82) {
      UVar5 = CallWindowProcA(*(WNDPROC *)(local_8 + 0xd0),*(HWND *)(local_8 + 200),0x82,param_2[1],
                              param_2[2]);
      param_2[3] = UVar5;
      *(undefined4 *)(local_8 + 200) = 0;
      *(undefined4 *)(local_8 + 0xd0) = 0;
      *in_FS_OFFSET = uVar7;
      return;
    }
    if (UVar5 == 0xf) {
      FUN_004de654(local_8,0);
      *in_FS_OFFSET = uVar7;
      return;
    }
    if (UVar5 == 0x14) {
      param_2[3] = 1;
      *in_FS_OFFSET = uVar7;
      return;
    }
    if ((UVar5 == 0x46) && (BVar4 = IsWindowVisible(*(HWND *)(local_8 + 0x54)), BVar4 != 0)) {
      SendMessageA(*(HWND *)(local_8 + 0x54),0x85,0,0);
    }
  }
  else if (UVar5 == 0x84) {
    cVar1 = FUN_004de650(local_8);
    if (cVar1 != '\0') {
      UVar5 = CallWindowProcA(*(WNDPROC *)(local_8 + 0xd0),*(HWND *)(local_8 + 200),*param_2,
                              param_2[1],param_2[2]);
      param_2[3] = UVar5;
      iVar2 = FUN_004de2e8(param_2[2]);
      if (iVar2 != *(int *)(local_8 + 0xd8)) {
        uVar3 = FUN_0043e3b8(*(undefined4 *)(local_8 + 200),iVar2,puVar6);
        *(undefined4 *)(local_8 + 0xd8) = uVar3;
        FUN_004de654(local_8,0);
      }
      *in_FS_OFFSET = uVar7;
      return;
    }
  }
  else if ((UVar5 == 0x202) && (cVar1 = FUN_004de650(local_8), cVar1 != '\0')) {
    *(undefined4 *)(local_8 + 0xd4) = 0xffffffff;
  }
  UVar5 = CallWindowProcA(*(WNDPROC *)(local_8 + 0xd0),*(HWND *)(local_8 + 200),*param_2,param_2[1],
                          param_2[2]);
  param_2[3] = UVar5;
  if ((*param_2 == 0x201) && (cVar1 = FUN_004de650(local_8), cVar1 != '\0')) {
    local_18 = (int)(short)param_2[2];
    local_14 = (int)*(short *)((int)param_2 + 10);
    SendMessageA(*(HWND *)(local_8 + 200),0x1206,0,(LPARAM)&local_18);
    if (((local_10 & 4) == 0) && ((local_10 & 8) == 0)) {
      *(undefined4 *)(local_8 + 0xd4) = local_c;
    }
    else {
      *(undefined4 *)(local_8 + 0xd4) = 0xffffffff;
    }
    RedrawWindow(*(HWND *)(local_8 + 200),(RECT *)0x0,(HRGN)0x0,1);
  }
  *in_FS_OFFSET = uVar7;
  return;
}

