// rea decompile_all
// name: FUN_0041c8fc
// address: 0x41c8fc
// body: available
// range: 0x41c8fc-0x41c921 inclusive
// range: 0x41c952-0x41c9c0 inclusive
// range: 0x41c9dc-0x41c9e3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41c9a1 (push 0x41c9c1 followed by fs-segment stack chaining); handler 0x41c9c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041c8fc(undefined2 *param_1)

{
  uint uVar1;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  switch(*param_1) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    if ((char)PTR_LAB_00776108 != '\0') {
      puStack_18 = (undefined1 *)0x41c96f;
      FUN_0041abfc(1,0x13);
    }
    uVar1 = 0;
    break;
  default:
    puStack_1c = &LAB_0041c9c1;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    uVar1 = FUN_0041cc48(param_1);
    if (extraout_EDX != 0) {
      uVar1 = thunk_FUN_004030dc();
    }
    *in_FS_OFFSET = uStack_20;
    break;
  case 0xb:
    uVar1 = (uint)(short)param_1[4];
    break;
  case 0x11:
    uVar1 = (uint)*(byte *)(param_1 + 4);
    break;
  case 0x12:
    uVar1 = (uint)(ushort)param_1[4];
    break;
  case 0x13:
    uVar1 = *(uint *)(param_1 + 4);
  }
  return uVar1;
}

