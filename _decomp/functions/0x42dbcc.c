// rea decompile_all
// name: FUN_0042dbcc
// address: 0x42dbcc
// body: available
// range: 0x42dbcc-0x42dc8d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42dc28 (push 0x42dc8e followed by fs-segment stack chaining); handler 0x42dc8e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042dbcc(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  while( true ) {
    puStack_20 = (undefined1 *)0x42dbee;
    cVar3 = FUN_0042d008(param_1);
    if (cVar3 != '\0') break;
    puStack_20 = (undefined1 *)0x42dbe6;
    FUN_0042e0d4(param_1,param_2);
  }
  puStack_20 = (undefined1 *)0x42dbfa;
  FUN_0042df70(param_1);
  uVar1 = *(undefined4 *)(param_1 + 0x2c);
  uVar2 = *(undefined4 *)(param_1 + 0x28);
  puStack_20 = (undefined1 *)0x42dc17;
  uVar4 = FUN_004045b4(param_2);
  *(undefined4 *)(param_1 + 0x2c) = uVar4;
  puStack_24 = &LAB_0042dc8e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = FUN_004045b4(param_2);
  *(int *)(param_1 + 0x28) = iVar5;
  if (iVar5 == 0) {
    *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x18);
  }
  while( true ) {
    cVar3 = FUN_0042d008(param_1);
    if (cVar3 != '\0') break;
    FUN_0042d920(param_1,0);
  }
  FUN_0042df70(param_1);
  *in_FS_OFFSET = uStack_28;
  *(undefined4 *)(param_1 + 0x2c) = uVar1;
  *(undefined4 *)(param_1 + 0x28) = uVar2;
  return;
}

