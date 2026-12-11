// rea decompile_all
// name: FUN_004673c8
// address: 0x4673c8
// body: available
// range: 0x4673c8-0x467468 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4673e7 (push 0x467469 followed by fs-segment stack chaining); handler 0x467469 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004673c8(int param_1)

{
  int *piVar1;
  HBITMAP pHVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b8 [128];
  undefined1 *puVar6;
  undefined4 uVar7;
  undefined1 local_1c [16];
  HDC local_c;
  int local_8;
  
  local_8 = param_1;
  local_c = GetDC((HWND)0x0);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_b8 + 0x8c;
  piVar1 = *(int **)(local_8 + 0x50);
  pHVar2 = CreateCompatibleBitmap(local_c,*(int *)(local_8 + 0x34),*(int *)(local_8 + 0x30));
  FUN_0043c548(piVar1,pHVar2);
  iVar3 = FUN_0043b8dc(piVar1);
  FUN_0043652c(*(undefined4 *)(iVar3 + 0x14),0);
  uVar4 = (**(code **)(*piVar1 + 0x20))();
  puVar6 = local_1c;
  uVar5 = (**(code **)(*piVar1 + 0x2c))();
  FUN_0042742c(0,0,uVar5,puVar6,uVar4);
  puVar6 = local_1c;
  uVar4 = FUN_0043b8dc(piVar1);
  FUN_00436904(uVar4,puVar6);
  *in_FS_OFFSET = uVar7;
  ReleaseDC((HWND)0x0,local_c);
  return;
}

