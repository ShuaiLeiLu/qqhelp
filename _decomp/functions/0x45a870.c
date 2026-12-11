// rea decompile_all
// name: FUN_0045a870
// address: 0x45a870
// body: available
// range: 0x45a870-0x45a931 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045a870(int param_1,undefined4 param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  tagPOINT tStack_1c;
  LONG LStack_14;
  LONG LStack_10;
  
  cVar1 = FUN_00404544(param_1,PTR_PTR_0046fef8);
  if ((cVar1 != '\0') && (*(char *)(param_1 + 0x9b) != '\x01')) {
    FUN_0041259c(PTR_DAT_00426080,1,PTR_PTR_007871dc);
    FUN_00404c50();
  }
  FUN_0045b3bc(param_1);
  if ((DAT_0078aea8 == 0) || (DAT_0078aea8 == -1)) {
    DAT_0078aea8 = 0;
    if ((*(byte *)(param_1 + 0x54) & 1) != 0) {
      GetCursorPos(&tStack_1c);
      FUN_00459cf4(param_1,&tStack_1c,&LStack_14);
      tStack_1c.x = LStack_14;
      tStack_1c.y = LStack_10;
      uVar2 = FUN_00408bb0(&tStack_1c);
      FUN_0045b388(param_1,0x202,0,uVar2);
    }
    if (param_3 < 0) {
      param_3 = *(int *)(DAT_0078ae8c + 8);
    }
    if (DAT_0078aea8 != -1) {
      FUN_00458500(param_1,param_2,param_3);
    }
  }
  return;
}

