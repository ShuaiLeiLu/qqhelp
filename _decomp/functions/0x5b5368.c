// rea decompile_all
// name: FUN_005b5368
// address: 0x5b5368
// body: available
// range: 0x5b5368-0x5b53fe inclusive
// range: 0x5b541f-0x5b544a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_005b5368(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined *local_30;
  undefined *local_2c;
  char *local_28;
  char *local_24;
  char *local_20;
  char *local_1c;
  char *local_18;
  char *local_14;
  
  iVar4 = 0;
  iVar5 = 0;
  puVar3 = &DAT_0077f828;
  do {
    cVar1 = FUN_0059a348(*puVar3,param_1);
    if (cVar1 != '\0') {
      return iVar5;
    }
    iVar5 = iVar5 + 1;
    puVar3 = puVar3 + 1;
  } while ((short)iVar5 != 0x390);
  local_30 = &DAT_005b5454;
  local_2c = &DAT_005b5464;
  local_28 = s_UTF16_005b5474;
  local_24 = s_UTF16LE_005b5484;
  local_20 = s_UTF16BE_005b5494;
  local_1c = s_UTF32_005b54a4;
  local_18 = s_UTF32LE_005b54b4;
  local_14 = s_UTF32BE_005b54c4;
  uVar2 = FUN_0059766c(param_1,&local_30,7,0);
  switch(uVar2) {
  case 0:
    iVar4 = 0x336;
    break;
  case 1:
    iVar4 = 0x2b0;
    break;
  case 2:
  case 3:
    iVar4 = 0x2a7;
    break;
  case 4:
    iVar4 = 0x2a6;
    break;
  case 5:
  case 6:
    iVar4 = 0x2ad;
    break;
  case 7:
    iVar4 = 0x2ac;
  }
  return iVar4;
}

