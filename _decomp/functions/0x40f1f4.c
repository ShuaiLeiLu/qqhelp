// rea decompile_all
// name: FUN_0040f1f4
// address: 0x40f1f4
// body: available
// range: 0x40f1f4-0x40f2ae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0040f1f4(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int unaff_EBP;
  byte *pbVar8;
  byte *pbVar7;
  byte *pbVar9;
  byte bVar10;
  
  bVar10 = 0;
  if (*(char *)(unaff_EBP + -0x11) == '\0') {
    iVar4 = (int)*(short *)(unaff_EBP + -0x30);
    if (iVar4 <= *(int *)(unaff_EBP + -0x18)) {
      iVar4 = *(int *)(unaff_EBP + -0x18);
    }
    iVar6 = (int)*(short *)(unaff_EBP + -0x30) - *(int *)(unaff_EBP + -0x18);
  }
  else {
    iVar4 = *(int *)(unaff_EBP + -0x18);
    iVar6 = 0;
  }
  *(int *)(unaff_EBP + -0x44) = iVar4;
  *(int *)(unaff_EBP + -0x48) = iVar6;
  pbVar8 = *(byte **)(unaff_EBP + -0x34);
  pbVar9 = *(byte **)(unaff_EBP + -4);
  iVar4 = unaff_EBP + -0x2d;
  if ((*(char *)(unaff_EBP + -0x2e) != '\0') && (pbVar8 == *(byte **)(unaff_EBP + 8))) {
    *pbVar9 = 0x2d;
    pbVar9 = pbVar9 + 1;
  }
LAB_0040f231:
  do {
    while( true ) {
      do {
        while( true ) {
          pbVar7 = pbVar8 + (uint)bVar10 * -2 + 1;
          bVar1 = *pbVar8;
          pbVar8 = pbVar7;
          if ((bVar1 != 0x23) && (bVar1 != 0x30)) break;
          FUN_0040f2af();
        }
      } while ((bVar1 == 0x2e) || (bVar1 == 0x2c));
      if ((bVar1 != 0x27) && (bVar1 != 0x22)) break;
      while( true ) {
        bVar2 = *pbVar7;
        pbVar8 = pbVar7 + (uint)bVar10 * -2 + 1;
        if (bVar2 == bVar1) break;
        if (bVar2 == 0) goto LAB_0040f2a9;
        *pbVar9 = bVar2;
        pbVar7 = pbVar7 + (uint)bVar10 * -2 + 1;
        pbVar9 = pbVar9 + (uint)bVar10 * -2 + 1;
      }
    }
    if ((bVar1 == 0x45) || (bVar1 == 0x65)) {
      bVar2 = *pbVar7;
      uVar3 = CONCAT11(bVar2,bVar1);
      if (bVar2 == 0x2b) break;
      if (bVar2 == 0x2d) {
        uVar3 = (ushort)bVar1;
        break;
      }
    }
    else if ((bVar1 == 0x3b) || (uVar3 = (ushort)bVar1, bVar1 == 0)) {
LAB_0040f2a9:
      return (int)pbVar9 - *(int *)(unaff_EBP + -4);
    }
    *pbVar9 = (byte)uVar3;
    pbVar9 = pbVar9 + (uint)bVar10 * -2 + 1;
  } while( true );
  uVar5 = 0xffffffff;
  do {
    uVar5 = uVar5 + 1;
    pbVar7 = pbVar7 + 1;
  } while (*pbVar7 == 0x30);
  if (3 < uVar5) {
    uVar5 = 4;
  }
  FUN_0040ea3c(uVar3,(int)*(short *)(unaff_EBP + -0x30) - *(int *)(unaff_EBP + -0x18),uVar5,iVar4);
  pbVar8 = pbVar7;
  goto LAB_0040f231;
}

