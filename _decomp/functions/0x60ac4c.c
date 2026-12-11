// rea decompile_all
// name: FUN_0060ac4c
// address: 0x60ac4c
// body: available
// range: 0x60ac4c-0x60ade4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0060ac4c(int param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 auStack_4c [64];
  
  uVar2 = FUN_006089bc(*(undefined4 *)(*(int *)(param_1 + 0xc) + 0x138),0);
  iVar3 = FUN_00404568(uVar2,PTR_PTR_00607c94);
  *(int *)(param_1 + 0x14) = iVar3;
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(iVar3 + 0x454);
  *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x458);
  FUN_0060c200(*(undefined4 *)(param_1 + 0xc),param_1 + 0x20,param_1 + 0x24);
  uVar2 = FUN_00402ee0(*(undefined4 *)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x3c) = uVar2;
  FUN_00408b1c(uVar2,*(undefined4 *)(param_1 + 0x20));
  uVar2 = FUN_00402ee0(*(undefined4 *)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x28) = uVar2;
  FUN_00408b1c(uVar2,*(undefined4 *)(param_1 + 0x20));
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 2) != 0) {
    uVar2 = FUN_00402ee0(*(undefined4 *)(param_1 + 0x20));
    *(undefined4 *)(param_1 + 0x2c) = uVar2;
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 4) != 0) {
    uVar2 = FUN_00402ee0(*(undefined4 *)(param_1 + 0x20));
    *(undefined4 *)(param_1 + 0x30) = uVar2;
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 8) != 0) {
    uVar2 = FUN_00402ee0(*(undefined4 *)(param_1 + 0x20));
    *(undefined4 *)(param_1 + 0x34) = uVar2;
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 0x10) != 0) {
    uVar2 = FUN_00402ee0(*(undefined4 *)(param_1 + 0x20));
    *(undefined4 *)(param_1 + 0x38) = uVar2;
  }
  FUN_006085c8(param_2,*(undefined1 *)(*(int *)(param_1 + 0xc) + 0x12d),
               *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x130),auStack_4c);
  cVar1 = *(char *)(*(int *)(param_1 + 0xc) + 0x134);
  if (cVar1 == '\0') {
    FUN_0060b110(param_1,param_2,auStack_4c);
  }
  else if (cVar1 == '\x01') {
    FUN_0060b69c(param_1,param_2,auStack_4c);
  }
  FUN_00608620(auStack_4c);
  FUN_00402f10(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x20));
  FUN_00402f10(*(undefined4 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x20));
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 2) != 0) {
    FUN_00402f10(*(undefined4 *)(param_1 + 0x2c),*(undefined4 *)(param_1 + 0x20));
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 4) != 0) {
    FUN_00402f10(*(undefined4 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 0x20));
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 8) != 0) {
    FUN_00402f10(*(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x20));
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 0x10) != 0) {
    FUN_00402f10(*(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x20));
  }
  return 1;
}

