// rea decompile_all
// name: FUN_00740ddc
// address: 0x740ddc
// body: available
// range: 0x740ddc-0x740ecc inclusive
// range: 0x740ed7-0x740edd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x740df3 (push 0x740ecd followed by fs-segment stack chaining); handler 0x740ecd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00740ddc(int param_1)

{
  int iVar1;
  HWND hWnd;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_20 = local_8 + 4;
  puStack_24 = &LAB_00740ecd;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_c = 0;
  local_10 = FUN_00406858(*(undefined4 *)(param_1 + 0x134));
  if (-1 < local_10 + -1) {
    iVar3 = 0;
    do {
      iVar1 = *(int *)(*(int *)(param_1 + 0x134) + iVar3 * 4);
      if ((iVar1 != 0) && (*(char *)(iVar1 + 0x113) != '\0')) {
        FUN_004043ac();
        *(undefined4 *)(*(int *)(param_1 + 0x134) + iVar3 * 4) = 0;
        iVar1 = FUN_00406858(*(undefined4 *)(param_1 + 0x134));
        if (iVar3 <= iVar1 + -2) {
          iVar2 = ((iVar1 + -2) - iVar3) + 1;
          iVar1 = iVar3;
          do {
            FUN_00740db8(iVar1,iVar1 + 1);
            iVar1 = iVar1 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        local_c = local_c + 1;
      }
      iVar3 = iVar3 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0x134));
  FUN_00406a34(param_1 + 0x134,PTR_DAT_006eb8e8,1,iVar3 - local_c);
  lParam = 1;
  wParam = *(WPARAM *)(param_1 + 0x134);
  Msg = 0x7e9;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,Msg,wParam,lParam);
  *in_FS_OFFSET = uStack_28;
  return;
}

