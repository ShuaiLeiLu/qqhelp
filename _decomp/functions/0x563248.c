// rea decompile_all
// name: FUN_00563248
// address: 0x563248
// body: available
// range: 0x563248-0x5632ef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x563262 (push 0x5632f0 followed by fs-segment stack chaining); handler 0x5632f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00563248(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *in_FS_OFFSET;
  undefined1 uVar1;
  undefined4 *puVar2;
  int iStack_24;
  undefined1 *puStack_20;
  int iStack_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_1c = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  uVar1 = 1;
  puStack_20 = &LAB_005632f0;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  puVar2 = &local_c;
  (**(code **)(**(int **)(param_4 + -0xc) + 0xc))
            (*(int **)(param_4 + -0xc),*(undefined4 *)(param_4 + -0x10),&local_10,puVar2,
             &DAT_00563308);
  FUN_0055a764(*(undefined4 *)(param_4 + -8),*(undefined4 *)(param_4 + -0xc),local_10);
  FUN_0040c810(local_c,&local_8);
  FUN_004056e8(local_8,&DAT_00563308);
  if ((!(bool)uVar1) && (FUN_004056e8(local_8,&DAT_00563314), !(bool)uVar1)) {
    FUN_004056e8(local_8,&DAT_00563320);
  }
  *in_FS_OFFSET = (int)puVar2;
  FUN_00405300(&local_10,3,param_2,&LAB_005632f7);
  return;
}

