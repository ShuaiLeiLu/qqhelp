// rea decompile_all
// name: FUN_0060efc0
// address: 0x60efc0
// body: available
// range: 0x60efc0-0x60f077 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60efe3 (push 0x60f078 followed by fs-segment stack chaining); handler 0x60f078 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060efc0(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  undefined4 local_10c;
  undefined1 local_105 [256];
  byte local_5;
  
  puStack_11c = local_105 + 0x101;
  local_10c = 0;
  puStack_120 = &LAB_0060f078;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  (**(code **)(*param_2 + 0x44))();
  iVar2 = (**(code **)(*param_1 + 0xc))(param_1,&local_5,1);
  puVar1 = puStack_11c;
  while ((iVar2 == 1 && (local_5 != 0))) {
    puStack_11c = puVar1;
    FUN_0060ee74(param_1,local_105,local_5);
    local_105[local_5] = 0;
    FUN_0040554c(&local_10c,local_105,0x100);
    (**(code **)(*param_2 + 0x38))(param_2,local_10c);
    iVar2 = (**(code **)(*param_1 + 0xc))(param_1,&local_5,1);
    puVar1 = puStack_11c;
  }
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_0060f07f;
  puStack_120 = (undefined1 *)0x60f077;
  FUN_004052dc(&local_10c,uStack_124,puVar1);
  return;
}

