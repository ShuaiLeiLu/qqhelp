// rea decompile_all
// name: FUN_004c03f8
// address: 0x4c03f8
// body: available
// range: 0x4c03f8-0x4c05f8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004c03f8(int param_1)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  fVar1 = _DAT_004c05fc - _DAT_004c05fc * *(float *)(param_1 + 0x114);
  fVar2 = _DAT_004c05fc - _DAT_004c05fc * *(float *)(param_1 + 0x11c);
  FUN_00406a34(param_1 + 0x120,PTR_DAT_004b83ac,1,0x100,fVar1,
               (*(float *)(param_1 + 0x114) * fVar1) / *(float *)(param_1 + 0x118),fVar2,
               (*(float *)(param_1 + 0x11c) * fVar2) / *(float *)(param_1 + 0x118));
  FUN_00406a34(param_1 + 0x124,PTR_DAT_004b83ac,1,0x100);
  FUN_00406a34(param_1 + 0x128,PTR_DAT_004b83ac,1,0x100);
  FUN_00406a34(param_1 + 300,PTR_DAT_004b83ac,1,0x100);
  if (*(char *)(param_1 + 0x130) == '\v') {
    iVar5 = 0;
    do {
      uVar3 = FUN_004034f4();
      *(undefined4 *)(*(int *)(param_1 + 0x120) + iVar5 * 4) = uVar3;
      uVar3 = FUN_004034f4();
      *(undefined4 *)(*(int *)(param_1 + 0x124) + iVar5 * 4) = uVar3;
      iVar4 = FUN_004034f4();
      *(int *)(*(int *)(param_1 + 0x128) + iVar5 * 4) = -iVar4;
      iVar4 = FUN_004034f4();
      *(int *)(*(int *)(param_1 + 300) + iVar5 * 4) = -iVar4;
      iVar5 = iVar5 + 1;
    } while (iVar5 != 0x100);
  }
  else {
    iVar5 = 0;
    do {
      uVar3 = FUN_004034f4();
      *(undefined4 *)(*(int *)(param_1 + 0x120) + iVar5 * 4) = uVar3;
      uVar3 = FUN_004034f4();
      *(undefined4 *)(*(int *)(param_1 + 0x124) + iVar5 * 4) = uVar3;
      iVar4 = FUN_004034f4();
      *(int *)(*(int *)(param_1 + 0x128) + iVar5 * 4) = -iVar4;
      iVar4 = FUN_004034f4();
      *(int *)(*(int *)(param_1 + 300) + iVar5 * 4) = -iVar4;
      iVar5 = iVar5 + 1;
    } while (iVar5 != 0x100);
  }
  return;
}

