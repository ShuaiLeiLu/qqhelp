// rea decompile_all
// name: FUN_004c754c
// address: 0x4c754c
// body: available
// range: 0x4c754c-0x4c7674 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_004c754c(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined1 *puVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 *puVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  int aiStack_58 [2];
  int iStack_50;
  undefined4 local_4c;
  undefined4 local_48 [3];
  undefined4 local_3c;
  undefined1 local_28;
  undefined1 local_24 [16];
  undefined1 local_14 [8];
  
  local_3c = 0xffff00fe;
  local_28 = 0;
  local_4c = 0xff00fe;
  local_48[0] = 0;
  piVar4 = (int *)FUN_00515c24(*(undefined4 *)(DAT_0078cb30 + 0xb8));
  uVar2 = *(undefined4 *)(param_1 + 0x240);
  uVar14 = 0;
  puVar13 = local_48;
  uVar12 = 1;
  uVar11 = 0;
  uVar15 = uVar2;
  FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),local_24,*(undefined4 *)(param_1 + 0x4c));
  puVar10 = local_24;
  FUN_00407b80(0,0,local_14,puVar10,uVar11,uVar12,puVar13,uVar14,uVar15);
  FUN_0050ed10(*(undefined4 *)(param_1 + 0x238),*(undefined4 *)(param_1 + 0x23c),uVar2,
               *(undefined4 *)PTR_DAT_00786e3c,piVar4,local_14,puVar10,uVar11,uVar12,puVar13,uVar14,
               uVar15);
  iVar5 = (**(code **)(*piVar4 + 0x20))();
  iVar6 = (**(code **)(*piVar4 + 0x2c))();
  local_4c._0_3_ = CONCAT12(0xfe,(undefined2)local_4c);
  local_4c = CONCAT31(local_4c._1_3_,0xff);
  cVar3 = FUN_0050b4d0(piVar4,aiStack_58,&iStack_50);
  if ((cVar3 != '\0') && (-1 < iVar5 + -1)) {
    iVar9 = 0;
    do {
      if (-1 < iVar6 + -1) {
        iVar7 = 0;
        iVar8 = iVar6;
        do {
          piVar1 = (int *)(iStack_50 * iVar9 + aiStack_58[0] + iVar7 * 4);
          if (*piVar1 == local_4c) {
            *piVar1 = 0xffffff;
          }
          else {
            *piVar1 = 0;
          }
          iVar7 = iVar7 + 1;
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
      }
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return piVar4;
}

