// rea decompile_all
// name: FUN_00451174
// address: 0x451174
// body: available
// range: 0x451174-0x451224 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4511de (push 0x451225 followed by fs-segment stack chaining); handler 0x451225 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00451174(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 local_1c [19];
  undefined1 local_9;
  undefined4 local_8;
  
  local_8 = param_1;
  if ((*(byte *)(param_1 + 0x1c) & 0x10) != 0) {
    iVar1 = *(int *)(param_1 + 0x160);
    puStack_24 = (undefined1 *)0x45119a;
    FUN_00436328(*(undefined4 *)(iVar1 + 0x10),1);
    puStack_24 = (undefined1 *)0x4511a4;
    FUN_00436648(*(undefined4 *)(iVar1 + 0x14),1);
    puStack_24 = *(undefined1 **)(local_8 + 0x48);
    puStack_28 = *(undefined1 **)(local_8 + 0x4c);
    uStack_2c = 0x4511bd;
    FUN_00436a80(iVar1,0,0);
  }
  local_9 = *(undefined1 *)(local_8 + 0x17c);
  *(undefined1 *)(local_8 + 0x17c) = 1;
  puStack_28 = &LAB_00451225;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uVar2 = *(undefined4 *)(local_8 + 0x160);
  puStack_24 = local_1c + 0x18;
  FUN_00451048(local_8,local_1c);
  FUN_00436b34(uVar2,local_1c,*(undefined4 *)(*(int *)(local_8 + 0x168) + 0xc));
  *in_FS_OFFSET = uStack_2c;
  *(undefined1 *)(local_8 + 0x17c) = local_9;
  return;
}

