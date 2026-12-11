// rea decompile_all
// name: FUN_00436274
// address: 0x436274
// body: available
// range: 0x436274-0x4362f9 inclusive
// range: 0x436301-0x43630a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43629e (push 0x4362fa followed by fs-segment stack chaining); handler 0x4362fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00436274(int param_1)

{
  undefined1 *puVar1;
  HPEN pHVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  LOGPEN local_18;
  undefined4 local_8;
  
  local_8 = *(int *)(param_1 + 0x10);
  if (*(int *)(local_8 + 8) != 0) {
    return *(undefined4 *)(local_8 + 8);
  }
  puStack_1c = (undefined1 *)0x436293;
  FUN_00435094(DAT_0078ac98);
  puStack_20 = &LAB_004362fa;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(local_8 + 8) == 0) {
    local_18.lopnStyle = (UINT)*(ushort *)(&DAT_00776888 + (uint)*(byte *)(local_8 + 0x1c) * 2);
    local_18.lopnWidth.x = *(LONG *)(local_8 + 0x18);
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_18.lopnColor = FUN_004358a0(*(undefined4 *)(local_8 + 0x14));
    pHVar2 = CreatePenIndirect(&local_18);
    *(HPEN *)(local_8 + 8) = pHVar2;
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x436301;
  puStack_20 = (undefined1 *)0x4362f9;
  uVar3 = FUN_004350a0(DAT_0078ac98,uStack_24,puVar1);
  return uVar3;
}

