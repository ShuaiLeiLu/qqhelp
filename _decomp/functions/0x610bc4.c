// rea decompile_all
// name: FUN_00610bc4
// address: 0x610bc4
// body: available
// range: 0x610bc4-0x610e47 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00610bc4(int param_1,char param_2)

{
  undefined4 uVar1;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar2 = extraout_DL;
  }
  FUN_0061002c(param_1,0);
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x14) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x18) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x1c) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x20) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x24) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x28) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x2c) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x30) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x34) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x38) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x3c) = uVar1;
  uVar1 = FUN_00402ee0((*(int *)(param_1 + 0x10) + 6) * 4);
  *(undefined4 *)(param_1 + 0x40) = uVar1;
  FUN_00403aac(*(undefined4 *)(param_1 + 0x14),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x18),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x1c),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x20),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x24),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x28),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x2c),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x30),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x34),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x38),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x3c),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  FUN_00403aac(*(undefined4 *)(param_1 + 0x40),(*(int *)(param_1 + 0x10) + 6) * 4,0);
  *(int *)(param_1 + 0x74) = *(int *)(param_1 + 4) * 2;
  *(int *)(param_1 + 0x78) = *(int *)(param_1 + 4) * 3;
  *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x14) + 0xc;
  *(int *)(param_1 + 0x48) = *(int *)(param_1 + 0x18) + 0xc;
  *(int *)(param_1 + 0x4c) = *(int *)(param_1 + 0x1c) + 0xc;
  *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x20) + 0xc;
  *(int *)(param_1 + 0x54) = *(int *)(param_1 + 0x24) + 0xc;
  *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x28) + 0xc;
  *(int *)(param_1 + 0x5c) = *(int *)(param_1 + 0x2c) + 0xc;
  *(int *)(param_1 + 0x60) = *(int *)(param_1 + 0x30) + 0xc;
  *(int *)(param_1 + 100) = *(int *)(param_1 + 0x34) + 0xc;
  *(int *)(param_1 + 0x68) = *(int *)(param_1 + 0x38) + 0xc;
  *(int *)(param_1 + 0x6c) = *(int *)(param_1 + 0x3c) + 0xc;
  *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x40) + 0xc;
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_1c;
  }
  return param_1;
}

