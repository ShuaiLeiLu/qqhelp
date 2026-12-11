// rea decompile_all
// name: FUN_0046e648
// address: 0x46e648
// body: available
// range: 0x46e648-0x46e6ee inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0046e648(undefined4 param_1,HMENU param_2,UINT param_3,UINT param_4,int param_5,
                LPSTR param_6)

{
  char cVar1;
  UINT UVar2;
  HMENU pHVar3;
  int iVar4;
  int local_8;
  
  cVar1 = FUN_0046dd24(param_1);
  if (cVar1 == '\0') {
    iVar4 = GetMenuStringA(param_2,param_3,param_6,param_5,param_4);
  }
  else {
    local_8 = 0;
    UVar2 = GetMenuState(param_2,param_3,param_4);
    if ((UVar2 & 0x10) == 0) {
      UVar2 = GetMenuItemID(param_2,param_3);
      if (UVar2 != 0xffffffff) {
        local_8 = FUN_0046dba0(param_1,UVar2,0);
      }
    }
    else {
      pHVar3 = GetSubMenu(param_2,param_3);
      local_8 = FUN_0046dba0(param_1,pHVar3,1);
    }
    if (local_8 == 0) {
      iVar4 = 0;
    }
    else {
      *param_6 = '\0';
      FUN_0040de80(param_6,*(undefined4 *)(local_8 + 0x30),param_5);
      iVar4 = FUN_0040ddbc(param_6);
    }
  }
  return iVar4;
}

