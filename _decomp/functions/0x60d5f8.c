// rea decompile_all
// name: FUN_0060d5f8
// address: 0x60d5f8
// body: available
// range: 0x60d5f8-0x60d6c1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060d5f8(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  *(undefined1 *)(param_1 + 0x134) = *(undefined1 *)(param_2 + 0x134);
  FUN_0060c3b8(param_1,*(undefined4 *)(param_2 + 0x130));
  *(undefined1 *)(param_1 + 0x12d) = *(undefined1 *)(param_2 + 0x12d);
  *(undefined1 *)(param_1 + 300) = *(undefined1 *)(param_2 + 300);
  FUN_0060c0fc(param_1);
  FUN_00608978(*(undefined4 *)(param_1 + 0x138),*(undefined4 *)(*(int *)(param_2 + 0x138) + 8));
  iVar5 = *(int *)(*(int *)(param_1 + 0x138) + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      uVar3 = *(undefined4 *)(param_2 + 0x138);
      FUN_006089bc(uVar3,iVar6);
      iVar1 = FUN_004042f0();
      uVar2 = (**(code **)(iVar1 + 8))(iVar1,1,param_1);
      FUN_00608964(*(undefined4 *)(param_1 + 0x138),iVar6,uVar2);
      uVar3 = FUN_006089bc(uVar3,iVar6);
      piVar4 = (int *)FUN_006089bc(*(undefined4 *)(param_1 + 0x138),iVar6);
      (**(code **)(*piVar4 + 4))(piVar4,uVar3);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}

