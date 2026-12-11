// rea decompile_all
// name: FUN_004b8a44
// address: 0x4b8a44
// body: available
// range: 0x4b8a44-0x4b8a67 inclusive
// range: 0x4b8c2a-0x4b8c31 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004b8a44(undefined4 param_1,undefined1 param_2,char *param_3,int param_4,int param_5,
                 char *param_6,char *param_7)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  char *pcStack_18;
  char *pcStack_10;
  char *pcStack_8;
  
  pcStack_8 = param_3;
  switch(param_2) {
  case 0:
    FUN_00403188(param_3,param_6,param_4);
    break;
  case 1:
    FUN_00403188(param_3,param_6,param_5);
    param_3 = param_3 + param_5;
    pcVar1 = param_6 + param_5;
    for (param_4 = param_4 - param_5; 0 < param_4; param_4 = param_4 + -1) {
      *pcVar1 = *param_3 + *param_6;
      param_3 = param_3 + 1;
      param_6 = param_6 + 1;
      pcVar1 = pcVar1 + 1;
    }
    break;
  case 2:
    for (; 0 < param_4; param_4 = param_4 + -1) {
      *param_6 = *param_3 + *param_7;
      param_3 = param_3 + 1;
      param_7 = param_7 + 1;
      param_6 = param_6 + 1;
    }
    break;
  case 3:
    pcStack_18 = param_6;
    if (-1 < param_5 + -1) {
      iVar3 = param_5;
      do {
        cVar2 = FUN_0043d9d8();
        *pcStack_18 = cVar2 + *pcStack_8;
        pcStack_8 = pcStack_8 + 1;
        pcStack_18 = pcStack_18 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    for (param_4 = param_4 - param_5; 0 < param_4; param_4 = param_4 + -1) {
      cVar2 = FUN_0043d9d8();
      *pcStack_18 = cVar2 + *pcStack_8;
      pcStack_8 = pcStack_8 + 1;
      pcStack_18 = pcStack_18 + 1;
    }
    break;
  case 4:
    pcStack_10 = param_7;
    pcStack_18 = param_6;
    if (-1 < param_5 + -1) {
      iVar3 = param_5;
      do {
        cVar2 = FUN_004b89d4(0,*pcStack_10,0);
        *pcStack_18 = cVar2 + *pcStack_8;
        pcStack_8 = pcStack_8 + 1;
        pcStack_10 = pcStack_10 + 1;
        pcStack_18 = pcStack_18 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    for (param_4 = param_4 - param_5; 0 < param_4; param_4 = param_4 + -1) {
      cVar2 = FUN_004b89d4(*param_6,*pcStack_10,*param_7);
      *pcStack_18 = cVar2 + *pcStack_8;
      pcStack_8 = pcStack_8 + 1;
      param_6 = param_6 + 1;
      pcStack_10 = pcStack_10 + 1;
      param_7 = param_7 + 1;
      pcStack_18 = pcStack_18 + 1;
    }
  }
  return;
}

