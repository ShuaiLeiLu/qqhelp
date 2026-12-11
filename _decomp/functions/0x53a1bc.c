// rea decompile_all
// name: FUN_0053a1bc
// address: 0x53a1bc
// body: available
// range: 0x53a1bc-0x53a2e7 inclusive
// range: 0x53a2ef-0x53a2f7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53a25b (push 0x53a2e8 followed by fs-segment stack chaining); handler 0x53a2e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053a1bc(int param_1,int param_2,int *param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  HWND pHVar4;
  HDC pHVar5;
  int cy;
  int cx;
  undefined4 *in_FS_OFFSET;
  int y1;
  DWORD rop;
  undefined1 auStack_32 [6];
  int local_20;
  int local_1c;
  int iStack_18;
  int iStack_14;
  int local_10;
  HDC local_c;
  int local_8;
  
  local_20 = *param_3;
  local_1c = param_3[1];
  iStack_18 = param_3[2];
  iStack_14 = param_3[3];
  local_10 = 0;
  local_8 = param_1;
  cVar1 = FUN_00539c8c(param_1);
  if (cVar1 != '\0') {
    uVar2 = FUN_0046ab5c(param_2);
    iVar3 = FUN_0046dba0(*(undefined4 *)(*(int *)(local_8 + 0x264) + 0x248),uVar2,1);
    if (iVar3 != 0) {
      uVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
      (**(code **)(param_2 + 0x98))(*(undefined4 *)(param_2 + 0x9c),param_2,uVar2);
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      local_c = GetWindowDC(pHVar4);
      uVar2 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStack_32 + -0xe;
      local_10 = SaveDC(local_c);
      rop = 0xcc0020;
      iVar3 = local_20;
      y1 = local_1c;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
      pHVar5 = (HDC)FUN_00436ed0();
      cy = FUN_0055aa68(&local_20,0);
      cx = FUN_0055aa54(&local_20,0);
      BitBlt(local_c,local_20,local_1c,cx,cy,pHVar5,iVar3,y1,rop);
      *in_FS_OFFSET = uVar2;
      RestoreDC(local_c,local_10);
      pHVar5 = local_c;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      ReleaseDC(pHVar4,pHVar5);
      return;
    }
  }
  return;
}

