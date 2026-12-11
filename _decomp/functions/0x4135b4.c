// rea decompile_all
// name: FUN_004135b4
// address: 0x4135b4
// body: available
// range: 0x4135b4-0x41370b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004135b4(void)

{
  char cVar1;
  LCID LVar2;
  int iVar3;
  CHAR *pCVar4;
  WORD *pWVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined1 uVar8;
  WORD local_19e [129];
  CHAR local_9c [128];
  LPCSTR local_1c;
  
  DAT_0078a968 = 0x409;
  DAT_0078a96c = 9;
  DAT_0078a970 = 1;
  LVar2 = GetThreadLocale();
  if (LVar2 != 0) {
    DAT_0078a968 = LVar2;
  }
  if ((ushort)LVar2 != 0) {
    DAT_0078a96c = (uint)((ushort)LVar2 & 0x3ff);
    DAT_0078a970 = (LVar2 & 0xffff) >> 10;
  }
  puVar6 = &DAT_0041370c;
  puVar7 = &DAT_00775858;
  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  if (DAT_00775810 == 2) {
    cVar1 = FUN_0041359c();
    uVar8 = cVar1 == '\0';
    if ((bool)uVar8) {
      FUN_0041353c();
      FUN_00403dc8(&DAT_00775858,&DAT_0041370c,0x20);
      DAT_0078a974 = !(bool)uVar8;
      if ((bool)DAT_0078a974) {
        DAT_0078a975 = 0;
      }
      else {
        iVar3 = 0x80;
        pCVar4 = local_9c;
        do {
          *pCVar4 = (CHAR)iVar3;
          iVar3 = iVar3 + 1;
          pCVar4 = pCVar4 + 1;
        } while (iVar3 != 0x100);
        local_1c = local_9c;
        GetStringTypeExA(DAT_0078a968,2,local_1c,0x80,local_19e);
        iVar3 = 0x80;
        pWVar5 = local_19e;
        do {
          if (*pWVar5 == 2) {
            DAT_0078a975 = *pWVar5 == 2;
            return;
          }
          pWVar5 = pWVar5 + 1;
          iVar3 = iVar3 + -1;
          DAT_0078a975 = 0;
        } while (iVar3 != 0);
      }
    }
    else {
      DAT_0078a975 = 0;
      DAT_0078a974 = 0;
    }
  }
  else {
    iVar3 = GetSystemMetrics(0x4a);
    DAT_0078a975 = iVar3 != 0;
    iVar3 = GetSystemMetrics(0x2a);
    DAT_0078a974 = iVar3 != 0;
    if ((bool)DAT_0078a974) {
      FUN_0041353c();
    }
  }
  return;
}

