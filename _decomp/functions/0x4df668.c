// rea decompile_all
// name: FUN_004df668
// address: 0x4df668
// body: available
// range: 0x4df668-0x4dfa21 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004df668(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  FUN_004dd3d4(param_1);
  FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  uVar2 = FUN_0055ecc4();
  FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedColor_004dfa2c,uVar2);
  cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleFont_004dfa40);
  if (cVar1 != '\0') {
    uVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleFont_004dfa40);
    FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = FUN_0055eccc();
    FUN_00435d60(uVar3,uVar4);
  }
  cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_ControlLook_004dfa54);
  if (cVar1 != '\0') {
    cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedFont_004dfa68);
    if (cVar1 != '\0') {
      uVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedFont_004dfa68);
      FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      uVar4 = FUN_0055eccc();
      FUN_00435d60(uVar3,uVar4);
    }
    iVar6 = *(int *)(param_1 + 0x6c);
    iVar5 = FUN_0056d940(iVar6);
    FUN_004d60d8(*(undefined4 *)(iVar6 + 0x44),s_GridFixedLineColor_004dfa7c,
                 *(undefined4 *)(iVar5 + 0x7b20));
    uVar3 = FUN_00560690(*(undefined4 *)PTR_DAT_00786e3c);
    uVar4 = FUN_00560688(*(undefined4 *)PTR_DAT_00786e3c);
    uVar3 = FUN_00515eb8(uVar4,uVar3);
    FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridLineColor_004dfa98,uVar3);
    iVar6 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_ControlLook_004dfa54);
    if (iVar6 != 0) {
      FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      uVar3 = FUN_00560688();
      uVar3 = FUN_00515eb8(uVar2,uVar3);
      FUN_004d60d8(iVar6,s_FixedGradientFrom_004dfab0,uVar3);
      FUN_004d60d8(iVar6,s_FixedGradientTo_004dfacc,uVar2);
      uVar3 = FUN_00515eb8(uVar2,0);
      FUN_004d60d8(iVar6,s_FixedGradientMirrorFrom_004dfae4,uVar3);
      uVar3 = FUN_00515eb8(uVar2,0xffffff);
      FUN_004d60d8(iVar6,s_FixedGradientMirrorTo_004dfb04,uVar3);
    }
    iVar6 = *(int *)(param_1 + 0x6c);
    uVar3 = FUN_0056d940(iVar6);
    uVar3 = FUN_00560698(uVar3,1);
    FUN_004d60d8(*(undefined4 *)(iVar6 + 0x44),s_SelectionColor_004dfb24,uVar3);
    iVar6 = *(int *)(param_1 + 0x6c);
    uVar3 = FUN_0056d940(iVar6);
    uVar3 = FUN_005606ac(uVar3,1);
    FUN_004d60d8(*(undefined4 *)(iVar6 + 0x44),s_SelectionTextColor_004dfb3c,uVar3);
  }
  iVar6 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridStyle_004dfb58);
  if (iVar6 != 0) {
    iVar6 = FUN_0055affc(iVar6,s_Title_004dfb6c);
    if (iVar6 != 0) {
      FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      uVar3 = FUN_00560688();
      uVar3 = FUN_00515eb8(uVar2,uVar3);
      FUN_004d60d8(iVar6,s_StartColor_004dfb7c,uVar3);
      FUN_004d60d8(iVar6,s_EndColor_004dfb90,uVar2);
    }
  }
  cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_LineColors_004dfba4);
  if (cVar1 != '\0') {
    uVar2 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_LineColors_004dfba4);
    iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    FUN_004d60d8(uVar2,s_FixedColor_004dfa2c,*(undefined4 *)(iVar6 + 0x7b20));
    uVar3 = FUN_00560690(*(undefined4 *)PTR_DAT_00786e3c);
    uVar4 = FUN_00560688(*(undefined4 *)PTR_DAT_00786e3c);
    uVar3 = FUN_00515eb8(uVar4,uVar3);
    FUN_004d60d8(uVar2,s_DataColor_004dfbb8,uVar3);
    uVar3 = FUN_00560690(*(undefined4 *)PTR_DAT_00786e3c);
    uVar4 = FUN_00560688(*(undefined4 *)PTR_DAT_00786e3c);
    uVar3 = FUN_00515eb8(uVar4,uVar3);
    FUN_004d60d8(uVar2,s_ShadowColor_004dfbcc,uVar3);
  }
  iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar6 = *(int *)(iVar6 + 0x789c);
  iVar5 = *(int *)(param_1 + 0x6c);
  iVar7 = FUN_0056d940(iVar5);
  FUN_004d60d8(*(undefined4 *)(iVar5 + 0x44),s_FooterColor_004dfbe0,
               *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0xc + iVar6 * 300));
  iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar6 = *(int *)(iVar6 + 0x789c);
  iVar5 = *(int *)(param_1 + 0x6c);
  iVar7 = FUN_0056d940(iVar5);
  FUN_004d60d8(*(undefined4 *)(iVar5 + 0x44),s_FooterCellColor_004dfbf4,
               *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0xc + iVar6 * 300));
  iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar6 = *(int *)(iVar6 + 0x789c);
  iVar5 = *(int *)(param_1 + 0x6c);
  iVar7 = FUN_0056d940(iVar5);
  FUN_004d60d8(*(undefined4 *)(iVar5 + 0x44),s_TitleColor_004dfc0c,
               *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0xc + iVar6 * 300));
  iVar6 = *(int *)(param_1 + 0x6c);
  iVar5 = FUN_0056d940(iVar6);
  FUN_004d60d8(*(undefined4 *)(iVar6 + 0x44),s_IndicatorIconColor_004dfc20,
               *(undefined4 *)
                (*(int *)(iVar5 + 0x7894) + 0x10 + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300))
  ;
  return;
}

