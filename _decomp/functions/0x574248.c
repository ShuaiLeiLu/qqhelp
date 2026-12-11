// rea decompile_all
// name: FUN_00574248
// address: 0x574248
// body: available
// range: 0x574248-0x5742b4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00574248(LONG *param_1)

{
  LONG LVar1;
  LONG LVar2;
  POINT pt;
  undefined *puVar3;
  int iVar4;
  undefined4 uVar5;
  BOOL BVar6;
  int iVar7;
  LONG LVar8;
  LONG LVar9;
  RECT local_20;
  
  puVar3 = PTR_DAT_007876e4;
  LVar1 = *param_1;
  LVar2 = param_1[1];
  iVar4 = FUN_004782e4(*(undefined4 *)PTR_DAT_007876e4);
  if (-1 < iVar4 + -1) {
    iVar7 = 0;
    do {
      LVar8 = LVar1;
      LVar9 = LVar2;
      uVar5 = FUN_004782d0(*(undefined4 *)puVar3,iVar7);
      FUN_00574218(uVar5,&local_20);
      pt.y = LVar9;
      pt.x = LVar8;
      BVar6 = PtInRect(&local_20,pt);
      if (BVar6 != 0) {
        uVar5 = FUN_004782d0(*(undefined4 *)puVar3,iVar7);
        return uVar5;
      }
      iVar7 = iVar7 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return 0;
}

