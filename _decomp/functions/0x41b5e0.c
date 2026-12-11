// rea decompile_all
// name: FUN_0041b5e0
// address: 0x41b5e0
// body: available
// range: 0x41b5e0-0x41b7be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041b5e0(VARIANTARG *param_1,VARIANTARG *param_2,code *param_3)

{
  ushort uVar1;
  char cVar2;
  uint uVar3;
  LONG *pLVar4;
  LONG *pLVar5;
  SAFEARRAYBOUND *pSVar6;
  int iVar7;
  void *local_324;
  void *local_320;
  SAFEARRAY *local_31c;
  SAFEARRAY *local_318;
  uint local_314;
  int local_310;
  code *local_30c;
  VARIANTARG *local_308;
  SAFEARRAYBOUND local_304 [64];
  LONG local_104 [64];
  
  local_30c = param_3;
  local_308 = param_1;
  if (((param_2->n1).n2.vt & 0x2000) == 0) {
    FUN_0041b084(0x80070057);
  }
  uVar1 = (param_2->n1).n2.vt;
  if ((uVar1 & 0xfff) == 0xc) {
    if ((uVar1 & 0x4000) == 0) {
      local_31c = (param_2->n1).n2.n3.parray;
    }
    else {
      local_31c = *(param_2->n1).n2.n3.pparray;
    }
    uVar3 = (uint)local_31c->cDims;
    local_314 = uVar3;
    if (-1 < (int)(uVar3 - 1)) {
      iVar7 = 0;
      pSVar6 = local_304;
      do {
        SafeArrayGetLBound(local_31c,iVar7 + 1,&pSVar6->lLbound);
        FUN_0041b084();
        SafeArrayGetUBound(local_31c,iVar7 + 1,&local_310);
        FUN_0041b084();
        pSVar6->cElements = (local_310 - pSVar6->lLbound) + 1;
        iVar7 = iVar7 + 1;
        pSVar6 = pSVar6 + 1;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
    local_318 = SafeArrayCreate(0xc,local_314,local_304);
    if (local_318 == (SAFEARRAY *)0x0) {
      FUN_0041addc();
    }
    FUN_0041b434(local_308);
    (local_308->n1).n2.vt = 0x200c;
    (local_308->n1).n2.n3.parray = local_318;
    if (-1 < (int)(local_314 - 1)) {
      pLVar4 = &local_304[0].lLbound;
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
      cVar2 = FUN_0041b554(iVar7);
      if (cVar2 != '\0') {
        SafeArrayPtrOfIndex(local_31c,local_104,&local_320);
        FUN_0041b084();
        SafeArrayPtrOfIndex(local_318,local_104,&local_324);
        FUN_0041b084();
        (*local_30c)(local_324,local_320);
      }
      cVar2 = FUN_0041b584(iVar7);
    } while (cVar2 != '\0');
  }
  else {
    VariantCopy(local_308,param_2);
    FUN_0041b084();
  }
  return;
}

