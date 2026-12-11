// rea decompile_all
// name: FUN_0058920c
// address: 0x58920c
// body: available
// range: 0x58920c-0x589287 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x589231 (push 0x589288 followed by fs-segment stack chaining); handler 0x589288 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058920c(int param_1,char param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_8;
  
  local_8 = 0;
  if (param_2 != '\0') {
    puStack_28 = (undefined1 *)0x589220;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
  }
  puStack_2c = &LAB_00589288;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040437c(param_1,0);
  cVar2 = FUN_00404544(param_3,PTR_PTR_00588bb0);
  if (cVar2 == '\0') {
    FUN_004077e0(&PTR_DAT_00589074,&local_8);
    FUN_004124e0(PTR_DAT_0040ba38,1,local_8);
    FUN_00404c50();
  }
  puVar1 = puStack_28;
  *(undefined4 *)(param_1 + 4) = param_3;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0058928f;
  puStack_2c = (undefined1 *)0x589287;
  FUN_004052dc(&local_8,uStack_30,puVar1);
  return;
}

