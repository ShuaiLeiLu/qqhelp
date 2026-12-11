// rea decompile_all
// name: FUN_00406558
// address: 0x406558
// body: available
// range: 0x406558-0x406614 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00406558(int param_1,int param_2,undefined4 param_3,int param_4,uint param_5)

{
  char cVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int extraout_EDX;
  uint extraout_EDX_00;
  int iVar3;
  char acStack_26 [33];
  char local_5;
  
  local_5 = 0x7fffffff < param_5;
  iVar3 = 0;
  do {
    iVar2 = iVar3;
    cVar1 = FUN_0040649c(param_4,param_5,param_3,10,0);
    if (extraout_EDX < 0) {
      cVar1 = -cVar1;
    }
    acStack_26[iVar2 + 1] = cVar1 + '0';
    iVar3 = iVar2 + 1;
    param_4 = FUN_00406420(param_4,param_5,extraout_ECX,10,0);
    param_5 = extraout_EDX_00;
    param_3 = extraout_ECX_00;
  } while ((extraout_EDX_00 != 0) || (param_4 != 0));
  if (local_5 != '\0') {
    acStack_26[iVar2 + 2] = '-';
    iVar3 = iVar2 + 2;
  }
  if (0xff < param_1) {
    param_1 = 0xff;
  }
  iVar2 = 1;
  if (0 < param_1 - iVar3) {
    do {
      *(undefined1 *)(param_2 + iVar2) = 0x20;
      iVar2 = iVar2 + 1;
    } while (iVar2 <= param_1 - iVar3);
  }
  for (; 0 < iVar3; iVar3 = iVar3 + -1) {
    *(char *)(param_2 + iVar2) = acStack_26[iVar3];
    iVar2 = iVar2 + 1;
  }
  FUN_00403438(param_2,iVar2 + -1);
  return;
}

