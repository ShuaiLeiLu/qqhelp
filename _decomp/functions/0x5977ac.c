// rea decompile_all
// name: FUN_005977ac
// address: 0x5977ac
// body: available
// range: 0x5977ac-0x597839 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5977c7 (push 0x59783a followed by fs-segment stack chaining); handler 0x59783a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005977ac(int param_1)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_0059783a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_c = 0;
  local_8 = 0;
  iVar3 = FUN_0040559c(param_1);
  if (0 < iVar3) {
    iVar6 = 1;
    do {
      FUN_004054c4(&local_10,*(undefined1 *)(param_1 + -1 + iVar6));
      uVar4 = FUN_005995a4(local_10,0);
      uVar1 = local_c >> 0x1d;
      uVar5 = local_c * 8;
      local_c = uVar5 + uVar4;
      local_8 = (local_8 << 3 | uVar1) + ((int)uVar4 >> 0x1f) + (uint)CARRY4(uVar5,uVar4);
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar2 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00597841;
  puStack_24 = (undefined1 *)0x597839;
  FUN_004052dc(&local_10,uStack_28,puVar2);
  return;
}

