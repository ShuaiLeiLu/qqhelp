// rea decompile_all
// name: FUN_0053b784
// address: 0x53b784
// body: available
// range: 0x53b784-0x53b8af inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0053b784(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0),param_2,param_3,param_3);
  iVar2 = *(int *)(iVar2 + 0x7888);
  iVar6 = *(int *)(iVar2 + 100);
  if (*(int *)(param_1 + 0x26c) != 0) {
    cVar1 = FUN_0053a434(param_1);
    if (cVar1 != '\0') {
      iVar3 = FUN_005323d4(param_1,param_1 + 0x148);
      iVar6 = iVar6 + iVar3;
      cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x48))();
      if (cVar1 != '\0') {
        iVar3 = FUN_005323d4(param_1,param_1 + 0x120);
        iVar6 = iVar6 + iVar3 + (uint)*(byte *)(param_1 + 0x249) * *(int *)(iVar2 + 0x5c);
      }
      cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x4c))();
      if (cVar1 != '\0') {
        iVar3 = FUN_005323d4(param_1,param_1 + 0xf8);
        iVar6 = iVar6 + iVar3 + (uint)*(byte *)(param_1 + 0x249) * *(int *)(iVar2 + 0x5c);
      }
      if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x228) & 8) != 0) {
        iVar3 = FUN_005323d4(param_1,param_1 + 0x170);
        iVar6 = iVar6 + iVar3 + (uint)*(byte *)(param_1 + 0x249) * *(int *)(iVar2 + 0x5c);
      }
    }
  }
  iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
  if (0 < iVar3) {
    iVar6 = iVar6 + 6;
  }
  iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
  if (-1 < iVar3 + -1) {
    iVar7 = 0;
    do {
      uVar4 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),iVar7);
      iVar5 = FUN_0053b8b0(param_1,uVar4);
      iVar6 = iVar6 + iVar5 + (uint)*(byte *)(param_1 + 0x249) * *(int *)(iVar2 + 0x5c);
      iVar7 = iVar7 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return iVar6;
}

