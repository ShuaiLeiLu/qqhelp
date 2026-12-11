// rea decompile_all
// name: FUN_004d7758
// address: 0x4d7758
// body: available
// range: 0x4d7758-0x4d781d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d7758(int *param_1,HWND param_2)

{
  int iVar1;
  char cVar2;
  LONG LVar3;
  int iVar4;
  
  *(undefined1 *)(param_1 + 0x17) = 0;
  param_1[0x15] = (int)param_2;
  SetPropA(param_2,s_ACSBSC_004d7820,param_1);
  iVar4 = param_1[0x1b];
  iVar1 = *(int *)(iVar4 + 0x44);
  if ((iVar1 == 0) &&
     (cVar2 = FUN_00404544(*(undefined4 *)(iVar4 + 0x48),PTR_PTR_0052e690), cVar2 == '\0')) {
    LVar3 = GetWindowLongA((HWND)param_1[0x15],-4);
    param_1[0x14] = LVar3;
    iVar4 = FUN_00433370();
    param_1[0x1c] = iVar4;
    SetWindowLongA((HWND)param_1[0x15],-4,param_1[0x1c]);
    return;
  }
  iVar4 = *(int *)(iVar4 + 0x48);
  cVar2 = FUN_00404544(iVar4,PTR_PTR_0052e690);
  if (cVar2 == '\0') {
    param_1[0x12] = *(int *)(iVar1 + 0x38);
    param_1[0x13] = *(int *)(iVar1 + 0x3c);
    iVar4 = *(int *)(param_1[0x1b] + 0x44);
    *(int **)(iVar4 + 0x3c) = param_1;
    *(undefined4 *)(iVar4 + 0x38) = *(undefined4 *)(*param_1 + 0x18);
  }
  else {
    iVar4 = *(int *)(iVar4 + 0x264);
    param_1[0x12] = *(int *)(iVar4 + 0x38);
    param_1[0x13] = *(int *)(iVar4 + 0x3c);
    iVar4 = *(int *)(*(int *)(param_1[0x1b] + 0x48) + 0x264);
    *(int **)(iVar4 + 0x3c) = param_1;
    *(undefined4 *)(iVar4 + 0x38) = *(undefined4 *)(*param_1 + 0x18);
  }
  return;
}

