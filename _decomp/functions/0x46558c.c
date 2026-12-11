// rea decompile_all
// name: FUN_0046558c
// address: 0x46558c
// body: available
// range: 0x46558c-0x4656f1 inclusive
// range: 0x4656f9-0x4656fc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4655b8 (push 0x4656f2 followed by fs-segment stack chaining); handler 0x4656f2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0046558c(void)

{
  UINT uMode;
  HMODULE hModule;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  
  if (PTR_DAT_00787768[0xc] == '\0') {
    return;
  }
  uMode = SetErrorMode(0x8000);
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (DAT_0078aee0 == (FARPROC)0x0) {
    hModule = GetModuleHandleA(s_USER32_00465700);
    DAT_0078aee0 = GetProcAddress(hModule,s_WINNLSEnableIME_00465708);
  }
  if (DAT_00776e6c == (HMODULE)0x0) {
    DAT_00776e6c = LoadLibraryA(s_imm32_dll_00465718);
    if (DAT_00776e6c != (HMODULE)0x0) {
      DAT_0078aee4 = GetProcAddress(DAT_00776e6c,s_ImmGetContext_00465724);
      DAT_0078aee8 = GetProcAddress(DAT_00776e6c,s_ImmReleaseContext_00465734);
      DAT_0078aeec = GetProcAddress(DAT_00776e6c,s_ImmGetConversionStatus_00465748);
      DAT_0078aef0 = GetProcAddress(DAT_00776e6c,s_ImmSetConversionStatus_00465760);
      DAT_0078aef4 = GetProcAddress(DAT_00776e6c,s_ImmSetOpenStatus_00465778);
      _DAT_0078aef8 = GetProcAddress(DAT_00776e6c,s_ImmSetCompositionWindow_0046578c);
      _DAT_0078aefc = GetProcAddress(DAT_00776e6c,s_ImmSetCompositionFontA_004657a4);
      _DAT_0078af00 = GetProcAddress(DAT_00776e6c,s_ImmGetCompositionStringA_004657bc);
      DAT_0078af04 = GetProcAddress(DAT_00776e6c,s_ImmIsIME_004657d8);
      _DAT_0078af08 = GetProcAddress(DAT_00776e6c,s_ImmNotifyIME_004657e4);
    }
  }
  *in_FS_OFFSET = uStack_18;
  uStack_18 = 0x4656f1;
  SetErrorMode(uMode);
  return;
}

