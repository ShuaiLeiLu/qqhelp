// rea decompile_all
// name: FUN_006f9a58
// address: 0x6f9a58
// body: available
// range: 0x6f9a58-0x6f9abf inclusive
// range: 0x6f9aca-0x6f9b45 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f9a77 (push 0x6f9ac0 followed by fs-segment stack chaining); handler 0x6f9ac0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f9a58(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  char extraout_DL;
  undefined4 extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x6f9a66;
  iVar2 = FUN_0040478c();
  puStack_20 = &LAB_006f9ac0;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_00406858(*(undefined4 *)(iVar2 + 0x134));
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      if (*(int *)(*(int *)(iVar2 + 0x134) + iVar4 * 4) != 0) {
        FUN_00414340(*(int *)(iVar2 + 0x134) + iVar4 * 4);
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x6f9add;
  FUN_00406b60(iVar2 + 0x134,PTR_DAT_006eb8e8,puVar1);
  puStack_1c = (undefined1 *)0x6f9aeb;
  FUN_004043ac(*(undefined4 *)(iVar2 + 0x628));
  puStack_1c = (undefined1 *)0x6f9af9;
  FUN_004043ac(*(undefined4 *)(iVar2 + 0x66c));
  puStack_1c = (undefined1 *)0x6f9b07;
  FUN_004043ac(*(undefined4 *)(iVar2 + 0x148));
  puStack_1c = (undefined1 *)0x6f9b15;
  FUN_004043ac(*(undefined4 *)(iVar2 + 0x14c));
  puStack_1c = (undefined1 *)0x6f9b23;
  FUN_004043ac(*(undefined4 *)(iVar2 + 0x150));
  puStack_1c = (undefined1 *)0x6f9b31;
  FUN_0040439c(iVar2,CONCAT31((int3)((uint)extraout_EDX >> 8),extraout_DL) & 0xfffffffc);
  if ('\0' < extraout_DL) {
    puStack_1c = (undefined1 *)0x6f9b3f;
    FUN_00404774(iVar2);
  }
  return;
}

