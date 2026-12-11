// rea decompile_all
// name: FUN_00657ebc
// address: 0x657ebc
// body: available
// range: 0x657ebc-0x658014 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x657f11 (push 0x658015 followed by fs-segment stack chaining); handler 0x658015 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00657ebc(int param_1,HDC param_2)

{
  undefined4 uVar1;
  char cVar2;
  HWND pHVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffff54;
  HDC pHVar4;
  tagPAINTSTRUCT *ptVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined4 uStack_8c;
  undefined1 local_7c [8];
  undefined1 local_74 [16];
  undefined1 local_64 [16];
  tagPAINTSTRUCT local_54;
  int local_14;
  HDC local_10;
  HDC local_c;
  int local_8;
  
  ptVar5 = &local_54;
  local_c = param_2;
  local_8 = param_1;
  pHVar3 = (HWND)FUN_00460b1c(param_1);
  uStack_8c = 0x657edb;
  BeginPaint(pHVar3,ptVar5);
  if (local_c == (HDC)0x0) {
    pHVar3 = (HWND)FUN_00460b1c(local_8);
    local_10 = GetDC(pHVar3);
  }
  else {
    local_10 = local_c;
  }
  local_14 = SaveDC(local_10);
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  cVar2 = FUN_0056b834(*(undefined4 *)(local_8 + 0x238),0);
  if (cVar2 == '\0') {
    FUN_00658278(local_8);
    uVar1 = *(undefined4 *)(local_8 + 0x16c);
    FUN_00407b64(0,0,*(undefined4 *)(local_8 + 0x48),local_64,*(undefined4 *)(local_8 + 0x4c));
    puVar9 = local_64;
    uVar8 = 1;
    uVar7 = 0;
    uVar6 = 0;
    pHVar4 = local_10;
    FUN_00407b64(uVar1,uVar1,0,local_74,0);
    FUN_0056fc60(local_8,*(undefined4 *)(local_8 + 0x238),local_74,uVar6,uVar7,uVar8,pHVar4,puVar9);
    FUN_00407b80(0,0,local_7c);
    in_stack_ffffff54 = 1;
    FUN_0051c1a0(local_10,local_8,*(undefined1 *)(*(int *)(local_8 + 0x238) + 0x80),1,0,local_7c);
    FUN_0051bf58(local_8);
    *(undefined1 *)(*(int *)(local_8 + 0x238) + 0x80) = 0;
  }
  *in_FS_OFFSET = in_stack_ffffff54;
  RestoreDC(local_10,local_14);
  if (local_c == (HDC)0x0) {
    pHVar4 = local_10;
    pHVar3 = (HWND)FUN_00460b1c(local_8);
    ReleaseDC(pHVar3,pHVar4);
  }
  ptVar5 = &local_54;
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  EndPaint(pHVar3,ptVar5);
  return;
}

