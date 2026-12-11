// rea decompile_all
// name: FUN_005dc974
// address: 0x5dc974
// body: available
// range: 0x5dc974-0x5dca16 inclusive
// range: 0x5dca28-0x5dca38 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc9d8 (push 0x5dca17 followed by fs-segment stack chaining); handler 0x5dca17 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dc974(void)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  if (*(int *)PTR_DAT_00787300 != 0) {
    uStack_14 = (undefined1 *)0x0;
    puStack_18 = (undefined1 *)0x5dc98f;
    (**(code **)PTR_DAT_00787300)();
  }
  uStack_14 = (undefined1 *)0x5dc995;
  FUN_005d97c0();
  uStack_14 = (undefined1 *)0x5dc99a;
  FUN_005d9690();
  uStack_14 = (undefined1 *)0x5dc9a4;
  FUN_00414340(&DAT_007826e0);
  uStack_14 = (undefined1 *)0x5dc9ae;
  FUN_00414340(&DAT_007826e4);
  uStack_14 = (undefined1 *)0x5dc9b8;
  FUN_00414340(&DAT_007826e8);
  if (DAT_007826ec == 0) {
    uStack_14 = (undefined1 *)0x5dca34;
    FUN_005c8288(DAT_007826dc,0);
    return;
  }
  uStack_14 = (undefined1 *)0x5dc9cb;
  piVar2 = (int *)FUN_0042922c(DAT_007826ec);
  puStack_18 = &LAB_005dca17;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = piVar2[2];
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      FUN_00428d5c(piVar2,iVar4);
      FUN_004043ac();
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  (**(code **)(*piVar2 + 8))();
  puVar1 = uStack_14;
  *in_FS_OFFSET = uStack_1c;
  uStack_14 = &DAT_005dca1e;
  puStack_18 = (undefined1 *)0x5dca16;
  FUN_00429290(DAT_007826ec,uStack_1c,puVar1);
  return;
}

