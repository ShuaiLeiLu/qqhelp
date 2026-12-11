// rea decompile_all
// name: FUN_0055d358
// address: 0x55d358
// body: available
// range: 0x55d358-0x55d42a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55d36f (push 0x55d42b followed by fs-segment stack chaining); handler 0x55d42b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055d358(int param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_1c = &LAB_0055d42b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(param_1 + 0xd0) == 0xa400) {
    DAT_0077afb0 = 1;
    FUN_00568d7c(param_1);
    DAT_0078cd4c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    FUN_0040554c(&local_8,param_1 + 0x355,0x7531);
    (**(code **)(*DAT_0078cd4c + 0x2c))(DAT_0078cd4c,local_8);
    FUN_0040554c(&local_c,param_1 + 0x154,0x201);
    FUN_005600cc(param_1,local_c);
    FUN_0040554c(&local_10,param_1 + 0xd4,0x80);
    FUN_00560150(param_1,local_10);
    FUN_00568d84(param_1,1,0);
    FUN_00414340(&DAT_0078cd4c);
    puVar1 = puStack_18;
  }
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0055d432;
  puStack_1c = (undefined1 *)0x55d42a;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

