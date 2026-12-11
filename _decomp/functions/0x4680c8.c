// rea decompile_all
// name: FUN_004680c8
// address: 0x4680c8
// body: available
// range: 0x4680c8-0x468184 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004680c8(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  HIMAGELIST p_Var3;
  int cx;
  int cy;
  
  if (param_2 == 0) {
    FUN_004675ec(param_1);
    return;
  }
  cVar1 = FUN_00404544(param_2,PTR_PTR_004670d8);
  if (cVar1 == '\0') {
    FUN_0042947c(param_1,param_2);
  }
  else {
    FUN_00467c50(param_1);
    *(undefined1 *)(param_1 + 0x41) = *(undefined1 *)(param_2 + 0x41);
    *(undefined1 *)(param_1 + 0x43) = *(undefined1 *)(param_2 + 0x43);
    FUN_004682b0(param_1,*(undefined1 *)(param_2 + 0x40));
    *(undefined1 *)(param_1 + 0x42) = *(undefined1 *)(param_2 + 0x42);
    uVar2 = FUN_00467588(param_2);
    FUN_0046748c(param_1,uVar2);
    cVar1 = FUN_004673b4(param_1);
    if (cVar1 == '\0') {
      FUN_004673bc(param_1);
    }
    else {
      cy = *(int *)(param_1 + 0x30);
      cx = *(int *)(param_1 + 0x34);
      p_Var3 = (HIMAGELIST)FUN_00467588(param_1);
      ImageList_SetIconSize(p_Var3,cx,cy);
    }
    p_Var3 = (HIMAGELIST)FUN_00467588(param_2);
    ImageList_GetBkColor(p_Var3);
    uVar2 = FUN_004671d0();
    FUN_00467c5c(param_1,uVar2);
    *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(param_2 + 0x48);
    FUN_004680a8(param_1,param_2);
  }
  return;
}

