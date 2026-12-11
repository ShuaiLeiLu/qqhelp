// rea decompile_all
// name: FUN_0060f398
// address: 0x60f398
// body: available
// range: 0x60f398-0x60f449 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60f3b3 (push 0x60f44a followed by fs-segment stack chaining); handler 0x60f44a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060f398(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_0060f44a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  FUN_0060f6d8(param_1);
  if (*(int *)(param_1 + 0x10) == 0) {
    FUN_004077e0(&PTR_DAT_0060ebb0,&local_c);
    FUN_0060edc0(local_c);
  }
  iVar2 = *(int *)(param_1 + 0xc);
  if ((param_2 < 0) || (*(int *)(param_1 + 0x20) <= param_2)) {
    FUN_004077e0(PTR_PTR_0078731c,&local_10);
    FUN_004124e0(PTR_DAT_00433f30,1,local_10);
    FUN_00404c50();
  }
  GdiFlush();
  if (0 < *(int *)(iVar2 + 8)) {
    param_2 = (*(int *)(iVar2 + 8) - param_2) + -1;
  }
  iVar2 = FUN_0060ee18(*(undefined4 *)(iVar2 + 4),*(undefined2 *)(iVar2 + 0xe),0x20);
  puVar1 = puStack_20;
  local_8 = iVar2 * param_2 + *(int *)(param_1 + 0x10);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0060f451;
  puStack_24 = (undefined1 *)0x60f449;
  FUN_00405300(&local_10,2,puVar1);
  return;
}

