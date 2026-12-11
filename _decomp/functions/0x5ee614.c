// rea decompile_all
// name: FUN_005ee614
// address: 0x5ee614
// body: available
// range: 0x5ee614-0x5ee692 inclusive
// range: 0x5ee69a-0x5ee69e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ee63e (push 0x5ee693 followed by fs-segment stack chaining); handler 0x5ee693 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ee614(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_29c;
  undefined1 *puStack_298;
  undefined1 *puStack_294;
  undefined1 local_28c [184];
  undefined1 local_1d4 [8];
  undefined4 local_1cc;
  undefined4 local_164;
  undefined4 local_160;
  undefined1 auStack_15c [344];
  
  if (*(char *)(param_1 + 0x44) == '\0') {
    return;
  }
  puStack_294 = (undefined1 *)0x5ee633;
  FUN_005ee408(param_1,local_28c);
  puStack_298 = &LAB_005ee693;
  uStack_29c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_29c;
  local_1cc = 0;
  puStack_294 = auStack_15c + 0x158;
  FUN_005f10b0(local_1d4);
  *(undefined4 *)(param_1 + 0x30) = local_164;
  *(undefined4 *)(param_1 + 0x34) = local_160;
  iVar2 = FUN_005ef8b0(local_1d4);
  puVar1 = puStack_294;
  *(char *)(param_1 + 0x41) = '\x01' - (iVar2 == 0);
  *in_FS_OFFSET = uStack_29c;
  puStack_294 = (undefined1 *)0x5ee69a;
  puStack_298 = (undefined1 *)0x5ee692;
  FUN_005ee3e4(local_28c,uStack_29c,puVar1);
  return;
}

