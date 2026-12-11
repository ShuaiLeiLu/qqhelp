// rea decompile_all
// name: FUN_00439b7c
// address: 0x439b7c
// body: available
// range: 0x439b7c-0x439c3b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x439bc6 (push 0x439c3c followed by fs-segment stack chaining); handler 0x439c3c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439b7c(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined1 *puVar2;
  HENHMETAFILE pHVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 local_6c [24];
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  UINT local_3c;
  undefined4 local_8;
  
  puStack_7c = (undefined1 *)0x439b90;
  FUN_00439ae8(param_1);
  puStack_7c = (undefined1 *)0x439b9f;
  FUN_0042bcf4(param_2,local_6c,100);
  if (local_44 != 0x464d4520) {
    puStack_7c = (undefined1 *)0x439bad;
    FUN_004371c0();
  }
  puStack_7c = (undefined1 *)0x439bb5;
  local_8 = (BYTE *)FUN_00402ee0(local_3c);
  iVar1 = *(int *)(param_1 + 0x28);
  puStack_80 = &LAB_00439c3c;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_7c = local_6c + 0x68;
  FUN_00403188(local_6c,local_8,100);
  FUN_0042bcf4(param_2,local_8 + 100,local_3c - 100);
  pHVar3 = SetEnhMetaFileBits(local_3c,local_8);
  *(HENHMETAFILE *)(iVar1 + 8) = pHVar3;
  if (pHVar3 == (HENHMETAFILE)0x0) {
    FUN_004371c0();
  }
  puVar2 = puStack_7c;
  *(undefined2 *)(iVar1 + 0x18) = 0;
  *(int *)(iVar1 + 0xc) = local_4c - local_54;
  *(int *)(iVar1 + 0x10) = local_48 - local_50;
  *(undefined1 *)(param_1 + 0x2c) = 1;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_00439c43;
  puStack_80 = (undefined1 *)0x439c3b;
  FUN_00402f10(local_8,local_3c,puVar2);
  return;
}

