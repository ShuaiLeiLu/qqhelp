// rea decompile_all
// name: FUN_005dc854
// address: 0x5dc854
// body: available
// range: 0x5dc854-0x5dc963 inclusive
// range: 0x5dc96b-0x5dc970 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc86d (push 0x5dc964 followed by fs-segment stack chaining); handler 0x5dc964 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_005dc854(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  puStack_c = (undefined1 *)0x5dc862;
  uStack_8 = param_3;
  FUN_005c8224(DAT_007826dc);
  puStack_10 = &LAB_005dc964;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_005c823c(DAT_007826dc);
  if (cVar2 == '\0') {
    cVar2 = FUN_005d1ec8();
    uStack_8 = CONCAT13(cVar2,(undefined3)uStack_8);
    if (cVar2 == '\0') {
      FUN_00404cfc();
    }
    else {
      (**(code **)PTR_DAT_00786660)();
      (**(code **)PTR_DAT_00786d14)();
      FUN_005d97b0();
      (**(code **)PTR_DAT_00786f30)();
      iVar3 = (**(code **)PTR_DAT_007864ec)();
      uStack_8 = CONCAT13(0 < iVar3,(undefined3)uStack_8);
      if (0 < iVar3) {
        _DAT_007826e0 = FUN_004416d8(PTR_PTR_00595404,1);
        DAT_007826e4 = FUN_004416d8(PTR_PTR_00595404,1);
        DAT_007826e8 = FUN_004416d8(PTR_PTR_00595404,1);
        DAT_007826ec = FUN_004290d4(PTR_DAT_00426144,1);
        FUN_005dc7b0();
        (**(code **)PTR_DAT_00787300)();
        FUN_005c8288(DAT_007826dc,1,&LAB_005dc738);
        puVar1 = puStack_c;
        uStack_8 = CONCAT13(1,(undefined3)uStack_8);
        *in_FS_OFFSET = uStack_14;
        puStack_c = (undefined1 *)0x5dc96b;
        puStack_10 = (undefined1 *)0x5dc963;
        uVar4 = FUN_005c8230(DAT_007826dc,uStack_14,puVar1);
        return uVar4;
      }
      FUN_00404cfc();
    }
  }
  else {
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    FUN_00404cfc();
  }
  return uStack_8 >> 0x18;
}

