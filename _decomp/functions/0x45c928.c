// rea decompile_all
// name: FUN_0045c928
// address: 0x45c928
// body: available
// range: 0x45c928-0x45c9fa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045c928(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  uint extraout_EDX;
  
  piVar1 = (int *)FUN_0040478c();
  FUN_00432568(piVar1);
  if ((char)piVar1[0x6a] != '\0') {
    *(undefined1 *)(piVar1 + 0x6a) = 0;
    FUN_00457e48(piVar1,0);
  }
  FUN_00407300(piVar1 + 0x5f);
  FUN_004043ac(piVar1[0x5e]);
  if (piVar1[0xc] != 0) {
    FUN_0045d5d4(piVar1,1);
  }
  if (piVar1[0x60] != 0) {
    (**(code **)(*piVar1 + 0xac))();
  }
  iVar2 = FUN_0045d814(piVar1);
  while (iVar2 != 0) {
    piVar3 = (int *)FUN_0045d7d8(piVar1,iVar2 + -1);
    FUN_0045d640(piVar1,piVar3);
    (**(code **)(*piVar3 + -4))(piVar3,1);
    iVar2 = FUN_0045d814(piVar1);
  }
  FUN_004043ac(piVar1[0x5c]);
  if (piVar1[99] != 0) {
    FUN_00433440();
  }
  FUN_00459388(piVar1,extraout_EDX & 0xfffffffc);
  if ('\0' < (char)extraout_EDX) {
    FUN_00404774(piVar1);
  }
  return;
}

