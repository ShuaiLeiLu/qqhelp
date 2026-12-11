// rea decompile_all
// name: FUN_004de828
// address: 0x4de828
// body: available
// range: 0x4de828-0x4de962 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004de828(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  
  FUN_004dd3d4(param_1);
  iVar3 = *(int *)(param_1 + 0x54);
  if (iVar3 == 0) {
    return;
  }
  if (*(char *)(param_1 + 4) != '\0') {
    uVar2 = FUN_004358a0(0xff000005);
    FUN_0043e3d8(iVar3,uVar2);
    uVar2 = FUN_004358a0(0xff000005);
    FUN_0043e63c(*(undefined4 *)(param_1 + 0x54),uVar2);
    uVar2 = FUN_004358a0(0xff000008);
    FUN_0043e624(*(undefined4 *)(param_1 + 0x54),uVar2);
    return;
  }
  cVar1 = FUN_005606e4(*(undefined4 *)PTR_DAT_00786e3c,
                       *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x34));
  if (cVar1 == '\0') {
    return;
  }
  cVar1 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x6c));
  if ((cVar1 == '\0') ||
     (iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c)),
     *(int *)(*(int *)(iVar3 + 0x7894) + 8 + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300) < 2))
  {
    iVar3 = 0;
  }
  else {
    iVar3 = 1;
  }
  if (*(char *)(*(int *)(param_1 + 0x6c) + 0xd) == '\0') {
    FUN_0043e3d8(*(undefined4 *)(param_1 + 0x54),
                 *(undefined4 *)
                  (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) +
                   *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0xc + iVar3 * 0x38));
    uVar2 = FUN_004358a0(*(undefined4 *)
                          (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) +
                           *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0xc + iVar3 * 0x38));
    FUN_0043e63c(*(undefined4 *)(param_1 + 0x54),uVar2);
  }
  if (*(char *)(*(int *)(param_1 + 0x6c) + 0xc) == '\0') {
    FUN_0043e624(*(undefined4 *)(param_1 + 0x54),
                 *(undefined4 *)
                  (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) +
                   *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0x10 + iVar3 * 0x38));
  }
  return;
}

