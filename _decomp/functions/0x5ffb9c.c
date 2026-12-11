// rea decompile_all
// name: FUN_005ffb9c
// address: 0x5ffb9c
// body: available
// range: 0x5ffb9c-0x5ffdf6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005ffb9c(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int local_12c;
  int local_124;
  int aiStack_110 [64];
  
  iVar1 = *(int *)(param_1 + 0x168);
  iVar2 = *(int *)(param_1 + 0x13c);
  uVar3 = *(undefined4 *)(param_1 + 0x144);
  *(undefined4 *)(iVar1 + 0x10) = **(undefined4 **)(param_1 + 0x18);
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0x18) + 4);
  if ((*(int *)(param_1 + 0xc4) != 0) && (*(int *)(iVar1 + 0x44) == 0)) {
    FUN_005ff794(iVar1,*(undefined4 *)(iVar1 + 0x48));
  }
  iVar4 = *param_2;
  local_124 = 0;
  iVar5 = *(int *)(param_1 + 0x138);
  piVar9 = aiStack_110 + iVar5;
  piVar8 = &DAT_00782cf8 + iVar5;
  for (; iVar5 <= iVar2; iVar5 = iVar5 + 1) {
    local_12c = (int)*(short *)(iVar4 + *piVar8 * 2);
    if (local_12c < 0) {
      local_12c = -local_12c;
    }
    local_12c = local_12c >> ((byte)uVar3 & 0x1f);
    *piVar9 = local_12c;
    if (local_12c == 1) {
      local_124 = iVar5;
    }
    piVar9 = piVar9 + 1;
    piVar8 = piVar8 + 1;
  }
  iVar10 = *(int *)(iVar1 + 0x40) + *(int *)(iVar1 + 0x3c);
  iVar12 = 0;
  iVar5 = *(int *)(param_1 + 0x138);
  iVar11 = 0;
  piVar8 = &DAT_00782cf8 + iVar5;
  piVar9 = aiStack_110 + iVar5;
  for (; iVar5 <= iVar2; iVar5 = iVar5 + 1) {
    iVar6 = *piVar9;
    if (iVar6 == 0) {
      iVar12 = iVar12 + 1;
    }
    else {
      while ((0xf < iVar12 && (iVar5 <= local_124))) {
        FUN_005ff730(iVar1);
        FUN_005ff6d8(iVar1,*(undefined4 *)(iVar1 + 0x34),0xf0);
        iVar12 = iVar12 + -0x10;
        FUN_005ff704(iVar1,iVar10,iVar11);
        iVar10 = *(int *)(iVar1 + 0x40);
        iVar11 = 0;
      }
      if (iVar6 < 2) {
        FUN_005ff730(iVar1);
        FUN_005ff6d8(iVar1,*(undefined4 *)(iVar1 + 0x34),iVar12 * 0x10 + 1);
        FUN_005ff61c(iVar1,-1 < *(short *)(iVar4 + *piVar8 * 2),1);
        FUN_005ff704(iVar1,iVar10,iVar11);
        iVar10 = *(int *)(iVar1 + 0x40);
        iVar11 = 0;
        iVar12 = 0;
      }
      else {
        local_12c._0_1_ = (byte)iVar6;
        *(byte *)(iVar10 + iVar11) = (byte)local_12c & 1;
        iVar11 = iVar11 + 1;
      }
    }
    piVar8 = piVar8 + 1;
    piVar9 = piVar9 + 1;
  }
  if ((0 < iVar12) || (iVar11 != 0)) {
    *(int *)(iVar1 + 0x38) = *(int *)(iVar1 + 0x38) + 1;
    *(int *)(iVar1 + 0x3c) = *(int *)(iVar1 + 0x3c) + iVar11;
    if ((*(int *)(iVar1 + 0x38) == 0x7fff) || (0x3a9 < *(uint *)(iVar1 + 0x3c))) {
      FUN_005ff730(iVar1);
    }
  }
  puVar7 = *(undefined4 **)(param_1 + 0x18);
  *puVar7 = *(undefined4 *)(iVar1 + 0x10);
  puVar7[1] = *(undefined4 *)(iVar1 + 0x14);
  if (*(int *)(param_1 + 0xc4) != 0) {
    if (*(int *)(iVar1 + 0x44) == 0) {
      *(int *)(iVar1 + 0x44) = *(int *)(param_1 + 0xc4);
      *(int *)(iVar1 + 0x48) = *(int *)(iVar1 + 0x48) + 1;
      *(uint *)(iVar1 + 0x48) = *(uint *)(iVar1 + 0x48) & 7;
    }
    *(int *)(iVar1 + 0x44) = *(int *)(iVar1 + 0x44) + -1;
  }
  return 1;
}

