// rea decompile_all
// name: FUN_00457b10
// address: 0x457b10
// body: available
// range: 0x457b10-0x457ca7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00457b10(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  HWND pHVar2;
  int iVar3;
  DWORD dwThreadId;
  BOOL BVar4;
  WNDENUMPROC lpfn;
  undefined4 *lParam;
  RECT local_40;
  tagRECT local_30;
  undefined4 local_20;
  HWND local_1c;
  HWND local_18;
  undefined4 local_14;
  undefined4 local_10;
  char local_c;
  undefined1 local_5;
  
  local_5 = 1;
  local_18 = (HWND)FUN_00457f60(param_4 + -9);
  pHVar2 = GetWindow(local_18,4);
  if (pHVar2 != *(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30)) {
    iVar3 = FUN_00457020(local_18);
    if (iVar3 == 0) {
      return local_5;
    }
    while (*(int *)(iVar3 + 0x30) != 0) {
      iVar3 = *(int *)(iVar3 + 0x30);
    }
    local_18 = (HWND)FUN_00460b1c(iVar3);
  }
  if (local_18 != (HWND)0x0) {
    iVar3 = param_1;
    while (*(int *)(iVar3 + 0x30) != 0) {
      iVar3 = *(int *)(iVar3 + 0x30);
    }
    local_1c = (HWND)FUN_00460b1c(iVar3);
    if (local_1c != local_18) {
      iVar3 = *(int *)(*(int *)(param_4 + -0x10) + 0x30);
      if (iVar3 == 0) {
        cVar1 = FUN_00404544(*(undefined4 *)(param_4 + -0x10),PTR_LAB_00455f20);
        if (cVar1 == '\0') {
          local_20 = 0;
        }
        else {
          local_20 = FUN_00460b1c(*(undefined4 *)(param_4 + -0x10));
        }
      }
      else {
        while (*(int *)(iVar3 + 0x30) != 0) {
          iVar3 = *(int *)(iVar3 + 0x30);
        }
        local_20 = FUN_00460b1c(iVar3,param_4);
      }
      local_c = '\0';
      local_14 = *(undefined4 *)(param_4 + -9);
      local_10 = *(undefined4 *)(param_4 + -5);
      lParam = &local_20;
      lpfn = (WNDENUMPROC)&LAB_00457aa4;
      dwThreadId = GetCurrentThreadId();
      EnumThreadWindows(dwThreadId,lpfn,(LPARAM)lParam);
      if (local_c != '\0') {
        GetWindowRect(local_18,&local_30);
        FUN_004045b4(param_1,*(undefined4 *)(param_4 + -0x10),&local_40,param_4 + -1,param_4 + -9);
        cVar1 = FUN_00404544(DAT_0078aeac,PTR_PTR_00454b0c);
        if ((((cVar1 == '\0') || (*(int *)(*(int *)(DAT_0078aeac + 0x38) + 0xa0) == 0)) ||
            (pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(DAT_0078aeac + 0x38) + 0xa0)),
            pHVar2 != local_18)) &&
           (BVar4 = IntersectRect(&local_30,&local_30,&local_40), BVar4 != 0)) {
          local_5 = 0;
        }
      }
    }
  }
  return local_5;
}

