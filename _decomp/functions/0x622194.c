// rea decompile_all
// name: FUN_00622194
// address: 0x622194
// body: available
// range: 0x622194-0x622228 inclusive
// range: 0x622240-0x622255 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6221b0 (push 0x622256 followed by fs-segment stack chaining); handler 0x622256 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6221e3 (push 0x622229 followed by fs-segment stack chaining); handler 0x622229 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00622194(int param_1)

{
  HGLOBAL pvVar1;
  LPSTREAM *ppstm;
  undefined4 *in_FS_OFFSET;
  int *piVar2;
  undefined4 uStack_30;
  undefined1 *puVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puVar3 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_00622256;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_1;
  FUN_0062250c(param_1);
  uStack_30 = 0x6221c4;
  pvVar1 = GlobalAlloc(2,0);
  *(HGLOBAL *)(local_8 + 0x214) = pvVar1;
  if (pvVar1 == (HGLOBAL)0x0) {
    FUN_004124d4();
  }
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  ppstm = (LPSTREAM *)FUN_00407300(&local_c);
  CreateStreamOnHGlobal(*(HGLOBAL *)(local_8 + 0x214),0,ppstm);
  FUN_004b3354();
  piVar2 = *(int **)(local_8 + 0x21c);
  (**(code **)(*piVar2 + 0x18))();
  FUN_004b3354();
  *in_FS_OFFSET = piVar2;
  *in_FS_OFFSET = uStack_30;
  FUN_00407300(&local_c,uStack_30,puVar3);
  return;
}

