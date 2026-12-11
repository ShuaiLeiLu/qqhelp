// rea decompile_all
// name: FUN_0041b23c
// address: 0x41b23c
// body: available
// range: 0x41b23c-0x41b3b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041b23c(VARIANTARG *param_1)

{
  ushort uVar1;
  char cVar2;
  uint uVar3;
  LONG *pLVar4;
  LONG *pLVar5;
  int *piVar6;
  int iVar7;
  void *local_318;
  uint local_314;
  int local_310;
  SAFEARRAY *local_30c;
  VARIANTARG *local_308;
  int local_304;
  LONG local_300 [127];
  LONG local_104 [64];
  
  local_308 = param_1;
  if (((param_1->n1).n2.vt & 0x2000) == 0) {
    FUN_0041b084(0x80070057);
  }
  uVar1 = (local_308->n1).n2.vt;
  if ((uVar1 & 0xfff) == 0xc) {
    if ((uVar1 & 0x4000) == 0) {
      local_30c = (local_308->n1).n2.n3.parray;
    }
    else {
      local_30c = *(local_308->n1).n2.n3.pparray;
    }
    uVar3 = (uint)local_30c->cDims;
    local_314 = uVar3;
    if (-1 < (int)(uVar3 - 1)) {
      iVar7 = 0;
      piVar6 = &local_304;
      do {
        SafeArrayGetLBound(local_30c,iVar7 + 1,piVar6 + 1);
        FUN_0041b084();
        SafeArrayGetUBound(local_30c,iVar7 + 1,&local_310);
        FUN_0041b084();
        *piVar6 = (local_310 - piVar6[1]) + 1;
        iVar7 = iVar7 + 1;
        piVar6 = piVar6 + 2;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
    if (-1 < (int)(local_314 - 1)) {
      pLVar4 = local_300;
      pLVar5 = local_104;
      uVar3 = local_314;
      do {
        *pLVar5 = *pLVar4;
        pLVar5 = pLVar5 + 1;
        pLVar4 = pLVar4 + 2;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
    do {
      iVar7 = local_314 - 1;
      cVar2 = FUN_0041b1b0(iVar7);
      if (cVar2 != '\0') {
        SafeArrayPtrOfIndex(local_30c,local_104,&local_318);
        FUN_0041b084();
        FUN_0041b434(local_318);
      }
      cVar2 = FUN_0041b1e0(iVar7);
    } while (cVar2 != '\0');
  }
  VariantClear(local_308);
  FUN_0041b084();
  return;
}

