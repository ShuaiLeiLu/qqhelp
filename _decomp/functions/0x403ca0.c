// rea decompile_all
// name: FUN_00403ca0
// address: 0x403ca0
// body: available
// range: 0x403ca0-0x403d70 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00403ca0(byte *param_1,int *param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  byte bVar5;
  byte *pbVar6;
  byte *pbVar7;
  int iVar8;
  
  pbVar7 = (byte *)0x0;
  if (param_1 == (byte *)0x0) {
LAB_00403d16:
    uVar2 = 0;
    pbVar7 = pbVar7 + 1;
  }
  else {
    uVar2 = 0;
    pbVar7 = param_1;
    do {
      pbVar6 = pbVar7;
      bVar4 = *pbVar6;
      pbVar7 = pbVar6 + 1;
    } while (bVar4 == 0x20);
    bVar1 = false;
    if (bVar4 == 0x2d) {
      bVar1 = true;
LAB_00403d26:
      bVar4 = *pbVar7;
      pbVar7 = pbVar6 + 2;
    }
    else if (bVar4 == 0x2b) goto LAB_00403d26;
    if (((bVar4 == 0x24) || (bVar4 == 0x78)) || (bVar4 == 0x58)) {
LAB_00403d2b:
      bVar4 = *pbVar7;
      pbVar7 = pbVar7 + 1;
      uVar3 = uVar2;
      if (bVar4 != 0) {
        do {
          if (0x60 < bVar4) {
            bVar4 = bVar4 - 0x20;
          }
          bVar5 = bVar4 - 0x30;
          uVar2 = uVar3;
          if (9 < bVar5) {
            if (5 < (byte)(bVar4 + 0xbf)) goto LAB_00403d1f;
            bVar5 = bVar4 - 0x37;
          }
          if (0xfffffff < uVar3) goto LAB_00403d1f;
          uVar3 = uVar3 * 0x10 + (uint)bVar5;
          bVar4 = *pbVar7;
          pbVar7 = pbVar7 + 1;
        } while (bVar4 != 0);
        if (bVar1) {
          uVar3 = -uVar3;
        }
LAB_00403d68:
        iVar8 = 0;
        goto LAB_00403d6b;
      }
      goto LAB_00403d16;
    }
    if (bVar4 != 0x30) {
      if (bVar4 != 0) goto LAB_00403cf2;
      goto LAB_00403d1f;
    }
    bVar4 = *pbVar7;
    pbVar7 = pbVar7 + 1;
    if ((bVar4 == 0x78) || (bVar4 == 0x58)) goto LAB_00403d2b;
    while (bVar4 != 0) {
LAB_00403cf2:
      if ((9 < (byte)(bVar4 - 0x30)) || (0xccccccc < uVar2)) goto LAB_00403d1f;
      uVar2 = uVar2 * 10 + (uint)(byte)(bVar4 - 0x30);
      bVar4 = *pbVar7;
      pbVar7 = pbVar7 + 1;
    }
    if (bVar1) {
      uVar3 = -uVar2;
      if ((uVar3 == 0 || 0 < (int)uVar2) || (uVar2 = uVar3, (int)uVar3 < 0)) goto LAB_00403d68;
    }
    else {
      uVar3 = uVar2;
      if (-1 < (int)uVar2) goto LAB_00403d68;
    }
  }
LAB_00403d1f:
  iVar8 = (int)pbVar7 - (int)param_1;
  uVar3 = uVar2;
LAB_00403d6b:
  *param_2 = iVar8;
  return uVar3;
}

