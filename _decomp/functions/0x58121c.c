// rea decompile_all
// name: FUN_0058121c
// address: 0x58121c
// body: available
// range: 0x58121c-0x581478 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0058121c(uint param_1,byte *param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  
  uVar17 = param_1 >> 0x10;
  param_1 = param_1 & 0xffff;
  if (param_3 == 1) {
    param_1 = param_1 + *param_2;
    if (0xfff0 < param_1) {
      param_1 = param_1 - 0xfff1;
    }
    uVar17 = uVar17 + param_1;
    if (0xfff0 < uVar17) {
      uVar17 = uVar17 - 0xfff1;
    }
    param_1 = uVar17 << 0x10 | param_1;
  }
  else if (param_2 == (byte *)0x0) {
    param_1 = 1;
  }
  else if (param_3 < 0x10) {
    while (param_3 != 0) {
      param_1 = param_1 + *param_2;
      param_2 = param_2 + 1;
      uVar17 = uVar17 + param_1;
      param_3 = param_3 - 1;
    }
    if (0xfff0 < param_1) {
      param_1 = param_1 - 0xfff1;
    }
    param_1 = uVar17 % 0xfff1 << 0x10 | param_1;
  }
  else {
    while (0x15af < param_3) {
      param_3 = param_3 - 0x15b0;
      iVar1 = 0x15b;
      do {
        iVar2 = param_1 + *param_2;
        iVar3 = iVar2 + (uint)param_2[1];
        iVar4 = iVar3 + (uint)param_2[2];
        iVar5 = iVar4 + (uint)param_2[3];
        iVar6 = iVar5 + (uint)param_2[4];
        iVar7 = iVar6 + (uint)param_2[5];
        iVar8 = iVar7 + (uint)param_2[6];
        iVar9 = iVar8 + (uint)param_2[7];
        iVar10 = iVar9 + (uint)param_2[8];
        iVar11 = iVar10 + (uint)param_2[9];
        iVar12 = iVar11 + (uint)param_2[10];
        iVar13 = iVar12 + (uint)param_2[0xb];
        iVar14 = iVar13 + (uint)param_2[0xc];
        iVar15 = iVar14 + (uint)param_2[0xd];
        iVar16 = iVar15 + (uint)param_2[0xe];
        param_1 = iVar16 + (uint)param_2[0xf];
        uVar17 = uVar17 + iVar2 + iVar3 + iVar4 + iVar5 + iVar6 + iVar7 + iVar8 + iVar9 + iVar10 +
                 iVar11 + iVar12 + iVar13 + iVar14 + iVar15 + iVar16 + param_1;
        param_2 = param_2 + 0x10;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
      param_1 = param_1 % 0xfff1;
      uVar17 = uVar17 % 0xfff1;
    }
    if (param_3 != 0) {
      for (; 0xf < param_3; param_3 = param_3 - 0x10) {
        iVar1 = param_1 + *param_2;
        iVar2 = iVar1 + (uint)param_2[1];
        iVar3 = iVar2 + (uint)param_2[2];
        iVar4 = iVar3 + (uint)param_2[3];
        iVar5 = iVar4 + (uint)param_2[4];
        iVar6 = iVar5 + (uint)param_2[5];
        iVar7 = iVar6 + (uint)param_2[6];
        iVar8 = iVar7 + (uint)param_2[7];
        iVar9 = iVar8 + (uint)param_2[8];
        iVar10 = iVar9 + (uint)param_2[9];
        iVar11 = iVar10 + (uint)param_2[10];
        iVar12 = iVar11 + (uint)param_2[0xb];
        iVar13 = iVar12 + (uint)param_2[0xc];
        iVar14 = iVar13 + (uint)param_2[0xd];
        iVar15 = iVar14 + (uint)param_2[0xe];
        param_1 = iVar15 + (uint)param_2[0xf];
        uVar17 = uVar17 + iVar1 + iVar2 + iVar3 + iVar4 + iVar5 + iVar6 + iVar7 + iVar8 + iVar9 +
                 iVar10 + iVar11 + iVar12 + iVar13 + iVar14 + iVar15 + param_1;
        param_2 = param_2 + 0x10;
      }
      while (param_3 != 0) {
        param_1 = param_1 + *param_2;
        param_2 = param_2 + 1;
        uVar17 = uVar17 + param_1;
        param_3 = param_3 - 1;
      }
      param_1 = param_1 % 0xfff1;
      uVar17 = uVar17 % 0xfff1;
    }
    param_1 = uVar17 << 0x10 | param_1;
  }
  return param_1;
}

