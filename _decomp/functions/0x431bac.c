// rea decompile_all
// name: FUN_00431bac
// address: 0x431bac
// body: available
// range: 0x431bac-0x431cb5 inclusive
// range: 0x431ccd-0x431ce4 inclusive
// range: 0x431cf8-0x431d1a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431c1b (push 0x431d3a followed by fs-segment stack chaining); handler 0x431d3a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431c3a (push 0x431d1b followed by fs-segment stack chaining); handler 0x431d1b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431c90 (push 0x431ce5 followed by fs-segment stack chaining); handler 0x431ce5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431c9e (push 0x431cb6 followed by fs-segment stack chaining); handler 0x431cb6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431bac(int param_1)

{
  bool bVar1;
  DWORD DVar2;
  LONG LVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_54;
  undefined1 *puStackY_50;
  undefined1 *puStackY_4c;
  undefined4 uStackY_48;
  undefined4 uStack_3c;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  
  DVar2 = GetCurrentThreadId();
  if (DVar2 != *(DWORD *)PTR_DAT_00787764) {
    GetCurrentThreadId();
    puStack_2c = (undefined1 *)0x0;
    uStack_30 = 0x431bea;
    FUN_004125d8(PTR_DAT_00426f18,1,PTR_PTR_007870cc);
    uStack_30 = 0x431bef;
    FUN_00404c50();
  }
  if (param_1 < 1) {
    FUN_00431b60();
  }
  else {
    FUN_00431b6c(param_1);
  }
  puStack_2c = (undefined1 *)0x431c10;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac1c);
  puStack_2c = &LAB_00431d3a;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_3c = 0x431c2c;
  LVar3 = InterlockedExchange(&DAT_0077638c,0);
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  if ((LVar3 == 0) || (*(int *)(LVar3 + 8) < 1)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if ((bVar1) && (0 < *(int *)(LVar3 + 8))) {
    piVar4 = (int *)FUN_00428d5c(LVar3,0);
    FUN_00428be0(LVar3,0);
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac1c);
    uStackY_48 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_48;
    puStackY_50 = &LAB_00431cb6;
    uStackY_54 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_54;
    puStackY_4c = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*piVar4 + 8))(*(undefined4 *)(*piVar4 + 0xc));
    *in_FS_OFFSET = uStackY_54;
    *in_FS_OFFSET = uStackY_48;
    uStackY_48 = 0x431ce4;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac1c);
    return;
  }
  *in_FS_OFFSET = uStack_3c;
  FUN_004043ac(LVar3,uStack_3c,(int)register0x00000010 + -4);
  return;
}

