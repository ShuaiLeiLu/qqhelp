// rea decompile_all
// name: FUN_004df1a8
// address: 0x4df1a8
// body: available
// range: 0x4df1a8-0x4df46a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004df1a8(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  FUN_004dd364(param_1);
  uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedColor_004df474);
  *(undefined4 *)(param_1 + 0xd0) = uVar2;
  cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleFont_004df488);
  if (cVar1 != '\0') {
    iVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleFont_004df488);
    *(undefined4 *)(param_1 + 0xdc) = *(undefined4 *)(iVar3 + 0x18);
  }
  cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_ControlLook_004df49c);
  if (cVar1 != '\0') {
    cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedFont_004df4b0);
    if (cVar1 != '\0') {
      iVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FixedFont_004df4b0);
      uVar2 = FUN_004358a0(*(undefined4 *)(iVar3 + 0x18));
      *(undefined4 *)(param_1 + 0xdc) = uVar2;
    }
    uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                         s_GridFixedLineColor_004df4c4);
    *(undefined4 *)(param_1 + 0xf4) = uVar2;
    uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridLineColor_004df4e0);
    *(undefined4 *)(param_1 + 0xf0) = uVar2;
    iVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_ControlLook_004df49c);
    if (iVar3 != 0) {
      iVar4 = FUN_004d6104(iVar3,s_FixedGradientFrom_004df4f8);
      *(int *)(param_1 + 0xf8) = iVar4;
      if (iVar4 == 0x1fffffff) {
        *(undefined4 *)(param_1 + 0xf8) = 0xff00000f;
      }
      iVar4 = FUN_004d6104(iVar3,s_FixedGradientTo_004df514);
      *(int *)(param_1 + 0xfc) = iVar4;
      if (iVar4 == 0x1fffffff) {
        *(undefined4 *)(param_1 + 0xfc) = 0xff00000f;
      }
      iVar4 = FUN_004d6104(iVar3,s_FixedGradientMirrorFrom_004df52c);
      *(int *)(param_1 + 0x100) = iVar4;
      if (iVar4 == 0x1fffffff) {
        *(undefined4 *)(param_1 + 0x100) = 0xff00000f;
      }
      iVar3 = FUN_004d6104(iVar3,s_FixedGradientMirrorTo_004df54c);
      *(int *)(param_1 + 0x104) = iVar3;
      if (iVar3 == 0x1fffffff) {
        *(undefined4 *)(param_1 + 0x104) = 0xff00000f;
      }
    }
    uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_SelectionColor_004df56c)
    ;
    *(undefined4 *)(param_1 + 0xe8) = uVar2;
    uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                         s_SelectionTextColor_004df584);
    *(undefined4 *)(param_1 + 0xec) = uVar2;
  }
  iVar3 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_GridStyle_004df5a0);
  if (iVar3 != 0) {
    iVar3 = FUN_0055affc(iVar3,s_Title_004df5b4);
    if (iVar3 != 0) {
      iVar4 = FUN_004d6104(iVar3,s_StartColor_004df5c4);
      *(int *)(param_1 + 0xf8) = iVar4;
      if (iVar4 == 0x1fffffff) {
        *(undefined4 *)(param_1 + 0xf8) = 0xff00000f;
      }
      iVar3 = FUN_004d6104(iVar3,s_EndColor_004df5d8);
      *(int *)(param_1 + 0xfc) = iVar3;
      if (iVar3 == 0x1fffffff) {
        *(undefined4 *)(param_1 + 0xfc) = 0xff00000f;
      }
    }
  }
  cVar1 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_LineColors_004df5ec);
  if (cVar1 != '\0') {
    uVar2 = FUN_0055affc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_LineColors_004df5ec);
    uVar5 = FUN_004d6104(uVar2,s_FixedColor_004df474);
    *(undefined4 *)(param_1 + 0xf4) = uVar5;
    uVar2 = FUN_004d6104(uVar2,s_DataColor_004df600);
    *(undefined4 *)(param_1 + 0xf0) = uVar2;
  }
  uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FooterColor_004df614);
  *(undefined4 *)(param_1 + 0xd4) = uVar2;
  uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FooterCellColor_004df628);
  *(undefined4 *)(param_1 + 0xd8) = uVar2;
  uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_TitleColor_004df640);
  *(undefined4 *)(param_1 + 0xe0) = uVar2;
  uVar2 = FUN_004d6104(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                       s_IndicatorIconColor_004df654);
  *(undefined4 *)(param_1 + 0xe4) = uVar2;
  return;
}

