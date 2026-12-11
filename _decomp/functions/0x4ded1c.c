// rea decompile_all
// name: FUN_004ded1c
// address: 0x4ded1c
// body: available
// range: 0x4ded1c-0x4def94 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ded1c(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  
  FUN_004dd2bc(param_1);
  iVar3 = *(int *)(param_1 + 0x6c);
  if (((iVar3 != 0) && (*(int *)(iVar3 + 0x44) != 0)) &&
     ((*(byte *)(*(int *)(iVar3 + 0x44) + 0x1c) & 8) == 0)) {
    FUN_004d60d8(*(undefined4 *)(iVar3 + 0x44),s_FixedColor_004defa0,*(undefined4 *)(param_1 + 0xd0)
                );
    cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleFont_004defb4);
    if (cVar1 != '\0') {
      uVar2 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleFont_004defb4);
      FUN_00435d60(uVar2,*(undefined4 *)(param_1 + 0xdc));
    }
    cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_ControlLook_004defc8);
    if (cVar1 != '\0') {
      cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedFont_004defdc);
      if (cVar1 != '\0') {
        uVar2 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedFont_004defdc);
        FUN_00435d60(uVar2,*(undefined4 *)(param_1 + 0xdc));
      }
      FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridFixedLineColor_004deff0,
                   *(undefined4 *)(param_1 + 0xf4));
      FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridLineColor_004df00c,
                   *(undefined4 *)(param_1 + 0xf0));
      iVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_ControlLook_004defc8);
      if (iVar3 != 0) {
        FUN_004d60d8(iVar3,s_FixedGradientFrom_004df024,*(undefined4 *)(param_1 + 0xf8));
        FUN_004d60d8(iVar3,s_FixedGradientTo_004df040,*(undefined4 *)(param_1 + 0xfc));
        FUN_004d60d8(iVar3,s_FixedGradientMirrorFrom_004df058,*(undefined4 *)(param_1 + 0x100));
        FUN_004d60d8(iVar3,s_FixedGradientMirrorTo_004df078,*(undefined4 *)(param_1 + 0x104));
      }
      FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_SelectionColor_004df098,
                   *(undefined4 *)(param_1 + 0xe8));
      FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_SelectionTextColor_004df0b0,
                   *(undefined4 *)(param_1 + 0xec));
    }
    iVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridStyle_004df0cc);
    if (iVar3 != 0) {
      iVar3 = FUN_0055affc(iVar3,s_Title_004df0e0);
      if (iVar3 != 0) {
        FUN_004d60d8(iVar3,s_StartColor_004df0f0,*(undefined4 *)(param_1 + 0xf8));
        FUN_004d60d8(iVar3,s_EndColor_004df104,*(undefined4 *)(param_1 + 0xfc));
      }
    }
    cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_LineColors_004df118);
    if (cVar1 != '\0') {
      uVar2 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_LineColors_004df118);
      FUN_004d60d8(uVar2,s_FixedColor_004defa0,*(undefined4 *)(param_1 + 0xf4));
      FUN_004d60d8(uVar2,s_DataColor_004df12c,*(undefined4 *)(param_1 + 0xf0));
      FUN_004d60d8(uVar2,s_ShadowColor_004df140,*(undefined4 *)(param_1 + 0xf0));
    }
    FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FooterColor_004df154,
                 *(undefined4 *)(param_1 + 0xd4));
    FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FooterCellColor_004df168,
                 *(undefined4 *)(param_1 + 0xd8));
    FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleColor_004df180,
                 *(undefined4 *)(param_1 + 0xe0));
    FUN_004d60d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_IndicatorIconColor_004df194,
                 *(undefined4 *)(param_1 + 0xe4));
  }
  return;
}

