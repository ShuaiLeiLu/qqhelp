// rea decompile_all
// name: FUN_0041a0a8
// address: 0x41a0a8
// body: available
// range: 0x41a0a8-0x41a29f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041a0a8(void)

{
  HMODULE pHVar1;
  undefined1 auStackY_8c [128];
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  undefined1 *puVar20;
  undefined1 *puVar21;
  undefined1 *puVar22;
  
  puVar2 = auStackY_8c + 0x88;
  puVar3 = auStackY_8c + 0x88;
  puVar4 = auStackY_8c + 0x88;
  puVar5 = auStackY_8c + 0x88;
  puVar6 = auStackY_8c + 0x88;
  puVar7 = auStackY_8c + 0x88;
  puVar8 = auStackY_8c + 0x88;
  puVar9 = auStackY_8c + 0x88;
  puVar10 = auStackY_8c + 0x88;
  puVar11 = auStackY_8c + 0x88;
  puVar12 = auStackY_8c + 0x88;
  puVar13 = auStackY_8c + 0x88;
  puVar14 = auStackY_8c + 0x88;
  puVar15 = auStackY_8c + 0x88;
  puVar16 = auStackY_8c + 0x88;
  puVar17 = auStackY_8c + 0x88;
  puVar18 = auStackY_8c + 0x88;
  puVar19 = auStackY_8c + 0x88;
  puVar20 = auStackY_8c + 0x88;
  puVar21 = auStackY_8c + 0x88;
  puVar22 = auStackY_8c + 0x88;
  pHVar1 = GetModuleHandleA(s_oleaut32_dll_0041a2a0);
  DAT_0078ab54 = FUN_0041a070(s_VariantChangeTypeEx_0041a2b0,FUN_00419be4);
  _DAT_0078ab58 = FUN_0041a070(s_VarNeg_0041a2c4,&LAB_00419c14,puVar2,auStackY_8c + 0x88,pHVar1);
  _DAT_0078ab5c = FUN_0041a070(s_VarNot_0041a2cc,&LAB_00419c14,puVar3);
  _DAT_0078ab60 = FUN_0041a070(s_VarAdd_0041a2d4,FUN_00419c20,puVar4);
  _DAT_0078ab64 = FUN_0041a070(s_VarSub_0041a2dc,FUN_00419c20,puVar5);
  _DAT_0078ab68 = FUN_0041a070(s_VarMul_0041a2e4,FUN_00419c20,puVar6);
  _DAT_0078ab6c = FUN_0041a070(s_VarDiv_0041a2ec,FUN_00419c20,puVar7);
  _DAT_0078ab70 = FUN_0041a070(s_VarIdiv_0041a2f4,FUN_00419c20,puVar8);
  _DAT_0078ab74 = FUN_0041a070(s_VarMod_0041a2fc,FUN_00419c20,puVar9);
  _DAT_0078ab78 = FUN_0041a070(s_VarAnd_0041a304,FUN_00419c20,puVar10);
  _DAT_0078ab7c = FUN_0041a070(s_VarOr_0041a30c,FUN_00419c20,puVar11);
  _DAT_0078ab80 = FUN_0041a070(s_VarXor_0041a314,FUN_00419c20,puVar12);
  _DAT_0078ab84 = FUN_0041a070(s_VarCmp_0041a31c,FUN_00419c2c,puVar13);
  DAT_0078ab88 = FUN_0041a070(s_VarI4FromStr_0041a324,FUN_00419c38,puVar14);
  _DAT_0078ab8c = FUN_0041a070(s_VarR4FromStr_0041a334,&LAB_00419ca4,puVar15);
  DAT_0078ab90 = FUN_0041a070(s_VarR8FromStr_0041a344,&LAB_00419d10,puVar16);
  DAT_0078ab94 = FUN_0041a070(s_VarDateFromStr_0041a354,&LAB_00419d7c,puVar17);
  DAT_0078ab98 = FUN_0041a070(s_VarCyFromStr_0041a364,&LAB_00419de8,puVar18);
  DAT_0078ab9c = FUN_0041a070(s_VarBoolFromStr_0041a374,&LAB_00419e54,puVar19);
  DAT_0078aba0 = FUN_0041a070(s_VarBstrFromCy_0041a384,&LAB_00419ed4,puVar20);
  DAT_0078aba4 = FUN_0041a070(s_VarBstrFromDate_0041a394,&LAB_00419f44,puVar21);
  DAT_0078aba8 = FUN_0041a070(s_VarBstrFromBool_0041a3a4,&LAB_00419fb4,puVar22,auStackY_8c + 0x88);
  return;
}

