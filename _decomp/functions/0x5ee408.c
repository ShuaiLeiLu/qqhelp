// rea decompile_all
// name: FUN_005ee408
// address: 0x5ee408
// body: available
// range: 0x5ee408-0x5ee5f6 inclusive
// range: 0x5ee60e-0x5ee613 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ee462 (push 0x5ee5f7 followed by fs-segment stack chaining); handler 0x5ee5f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ee408(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  byte bVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  bVar4 = 0;
  puStack_18 = (undefined1 *)0x5ee423;
  FUN_00403aac(param_2,0x288,0);
  ppuVar2 = &PTR_FUN_00782998;
  puVar3 = param_2;
  for (iVar1 = 0x21; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *ppuVar2;
    ppuVar2 = ppuVar2 + (uint)bVar4 * -2 + 1;
    puVar3 = puVar3 + (uint)bVar4 * -2 + 1;
  }
  param_2[0x2e] = param_2;
  puStack_18 = (undefined1 *)0x5ee457;
  FUN_005ef49c(param_2 + 0x2e,0x3e,0x1d0);
  puStack_1c = &LAB_005ee5f7;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  param_2[0x21] = &LAB_005ee2f0;
  param_2[0x26] = param_1;
  param_2[0x30] = param_2 + 0x21;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042bae8(*(undefined4 *)(*(int *)(param_1 + 0x28) + 8));
  FUN_005f0c08(param_2 + 0x2e,*(undefined4 *)(*(int *)(param_1 + 0x28) + 8));
  FUN_005ef764(param_2 + 0x2e,0xffffffff);
  param_2[0x3a] = 1;
  param_2[0x3b] = 1 << (*(byte *)(param_1 + 0x43) & 0x1f);
  param_2[0x42] = -(uint)(*(char *)(param_1 + 0x3c) != '\0');
  if (*(char *)(param_1 + 0x3d) != '\0') {
    param_2[0x39] = 1;
  }
  if ((*(char *)(param_1 + 0x3e) == '\x01') || (param_2[0x39] == 1)) {
    param_2[0x43] = 0xffffffff;
    param_2[0x46] = 0xec;
  }
  if (*(char *)(param_1 + 0x42) == '\x01') {
    param_2[0x40] = 1;
    param_2[0x45] = 0;
    param_2[0x44] = 1;
  }
  param_2[0x2b] = param_2[0x40];
  *(char *)(param_2 + 0x2c) = '\x01' - (param_2[0x45] == 0);
  param_2[0x2d] = param_2[0x44];
  if (*(char *)(param_1 + 0x40) != '\0') {
    iVar1 = FUN_005ef8b0(param_2 + 0x2e);
    if (iVar1 != 0) {
      param_2[0x49] = param_2[0x45];
      param_2[0x40] = 1;
      param_2[0x45] = 0;
      param_2[0x44] = 1;
      param_2[0x3e] = 0xffffffff;
    }
  }
  *in_FS_OFFSET = uStack_20;
  return;
}

