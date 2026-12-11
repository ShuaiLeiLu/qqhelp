// rea decompile_all
// name: FUN_0047a444
// address: 0x47a444
// body: available
// range: 0x47a444-0x47a4c5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47a45a (push 0x47a4c6 followed by fs-segment stack chaining); handler 0x47a4c6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047a444(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  LPCSTR lpString;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_0047a4c6;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar2 = *(char *)(param_1 + 0xa4) == '\0';
  if ((bool)uVar2) {
    FUN_00405330(param_1 + 0x8c,param_2);
  }
  else {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0047a3f8(param_1,&local_8);
    FUN_004056e8(local_8,param_2);
    if ((!(bool)uVar2) || (*(int *)(param_1 + 0x8c) != 0)) {
      lpString = (LPCSTR)FUN_0040579c(param_2);
      SetWindowTextA(*(HWND *)(param_1 + 0x30),lpString);
      FUN_004052dc(param_1 + 0x8c);
    }
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0047a4cd;
  puStack_18 = (undefined1 *)0x47a4c5;
  FUN_004052dc(&local_8,uStack_1c,puVar1);
  return;
}

