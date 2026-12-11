// rea decompile_all
// name: FUN_00490940
// address: 0x490940
// body: available
// range: 0x490940-0x490a35 inclusive
// range: 0x490a47-0x490a56 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x49098f (push 0x490a36 followed by fs-segment stack chaining); handler 0x490a36 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00490940(int *param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  HWND pHVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  HDC hDC;
  undefined1 *puVar9;
  undefined1 local_2c [2];
  undefined1 auStack_2a [10];
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  HDC local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar9 = auStack_2a + 0x26;
  local_c = param_2;
  local_8 = param_1;
  uVar2 = FUN_0044238c();
  cVar1 = FUN_00442494(uVar2);
  if ((cVar1 == '\0') || (local_8[0x5b] == 0)) {
    FUN_00461974(local_8,local_c);
    return;
  }
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  local_10 = GetWindowDC(pHVar3);
  uVar8 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_2c + -0x10;
  (**(code **)(*local_8 + 0x44))(local_8,&local_20);
  FUN_00407c24(&local_20,local_8[0x5b],local_8[0x5b]);
  ExcludeClipRect(local_10,local_20,local_1c,local_18,local_14);
  SetWindowOrgEx(local_10,-local_8[0x5b],-local_8[0x5b],(LPPOINT)0x0);
  FUN_00442808(uVar2,0x2b,local_2c);
  puVar7 = local_2c;
  uVar6 = 0;
  uVar5 = 0;
  uVar4 = FUN_00460b1c(local_8);
  FUN_0044262c(uVar2,uVar4,local_10,uVar5,uVar6,puVar7);
  *in_FS_OFFSET = uVar8;
  hDC = local_10;
  pHVar3 = (HWND)FUN_00460b1c(local_8,uVar8,puVar9);
  ReleaseDC(pHVar3,hDC);
  return;
}

