// rea decompile_all
// name: FUN_0047321c
// address: 0x47321c
// body: available
// range: 0x47321c-0x4732e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47324d (push 0x4732e6 followed by fs-segment stack chaining); handler 0x4732e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047321c(void)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined1 extraout_DL;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x473227;
  local_8 = (int *)FUN_0040478c();
  local_9 = extraout_DL;
  if ((*(byte *)(local_8 + 7) & 8) == 0) {
    puStack_10 = (undefined1 *)0x473242;
    (**(code **)(**(int **)PTR_DAT_007876cc + 0x14))();
  }
  puStack_14 = &LAB_004732e6;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if ((char)local_8[0x8d] != '\0') {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_8 + 0xd8))();
  }
  FUN_00475b58(local_8,0);
  cVar3 = FUN_00460e20(local_8);
  if (cVar3 != '\0') {
    (**(code **)(*local_8 + 0xac))();
  }
  FUN_004783bc(DAT_0078af30,local_8);
  FUN_004043ac(local_8[0x8e]);
  FUN_004043ac(local_8[0x90]);
  FUN_00414340(local_8 + 0xbc);
  FUN_004726bc(local_8,CONCAT31((int3)((uint)extraout_EDX >> 8),local_9) & 0xfffffffc);
  puVar2 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_004732ed;
  iVar1 = **(int **)PTR_DAT_007876cc;
  puStack_14 = (undefined1 *)0x4732e5;
  (**(code **)(iVar1 + 0x18))(*(int **)PTR_DAT_007876cc,iVar1,puVar2);
  return;
}

