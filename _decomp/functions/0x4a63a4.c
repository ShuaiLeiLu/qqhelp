// rea decompile_all
// name: FUN_004a63a4
// address: 0x4a63a4
// body: available
// range: 0x4a63a4-0x4a64a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a63a4(int param_1,uint *param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5
                 )

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  uint extraout_EDX;
  int iVar6;
  undefined4 extraout_EDX_00;
  uint extraout_EDX_01;
  int iVar7;
  int iVar8;
  bool bVar9;
  
  iVar8 = **(int **)(param_1 + 4);
  *param_2 = 0;
  param_2[1] = 0;
  iVar7 = iVar8;
  if (0 < iVar8) {
    do {
      uVar3 = FUN_004063fc(*param_2,param_2[1]);
      *param_2 = uVar3;
      param_2[1] = extraout_EDX;
      uVar3 = *(uint *)(*(int *)(param_1 + 4) + iVar7 * 8);
      iVar4 = uVar3 + *param_2;
      iVar6 = *(int *)(*(int *)(param_1 + 4) + 4 + iVar7 * 8) + param_2[1] +
              (uint)CARRY4(uVar3,*param_2);
      uVar5 = FUN_00406420(iVar4,iVar6);
      iVar1 = *(int *)(param_1 + 4);
      *(undefined4 *)(iVar1 + iVar7 * 8) = uVar5;
      *(undefined4 *)(iVar1 + 4 + iVar7 * 8) = extraout_EDX_00;
      uVar3 = FUN_0040649c(iVar4,iVar6,iVar1,param_4,param_5);
      *param_2 = uVar3;
      param_2[1] = extraout_EDX_01;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  for (; ((*(int *)(*(int *)(param_1 + 4) + 4 + iVar8 * 8) == 0 &&
          (*(int *)(*(int *)(param_1 + 4) + iVar8 * 8) == 0)) && (1 < iVar8)); iVar8 = iVar8 + -1) {
  }
  bVar9 = false;
  if (iVar8 >> 0x1f == (*(int **)(param_1 + 4))[1]) {
    bVar9 = iVar8 == **(int **)(param_1 + 4);
  }
  if (!bVar9) {
    FUN_00406a34(param_1 + 4,PTR_DAT_004a5cf0,1,iVar8 + 1);
    piVar2 = *(int **)(param_1 + 4);
    *piVar2 = iVar8;
    piVar2[1] = iVar8 >> 0x1f;
  }
  return;
}

