// rea decompile_all
// name: FUN_00459388
// address: 0x459388
// body: available
// range: 0x459388-0x459439 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00459388(void)

{
  int iVar1;
  int *piVar2;
  uint extraout_EDX;
  undefined1 auStack_1c [16];
  
  piVar2 = (int *)FUN_0040478c();
  FUN_00479708(*(undefined4 *)PTR_DAT_007870d0,piVar2);
  iVar1 = piVar2[0x28];
  if ((iVar1 == 0) || ((*(byte *)(iVar1 + 0x1c) & 8) != 0)) {
    (**(code **)(*piVar2 + 0x68))(piVar2,0);
  }
  else {
    FUN_0045b388(iVar1,0xb039,0,piVar2);
    (**(code **)(*piVar2 + 0x68))(piVar2,0);
    FUN_00459b50(piVar2,auStack_1c);
    FUN_004045b4(piVar2,0xffffffff,auStack_1c);
    piVar2[0x28] = 0;
  }
  FUN_004043ac(piVar2[0x1b]);
  piVar2[0x1b] = 0;
  FUN_004043ac(piVar2[0x1d]);
  FUN_004043ac(piVar2[0x1a]);
  FUN_0040e034(piVar2[0x19]);
  FUN_00432314(piVar2,extraout_EDX & 0xfffffffc);
  if ('\0' < (char)extraout_EDX) {
    FUN_00404774(piVar2);
  }
  return;
}

