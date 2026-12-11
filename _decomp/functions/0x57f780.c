// rea decompile_all
// name: FUN_0057f780
// address: 0x57f780
// body: available
// range: 0x57f780-0x57f7ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057f780(int param_1,uint param_2,short *param_3)

{
  ushort uVar1;
  int iVar2;
  short *psVar3;
  ushort *puVar4;
  short sVar5;
  uint uVar6;
  short asStack_2c [16];
  
  sVar5 = 0;
  iVar2 = 1;
  psVar3 = asStack_2c;
  do {
    psVar3 = psVar3 + 1;
    sVar5 = (*param_3 + sVar5) * 2;
    *psVar3 = sVar5;
    iVar2 = iVar2 + 1;
    param_3 = param_3 + 1;
  } while (iVar2 < 0x10);
  iVar2 = 0;
  puVar4 = (ushort *)(param_1 + 2);
  if (param_2 < 0x80000000) {
    do {
      uVar6 = (uint)*puVar4;
      if (uVar6 != 0) {
        sVar5 = asStack_2c[uVar6];
        asStack_2c[uVar6] = asStack_2c[uVar6] + 1;
        uVar1 = FUN_00581088(sVar5,uVar6);
        puVar4[-1] = uVar1;
      }
      iVar2 = iVar2 + 1;
      puVar4 = puVar4 + 2;
    } while (iVar2 <= (int)param_2);
  }
  return;
}

