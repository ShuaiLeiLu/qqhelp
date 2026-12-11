// rea decompile_all
// name: FUN_005113dc
// address: 0x5113dc
// body: available
// range: 0x5113dc-0x5114f9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005113dc(float *param_1,undefined4 param_2,undefined4 param_3,double param_4,double param_5
                 )

{
  float fVar1;
  undefined4 uVar2;
  float *pfVar3;
  byte bVar4;
  undefined4 extraout_EDX;
  int iVar5;
  uint uVar6;
  
  iVar5 = -0x10;
  pfVar3 = param_1;
  do {
    pfVar3 = pfVar3 + 1;
    FUN_00403488();
    uVar2 = FUN_004034f4();
    *pfVar3 = (float)CONCAT44(extraout_EDX,uVar2);
    iVar5 = iVar5 + 1;
  } while (iVar5 != 0x11);
  fVar1 = 0.0;
  iVar5 = 0x21;
  pfVar3 = param_1;
  do {
    pfVar3 = pfVar3 + 1;
    fVar1 = fVar1 + *pfVar3;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  iVar5 = 0x21;
  pfVar3 = param_1;
  do {
    pfVar3 = pfVar3 + 1;
    *pfVar3 = *pfVar3 / fVar1;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  fVar1 = 0.0;
  for (bVar4 = 0x10; (fVar1 < (float)param_4 / (_DAT_005114fc * (float)param_5) && (1 < bVar4));
      bVar4 = bVar4 - 1) {
    fVar1 = _DAT_005114fc * param_1[bVar4 + 0x11] + fVar1;
  }
  *(byte *)param_1 = bVar4;
  fVar1 = 0.0;
  uVar6 = (uint)bVar4;
  if ((int)-uVar6 <= (int)(uint)bVar4) {
    iVar5 = bVar4 + uVar6 + 1;
    pfVar3 = param_1 + (0x11 - uVar6);
    do {
      fVar1 = fVar1 + *pfVar3;
      pfVar3 = pfVar3 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  bVar4 = *(byte *)param_1;
  uVar6 = (uint)bVar4;
  if ((int)-uVar6 <= (int)(uint)bVar4) {
    iVar5 = bVar4 + uVar6 + 1;
    param_1 = param_1 + (0x11 - uVar6);
    do {
      *param_1 = *param_1 / fVar1;
      param_1 = param_1 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}

