// rea decompile_all
// name: FUN_00419758
// address: 0x419758
// body: available
// range: 0x419758-0x4197af inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00419758(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int iVar4;
  int iVar5;
  undefined1 in_XMM0 [16];
  
  uVar3 = param_3 & 0xffffff80;
  uVar1 = param_1 + uVar3;
  if ((int)-uVar3 < DAT_0078ab48) {
    if ((uVar1 & 0xf) == 0) {
      iVar2 = FUN_00419444();
      iVar4 = extraout_EDX_01;
    }
    else {
      iVar2 = FUN_004196dc(uVar1,param_2 + uVar3);
      iVar4 = extraout_EDX_02;
    }
  }
  else if ((uVar1 & 0xf) == 0) {
    iVar2 = FUN_00419374();
    iVar4 = extraout_EDX;
  }
  else {
    iVar2 = FUN_00419674();
    iVar4 = extraout_EDX_00;
  }
  param_3 = param_3 & 0x7f;
  if (param_3 != 0) {
    iVar5 = -param_3;
    do {
      in_XMM0 = lddqu(in_XMM0,*(undefined1 (*) [16])(iVar5 + iVar2 + param_3));
      *(undefined1 (*) [16])(iVar5 + iVar4 + param_3) = in_XMM0;
      iVar5 = iVar5 + 0x10;
    } while (iVar5 != 0);
  }
  return;
}

