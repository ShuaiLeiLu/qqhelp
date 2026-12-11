// rea decompile_all
// name: FUN_00427ac0
// address: 0x427ac0
// body: available
// range: 0x427ac0-0x427b42 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x427adc (push 0x427b43 followed by fs-segment stack chaining); handler 0x427b43 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00427ac0(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar2;
  undefined1 **ppuVar3;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  undefined4 local_110;
  undefined1 local_10c [256];
  undefined1 *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_114 = auStack_7 + 3;
  local_110 = 0;
  puStack_118 = &LAB_00427b43;
  puStack_11c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_11c;
  FUN_004042fc(*(undefined4 *)(in_stack_00000004 + -4),local_10c);
  local_c = local_10c;
  local_8 = 4;
  ppuVar3 = &local_c;
  uVar2 = 0;
  FUN_004077e0(PTR_PTR_00787590,&local_110);
  FUN_0041251c(PTR_DAT_00425cf8,1,local_110,uVar2,ppuVar3);
  FUN_00404c50();
  puVar1 = puStack_11c;
  *in_FS_OFFSET = uVar2;
  puStack_11c = &LAB_00427b4a;
  FUN_004052dc(&local_110,uVar2,puVar1);
  return;
}

