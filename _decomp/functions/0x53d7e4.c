// rea decompile_all
// name: FUN_0053d7e4
// address: 0x53d7e4
// body: available
// range: 0x53d7e4-0x53d8ba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053d7e4(int param_1,int *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  if (param_3 == 0) {
    iVar2 = FUN_005323d4(*(undefined4 *)(param_4 + -4),param_1);
  }
  else {
    iVar2 = FUN_0053b8b0(*(undefined4 *)(param_4 + -4),param_3);
  }
  iVar1 = *(int *)(param_4 + -0xc);
  *(int *)(param_1 + 0x10) = iVar1;
  *(int *)(param_1 + 8) = iVar1 - iVar2;
  if (*(char *)(param_1 + 0x18) != '\0') {
    iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -4) + 0xc0));
    if (*(int *)(*(int *)(iVar2 + 0x7888) + 0x60) == 1) {
      *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_4 + -0x10);
      goto LAB_0053d86d;
    }
  }
  uVar3 = FUN_00532338(*(undefined4 *)(param_4 + -4));
  iVar2 = (int)uVar3 >> 1;
  if (iVar2 < 0) {
    iVar2 = iVar2 + (uint)((uVar3 & 1) != 0);
  }
  *(int *)(param_1 + 0xc) = *(int *)(*(int *)(param_4 + -4) + 0x228) - iVar2;
LAB_0053d86d:
  iVar2 = FUN_00532338(*(undefined4 *)(param_4 + -4));
  *(int *)(param_1 + 0x14) = iVar2 + *(int *)(param_1 + 0xc);
  iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -4) + 0xc0));
  *(uint *)(param_4 + -0xc) =
       *(int *)(param_1 + 8) -
       *(int *)(*(int *)(iVar2 + 0x7888) + 0x5c) * (uint)*(byte *)(*(int *)(param_4 + -4) + 0x249);
  *param_2 = *param_2 + 1;
  return;
}

