// rea decompile_all
// name: FUN_004604d0
// address: 0x4604d0
// body: available
// range: 0x4604d0-0x4605a6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004604d0(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  BOOL BVar2;
  LONG *pLVar3;
  byte bVar4;
  LONG aLStackY_181c [1517];
  LONG local_40 [4];
  WINDOWPLACEMENT local_30;
  
  bVar4 = 0;
  if ((((param_2 == *(int *)(param_1 + 0x40)) && (param_3 == *(int *)(param_1 + 0x44))) &&
      (param_5 == *(int *)(param_1 + 0x48))) && (param_4 == *(int *)(param_1 + 0x4c))) {
    return;
  }
  cVar1 = FUN_00460e20(param_1);
  if ((cVar1 == '\0') || (BVar2 = IsIconic(*(HWND *)(param_1 + 0x180)), BVar2 != 0)) {
    *(int *)(param_1 + 0x40) = param_2;
    *(int *)(param_1 + 0x44) = param_3;
    *(int *)(param_1 + 0x48) = param_5;
    *(int *)(param_1 + 0x4c) = param_4;
    cVar1 = FUN_00460e20(param_1);
    if (cVar1 != '\0') {
      local_30.length = 0x2c;
      GetWindowPlacement(*(HWND *)(param_1 + 0x180),&local_30);
      FUN_00459b50(param_1,local_40);
      local_30.rcNormalPosition.left = local_40[0];
      pLVar3 = (LONG *)((int)&local_30 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 0x24);
      *(LONG *)((int)&local_30 + (uint)bVar4 * -8 + 0x20) = aLStackY_181c[(uint)bVar4 * -2 + 0x5f8];
      *pLVar3 = aLStackY_181c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9];
      pLVar3[(uint)bVar4 * -2 + 1] =
           (aLStackY_181c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9)[(uint)bVar4 * -2 + 1];
      SetWindowPlacement(*(HWND *)(param_1 + 0x180),&local_30);
    }
  }
  else {
    SetWindowPos(*(HWND *)(param_1 + 0x180),(HWND)0x0,param_2,param_3,param_5,param_4,0x14);
  }
  FUN_00459804(param_1);
  FUN_004045b4(param_1);
  return;
}

