// rea decompile_all
// name: FUN_0041953c
// address: 0x41953c
// body: available
// range: 0x41953c-0x419593 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041953c(int param_1,int param_2,uint param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int iVar9;
  int iVar10;
  
  uVar8 = param_3 & 0xffffff80;
  uVar6 = param_1 + uVar8;
  if ((int)-uVar8 < DAT_0078ab48) {
    if ((uVar6 & 0xf) == 0) {
      iVar7 = FUN_00419444();
      iVar9 = extraout_EDX_01;
    }
    else {
      iVar7 = FUN_004194c0(uVar6,param_2 + uVar8);
      iVar9 = extraout_EDX_02;
    }
  }
  else if ((uVar6 & 0xf) == 0) {
    iVar7 = FUN_00419374();
    iVar9 = extraout_EDX;
  }
  else {
    iVar7 = FUN_004193dc();
    iVar9 = extraout_EDX_00;
  }
  param_3 = param_3 & 0x7f;
  if (param_3 != 0) {
    iVar10 = -param_3;
    do {
      puVar1 = (undefined4 *)(iVar10 + iVar7 + param_3);
      uVar3 = puVar1[1];
      uVar4 = puVar1[2];
      uVar5 = puVar1[3];
      puVar2 = (undefined4 *)(iVar10 + iVar9 + param_3);
      *puVar2 = *puVar1;
      puVar2[1] = uVar3;
      puVar2[2] = uVar4;
      puVar2[3] = uVar5;
      iVar10 = iVar10 + 0x10;
    } while (iVar10 != 0);
  }
  return;
}

