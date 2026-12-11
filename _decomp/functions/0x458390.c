// rea decompile_all
// name: FUN_00458390
// address: 0x458390
// body: available
// range: 0x458390-0x4584ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00458390(int *param_1,char param_2,undefined4 param_3)

{
  int *piVar1;
  char cVar2;
  HWND pHVar3;
  int iVar4;
  
  DAT_0078aeac = param_1;
  param_1[1] = 0;
  GetCursorPos((LPPOINT)&DAT_0078aeb8);
  piVar1 = DAT_0078aeac;
  DAT_0078aeac[3] = DAT_0078aeb8;
  piVar1[4] = DAT_0078aebc;
  DAT_0078aec0 = GetCursor();
  DAT_0078aeb4 = FUN_004575a8(DAT_0078aeac);
  DAT_0078aec4 = param_3;
  cVar2 = FUN_00404544(param_1,PTR_PTR_00454b0c);
  if (cVar2 == '\0') {
    if (param_2 == '\0') {
      DAT_0078aec8 = '\0';
    }
    else {
      DAT_0078aec8 = '\x01';
    }
  }
  else {
    iVar4 = param_1[0x11];
    if (param_1[0x13] - iVar4 < 1) {
      param_1[8] = 0;
      param_1[9] = 0;
    }
    else {
      *(double *)(param_1 + 8) =
           (double)(param_1[3] - iVar4) / (double)(param_1[0x13] - param_1[0x11]);
    }
    if (param_1[0x14] - param_1[0x12] < 1) {
      param_1[10] = 0;
      param_1[0xb] = 0;
    }
    else {
      *(double *)(param_1 + 10) =
           (double)(param_1[4] - param_1[0x12]) / (double)(param_1[0x14] - param_1[0x12]);
    }
    if (param_2 == '\0') {
      DAT_0078aec8 = '\0';
    }
    else {
      DAT_0078aec8 = '\x02';
      (**(code **)(*param_1 + 0x30))();
    }
  }
  DAT_0078aecc = (**(code **)(*DAT_0078aeac + 8))();
  if (DAT_0078aecc != 0) {
    iVar4 = DAT_0078aebc;
    pHVar3 = GetDesktopWindow();
    FUN_00462640(DAT_0078aecc,pHVar3,DAT_0078aeb8,iVar4);
  }
  DAT_0078aed4 = FUN_0040437c(PTR_PTR_004573a8,1);
  if (DAT_0078aec8 != '\0') {
    FUN_004580c0(&DAT_0078aeb8);
  }
  return;
}

