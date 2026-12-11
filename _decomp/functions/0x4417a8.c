// rea decompile_all
// name: FUN_004417a8
// address: 0x4417a8
// body: available
// range: 0x4417a8-0x44195e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4417c0 (push 0x44195f followed by fs-segment stack chaining); handler 0x44195f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004417a8(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)0x4417b5;
  FUN_00441760(DAT_0078ae04);
  puStack_c = &LAB_0044195f;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  if (0 < DAT_0078ae00) {
    DAT_0078ae00 = DAT_0078ae00 + -1;
  }
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  if ((DAT_0078adfc != (HMODULE)0x0) &&
     (uStack_8 = (undefined1 *)((int)register0x00000010 + -4), DAT_0078ae00 == 0)) {
    uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
    FreeLibrary(DAT_0078adfc);
    DAT_0078adfc = (HMODULE)0x0;
    DAT_0078ad3c = 0;
    DAT_0078ad40 = 0;
    DAT_0078ad44 = 0;
    DAT_0078ad48 = 0;
    DAT_0078ad4c = 0;
    _DAT_0078ad50 = 0;
    _DAT_0078ad54 = 0;
    _DAT_0078ad58 = 0;
    _DAT_0078ad5c = 0;
    _DAT_0078ad60 = 0;
    _DAT_0078ad64 = 0;
    DAT_0078ad68 = 0;
    DAT_0078ad6c = 0;
    _DAT_0078ad70 = 0;
    DAT_0078ad74 = 0;
    _DAT_0078ad78 = 0;
    _DAT_0078ad7c = 0;
    _DAT_0078ad80 = 0;
    _DAT_0078ad84 = 0;
    _DAT_0078ad88 = 0;
    _DAT_0078ad8c = 0;
    _DAT_0078ad90 = 0;
    _DAT_0078ad94 = 0;
    _DAT_0078ad98 = 0;
    _DAT_0078ad9c = 0;
    _DAT_0078ada0 = 0;
    _DAT_0078ada4 = 0;
    DAT_0078ada8 = 0;
    _DAT_0078adac = 0;
    _DAT_0078adb0 = 0;
    _DAT_0078adb4 = 0;
    _DAT_0078adb8 = 0;
    _DAT_0078adbc = 0;
    _DAT_0078adc0 = 0;
    _DAT_0078adc4 = 0;
    _DAT_0078adc8 = 0;
    DAT_0078adcc = 0;
    DAT_0078add0 = 0;
    _DAT_0078add4 = 0;
    _DAT_0078add8 = 0;
    _DAT_0078addc = 0;
    _DAT_0078ade0 = 0;
    _DAT_0078ade4 = 0;
    _DAT_0078ade8 = 0;
    _DAT_0078adec = 0;
    DAT_0078adf0 = 0;
    _DAT_0078adf4 = 0;
  }
  puVar1 = uStack_8;
  *in_FS_OFFSET = uStack_10;
  uStack_8 = &LAB_00441966;
  puStack_c = (undefined1 *)0x44195e;
  FUN_00441768(DAT_0078ae04,uStack_10,puVar1);
  return;
}

