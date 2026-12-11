// rea decompile_all
// name: FUN_0040d0c8
// address: 0x40d0c8
// body: available
// range: 0x40d0c8-0x40d0fb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040d0c8(ulonglong *param_1,uint param_2,short param_3)

{
  float10 fVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  byte *unaff_ESI;
  byte *pbVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  int local_8;
  
  if (((char)param_3 == '\0') && (param_3 = 10, (*param_1 & 0x8000000000000000) != 0)) {
    local_8 = -(int)*param_1;
    FUN_0040d0fc(&local_8);
    unaff_ESI[-1] = 0x2d;
    return;
  }
  fVar1 = (float10)1;
  if ((*param_1 & 0x8000000000000000) == 0) {
    fVar8 = (float10)(longlong)*param_1;
  }
  else {
    fVar8 = (float10)0x7fffffffffffffff + fVar1 + (float10)(*param_1 & 0x7fffffffffffffff);
  }
  fVar6 = (float10)param_3;
  pbVar5 = unaff_ESI;
  do {
    pbVar5 = pbVar5 + -1;
    fVar7 = fVar8 - (float10)(unkint10)(fVar8 / fVar6) * fVar6;
    fVar8 = fVar8 / fVar6;
    local_8._0_1_ = (char)(short)ROUND(fVar7);
    bVar3 = (char)local_8 + 0x30;
    if (0x39 < bVar3) {
      bVar3 = (char)local_8 + 0x37;
    }
    *pbVar5 = bVar3;
  } while (fVar1 <= fVar8);
  ffree(fVar1);
  ffree(fVar8);
  ffree(fVar6);
  ffree(fVar8);
  iVar4 = param_2 - ((int)unaff_ESI - (int)pbVar5);
  if ((uint)((int)unaff_ESI - (int)pbVar5) <= param_2 && iVar4 != 0) {
    iVar2 = -iVar4;
    while (iVar4 = iVar4 + -1, iVar4 != 0) {
      (pbVar5 + iVar2)[iVar4] = 0x30;
    }
    pbVar5[iVar2] = 0x30;
  }
  return;
}

