// rea decompile_all
// name: FUN_004a62a8
// address: 0x4a62a8
// body: available
// range: 0x4a62a8-0x4a6389 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a62d0 (push 0x4a638a followed by fs-segment stack chaining); handler 0x4a638a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a62a8(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_14 = 0;
  local_10 = 0;
  puStack_20 = (undefined1 *)0x4a62c5;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_24 = &LAB_004a638a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_2);
  while( true ) {
    uVar2 = FUN_0040559c(local_8);
    uVar2 = uVar2 & 0x80000007;
    if ((int)uVar2 < 0) {
      uVar2 = (uVar2 - 1 | 0xfffffff8) + 1;
    }
    if (uVar2 == 0) break;
    FUN_004055e8(&local_8,&DAT_004a63a0,local_8);
  }
  iVar3 = FUN_0040559c(local_8);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 7;
  }
  iVar3 = iVar3 >> 3;
  if (0 < iVar3) {
    do {
      FUN_004057fc(local_8,1,8,&local_10);
      FUN_004a5d2c(&local_9,local_10);
      FUN_004054c4(&local_14,local_9);
      FUN_004055a4(param_2,local_14);
      FUN_0040583c(&local_8,1,8);
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004a6391;
  puStack_24 = (undefined1 *)0x4a6381;
  FUN_00405300(&local_14,2,puVar1);
  puStack_24 = (undefined1 *)0x4a6389;
  FUN_004052dc(&local_8);
  return;
}

