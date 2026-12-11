// rea decompile_all
// name: FUN_004d20dc
// address: 0x4d20dc
// body: available
// range: 0x4d20dc-0x4d21ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d20dc(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  if (*(char *)(*(int *)(param_4 + -8) + 0x228) != '\0') {
    *param_1 = 5;
    uVar3 = *(int *)(*(int *)(param_4 + -4) + 0x4c) -
            *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x30);
    iVar1 = (int)uVar3 >> 1;
    if (iVar1 < 0) {
      iVar1 = iVar1 + (uint)((uVar3 & 1) != 0);
    }
    param_1[1] = iVar1;
    param_1[2] = *param_1 + *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x34);
    param_1[3] = param_1[1] + *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x30);
    return;
  }
  iVar1 = FUN_004d20c0();
  uVar3 = *(int *)(*(int *)(param_4 + -4) + 0x48) -
          *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x34);
  iVar4 = (int)uVar3 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
  }
  *param_1 = (iVar4 + 1) - iVar1;
  uVar2 = FUN_0043b8dc(*(undefined4 *)(param_4 + 8));
  iVar1 = FUN_00436d28(uVar2,&DAT_004d21f8);
  uVar3 = (*(int *)(*(int *)(param_4 + -4) + 0x4c) -
          *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x30)) -
          (iVar1 + 3) * (uint)*(byte *)(*(int *)(param_4 + -8) + 0x227);
  iVar1 = (int)uVar3 >> 1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + (uint)((uVar3 & 1) != 0);
  }
  param_1[1] = iVar1;
  param_1[2] = *param_1 + *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x34);
  param_1[3] = param_1[1] + *(int *)(*(int *)(*(int *)(param_4 + -8) + 0x230) + 0x30);
  return;
}

