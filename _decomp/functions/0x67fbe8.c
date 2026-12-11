// rea decompile_all
// name: FUN_0067fbe8
// address: 0x67fbe8
// body: available
// range: 0x67fbe8-0x67fd70 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067fbe8(int param_1,int param_2,int param_3,undefined4 param_4,byte param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = FUN_00408b74(0xff,0xff,0xff);
  iVar1 = *(int *)(*(int *)(*(int *)(param_2 + 0x210) + 0xc) + 0x18);
  if (-1 < iVar1 && iVar1 == iVar2) {
    FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0xc),*(undefined4 *)(param_1 + 0xa60));
  }
  iVar1 = *(int *)(*(int *)(param_3 + 0xc) + 0x18);
  if (iVar1 < 9) {
    if (iVar1 == 8) {
      uVar3 = FUN_00408b74(0xde,0xa6,0xff);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
    }
    else if (iVar1 == 1) {
      uVar3 = FUN_00408b74(0xff,0xc3,0xc3);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
    }
    else if (iVar1 == 2) {
      uVar3 = FUN_00408b74(0xc3,0xc3,0xc3);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
    }
    else if (iVar1 == 4) {
      uVar3 = FUN_00408b74(0xf4,0xf4,0x7b);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
    }
  }
  else if (iVar1 == 0x10) {
    uVar3 = FUN_00408b74(0x72,0xdb,0xfe);
    FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
  }
  else if (iVar1 == 0x20) {
    uVar3 = *(undefined4 *)(*(int *)(*(int *)(param_2 + 0x210) + 0xc) + 0x18);
    *(undefined4 *)(param_1 + 0xa60) = uVar3;
    uVar3 = FUN_00408b74(CONCAT31((int3)((uint)uVar3 >> 8),0x69),0x69,0x69);
    FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
    uVar3 = FUN_00408b74(0xff,0xff,0xff);
    FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0xc),uVar3);
    if (((param_5 & 0x40) != 0) || ((param_5 & 1) != 0)) {
      FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0xc),0);
    }
  }
  return;
}

