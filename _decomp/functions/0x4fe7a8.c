// rea decompile_all
// name: FUN_004fe7a8
// address: 0x4fe7a8
// body: available
// range: 0x4fe7a8-0x4fe873 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fe7a8(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int local_20;
  int local_1c;
  
  iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar1 = *(int *)(iVar1 + 0x7888);
  iVar2 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
  *param_2 = iVar2 + *(int *)(iVar1 + 0x68);
  if (*(int *)(param_1 + 0xbc) != 0) {
    FUN_0054bb70(*(int *)(param_1 + 0xbc),&local_20);
    *param_2 = *param_2 + local_20;
  }
  iVar2 = GetSystemMetrics(0x31);
  param_2[2] = iVar2 + *param_2;
  iVar2 = FUN_00530854(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
  iVar3 = FUN_004fadf0(param_1,1);
  iVar4 = GetSystemMetrics(0x32);
  uVar5 = (iVar2 + iVar3) - iVar4;
  iVar2 = (int)uVar5 >> 1;
  if (iVar2 < 0) {
    iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
  }
  param_2[1] = iVar2;
  if (*(int *)(param_1 + 0xbc) != 0) {
    FUN_0054bb70(*(int *)(param_1 + 0xbc),&local_20);
    param_2[1] = param_2[1] + local_1c;
  }
  iVar2 = GetSystemMetrics(0x32);
  param_2[3] = iVar2 + param_2[1];
  if ((*(int *)(param_1 + 0xbc) != 0) && (*(int *)(iVar1 + 0x44) == 1)) {
    FUN_00407c24(param_2,0,*(undefined4 *)(iVar1 + 0x40));
  }
  return;
}

