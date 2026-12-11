// rea decompile_all
// name: FUN_0069804c
// address: 0x69804c
// body: available
// range: 0x69804c-0x6988d8 inclusive
// range: 0x6988e3-0x698a09 inclusive
// range: 0x698a14-0x698a35 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69807b (push 0x698ab0 followed by fs-segment stack chaining); handler 0x698ab0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x698089 (push 0x698a47 followed by fs-segment stack chaining); handler 0x698a47 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6980a8 (push 0x698a36 followed by fs-segment stack chaining); handler 0x698a36 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6986c1 (push 0x6988d9 followed by fs-segment stack chaining); handler 0x6988d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69894d (push 0x698a0a followed by fs-segment stack chaining); handler 0x698a0a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0069804c(int param_1)

{
  undefined1 uVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined1 *puVar5;
  uint uVar6;
  undefined1 *puVar7;
  int iVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [4];
  undefined4 uStack_60;
  undefined8 uStack_5c;
  int iStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_c;
  undefined4 local_8;
  
  iVar8 = 0x14;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_20 = (int *)0x698070;
  FUN_00405e38(local_64,PTR_DAT_006cc510);
  local_24 = &LAB_00698ab0;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  puStack_30 = &LAB_00698a47;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  puStack_38 = (undefined1 *)0x69809a;
  local_2c = local_64 + 0x60;
  local_20 = (int *)(local_64 + 0x60);
  piVar2 = (int *)FUN_0058eef8(PTR_PTR_00588bb0,1,0);
  puStack_3c = &LAB_00698a36;
  puStack_40 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_40;
  puStack_44 = (undefined1 *)0x6980c0;
  puStack_38 = local_64 + 0x60;
  FUN_004055e8(&local_24,*(undefined4 *)PTR_DAT_00786f54,s_xml_animal_xml_00698ac8);
  puStack_44 = (undefined1 *)0x6980cb;
  (**(code **)(*piVar2 + 0x54))(piVar2,local_24);
  puStack_44 = (undefined1 *)0x6980d3;
  uVar3 = FUN_0058f038(piVar2);
  puStack_44 = (undefined1 *)0x6980dd;
  piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
  puStack_44 = (undefined1 *)0x6980e2;
  puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x34))();
  puStack_48 = (undefined1 *)0x6980ff;
  puStack_44 = puVar5;
  FUN_00406a34(param_1 + 4,PTR_DAT_00697a58,1);
  if (-1 < (int)(puVar5 + -1)) {
    local_c = 0;
    local_2c = puVar5;
    do {
      *(undefined1 *)(*(int *)(param_1 + 4) + 0x88 + local_c * 0x90) = 0;
      puStack_44 = (undefined1 *)0x698137;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698141;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x698149;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698153;
      piVar4 = (int *)FUN_00589434(uVar3,&DAT_00698af0);
      puStack_44 = (undefined1 *)0x69815b;
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      *(undefined4 *)(*(int *)(param_1 + 4) + local_c * 0x90) = uVar3;
      *(int *)(*(int *)(param_1 + 4) + 4 + local_c * 0x90) =
           *(int *)(*(int *)(param_1 + 4) + local_c * 0x90) + 10000;
      puStack_44 = (undefined1 *)0x698195;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x69819f;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x6981a7;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x6981b1;
      piVar4 = (int *)FUN_00589434(uVar3,s_cType_00698afc);
      puStack_44 = (undefined1 *)0x6981b9;
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      *(undefined4 *)(*(int *)(param_1 + 4) + 0x8c + local_c * 0x90) = uVar3;
      puStack_44 = (undefined1 *)0x6981d6;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x6981e0;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x6981e8;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x6981f2;
      uVar3 = FUN_00589434(uVar3,&DAT_00698b0c);
      puStack_44 = (undefined1 *)0x6981fa;
      FUN_00589674(uVar3,&local_6c);
      puStack_44 = (undefined1 *)0x698205;
      FUN_0040cad8(local_6c,&local_68);
      puStack_44 = (undefined1 *)0x69821f;
      FUN_00405564(*(int *)(param_1 + 4) + 8 + local_c * 0x90,local_68);
      puStack_44 = (undefined1 *)0x698227;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698231;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x698239;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698243;
      uVar3 = FUN_00589434(uVar3,s_product_00698b1c);
      puStack_44 = (undefined1 *)0x69824b;
      FUN_00589674(uVar3,&local_74);
      puStack_44 = (undefined1 *)0x698256;
      FUN_0040cad8(local_74,&local_70);
      puStack_44 = (undefined1 *)0x698270;
      FUN_00405564(*(int *)(param_1 + 4) + 0xc + local_c * 0x90,local_70);
      puStack_44 = (undefined1 *)0x698278;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698282;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x69828a;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698294;
      uVar3 = FUN_00589434(uVar3,s_house_00698b2c);
      puStack_44 = (undefined1 *)0x69829c;
      FUN_00589674(uVar3,&local_78);
      puStack_44 = (undefined1 *)0x6982b6;
      FUN_00405564(*(int *)(param_1 + 4) + 0x2c + local_c * 0x90,local_78);
      puStack_44 = (undefined1 *)0x6982d2;
      iVar8 = FUN_004058e0(&DAT_00698b3c,
                           *(undefined4 *)(*(int *)(param_1 + 4) + 0x2c + local_c * 0x90));
      if (0 < iVar8) {
        *(undefined1 *)(*(int *)(param_1 + 4) + 0x88 + local_c * 0x90) = 1;
        puStack_44 = (undefined1 *)0x698312;
        FUN_004055e8(*(int *)(param_1 + 4) + 8 + local_c * 0x90,&DAT_00698b4c,
                     *(undefined4 *)(*(int *)(param_1 + 4) + 8 + local_c * 0x90));
      }
      puStack_44 = (undefined1 *)0x69831a;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698324;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x69832c;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698336;
      uVar3 = FUN_00589434(uVar3,&DAT_00698b5c);
      puStack_44 = (undefined1 *)0x69833e;
      FUN_00589674(uVar3,&local_7c);
      puStack_44 = (undefined1 *)0x698358;
      FUN_00405564(*(int *)(param_1 + 4) + 0x30 + local_c * 0x90,local_7c);
      puStack_48 = (undefined1 *)0x69835e;
      puStack_44 = local_64 + 0x60;
      uVar3 = FUN_00697c50();
      *(undefined4 *)(*(int *)(param_1 + 4) + 0x34 + local_c * 0x90) = uVar3;
      *(undefined1 *)(*(int *)(param_1 + 4) + 0x49 + local_c * 0x90) = 0;
      puStack_44 = (undefined1 *)0x69838c;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698396;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x69839e;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x6983a8;
      piVar4 = (int *)FUN_00589434(uVar3,s_cLevel_00698b68);
      puStack_44 = (undefined1 *)0x6983b0;
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      *(undefined4 *)(*(int *)(param_1 + 4) + 0x10 + local_c * 0x90) = uVar3;
      puStack_44 = (undefined1 *)0x6983e1;
      FUN_00405330(*(int *)(param_1 + 4) + 0x80 + local_c * 0x90,&DAT_00698b78);
      puStack_44 = (undefined1 *)0x6983e9;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x6983f3;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x6983fb;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698405;
      iVar8 = FUN_00589434(uVar3,s_series_id_00698b8c);
      if (iVar8 != 0) {
        puStack_44 = (undefined1 *)0x698411;
        uVar3 = FUN_0058f038(piVar2);
        puStack_44 = (undefined1 *)0x69841b;
        piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
        puStack_44 = (undefined1 *)0x698423;
        uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
        puStack_44 = (undefined1 *)0x69842d;
        piVar4 = (int *)FUN_00589434(uVar3,s_series_id_00698b8c);
        puStack_44 = (undefined1 *)0x698435;
        uVar3 = (**(code **)(*piVar4 + 0x100))();
        *(undefined4 *)(*(int *)(param_1 + 4) + 0x6c + local_c * 0x90) = uVar3;
      }
      puStack_44 = (undefined1 *)0x69844f;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698459;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x698461;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x69846b;
      iVar8 = FUN_00589434(uVar3,s_researchable_00698ba0);
      if (iVar8 != 0) {
        puStack_44 = (undefined1 *)0x698477;
        uVar3 = FUN_0058f038(piVar2);
        puStack_44 = (undefined1 *)0x698481;
        piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
        puStack_44 = (undefined1 *)0x698489;
        uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
        puStack_44 = (undefined1 *)0x698493;
        piVar4 = (int *)FUN_00589434(uVar3,s_researchable_00698ba0);
        puStack_44 = (undefined1 *)0x69849b;
        uVar1 = (**(code **)(*piVar4 + 0xf4))();
        *(undefined1 *)(*(int *)(param_1 + 4) + 0x4b + local_c * 0x90) = uVar1;
      }
      puStack_44 = (undefined1 *)0x6984b5;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x6984bf;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x6984c7;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x6984d1;
      iVar8 = FUN_00589434(uVar3,s_houseLv_00698bb8);
      if (iVar8 != 0) {
        puStack_44 = (undefined1 *)0x6984dd;
        uVar3 = FUN_0058f038(piVar2);
        puStack_44 = (undefined1 *)0x6984e7;
        piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
        puStack_44 = (undefined1 *)0x6984ef;
        uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
        puStack_44 = (undefined1 *)0x6984f9;
        piVar4 = (int *)FUN_00589434(uVar3,s_houseLv_00698bb8);
        puStack_44 = (undefined1 *)0x698501;
        uVar3 = (**(code **)(*piVar4 + 0x100))();
        *(undefined4 *)(*(int *)(param_1 + 4) + 0x4c + local_c * 0x90) = uVar3;
      }
      puStack_44 = (undefined1 *)0x69851b;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x698525;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x69852d;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698537;
      iVar8 = FUN_00589434(uVar3,s_qdprice_00698bc8);
      if (iVar8 != 0) {
        puStack_44 = (undefined1 *)0x698543;
        uVar3 = FUN_0058f038(piVar2);
        puStack_44 = (undefined1 *)0x69854d;
        piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
        puStack_44 = (undefined1 *)0x698555;
        uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
        puStack_44 = (undefined1 *)0x69855f;
        piVar4 = (int *)FUN_00589434(uVar3,s_qdprice_00698bc8);
        puStack_44 = (undefined1 *)0x698567;
        uVar3 = (**(code **)(*piVar4 + 0x100))();
        *(undefined4 *)(*(int *)(param_1 + 4) + 0x50 + local_c * 0x90) = uVar3;
      }
      puStack_44 = (undefined1 *)0x698581;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x69858b;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x698593;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x69859d;
      iVar8 = FUN_00589434(uVar3,s_deadline_00698bd8);
      if (iVar8 != 0) {
        puStack_44 = (undefined1 *)0x6985a9;
        uVar3 = FUN_0058f038(piVar2);
        puStack_44 = (undefined1 *)0x6985b3;
        piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
        puStack_44 = (undefined1 *)0x6985bb;
        uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
        puStack_44 = (undefined1 *)0x6985c5;
        piVar4 = (int *)FUN_00589434(uVar3,s_deadline_00698bd8);
        puStack_44 = (undefined1 *)0x6985cd;
        uVar3 = (**(code **)(*piVar4 + 0x100))();
        *(undefined4 *)(*(int *)(param_1 + 4) + 0x68 + local_c * 0x90) = uVar3;
      }
      puStack_44 = (undefined1 *)0x6985e7;
      uVar3 = FUN_0058f038(piVar2);
      puStack_44 = (undefined1 *)0x6985f1;
      piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
      puStack_44 = (undefined1 *)0x6985f9;
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      puStack_44 = (undefined1 *)0x698603;
      iVar8 = FUN_00589434(uVar3,s_iscoinexp_00698bec);
      if (iVar8 != 0) {
        puStack_44 = (undefined1 *)0x69860f;
        uVar3 = FUN_0058f038(piVar2);
        puStack_44 = (undefined1 *)0x698619;
        piVar4 = (int *)FUN_00589780(uVar3,s_animals_00698ae0);
        puStack_44 = (undefined1 *)0x698621;
        uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
        puStack_44 = (undefined1 *)0x69862b;
        piVar4 = (int *)FUN_00589434(uVar3,s_iscoinexp_00698bec);
        puStack_44 = (undefined1 *)0x698633;
        uVar3 = (**(code **)(*piVar4 + 0x100))();
        *(undefined4 *)(*(int *)(param_1 + 4) + 0x54 + local_c * 0x90) = uVar3;
      }
      local_c = local_c + 1;
      local_2c = local_2c + -1;
    } while (local_2c != (undefined1 *)0x0);
  }
  puStack_44 = (undefined1 *)0x698667;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetAnimals_00698c34,
               s_http___mc__s_qq_com_cgi_bin_cgi__00698c00);
  puStack_44 = (undefined1 *)0x1;
  puStack_48 = local_64 + 0x48;
  puStack_4c = (undefined1 *)0x69867e;
  FUN_0069a0c4(*(undefined4 *)PTR_DAT_00786c48,0x34,local_64);
  puStack_4c = (undefined1 *)0x698689;
  FUN_00405b74(&local_80,unaff_EDI);
  puStack_4c = (undefined1 *)0x698694;
  FUN_005e5b04(local_80,&local_20);
  puStack_4c = (undefined1 *)0x69869f;
  iVar8 = (**(code **)(*local_20 + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
    local_c = 0;
    local_2c = *(undefined1 **)(iVar8 + 8);
    do {
      puStack_50 = &LAB_006988d9;
      iStack_54 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&iStack_54;
      uStack_5c = (double)CONCAT44(0x6986cf,(undefined4)uStack_5c);
      puStack_4c = local_64 + 0x60;
      uVar3 = (**(code **)(*local_20 + 0x90))();
      uStack_5c = (double)CONCAT44(0x6986da,(undefined4)uStack_5c);
      FUN_005ecadc(uVar3,local_c,&local_84);
      uStack_5c = (double)CONCAT44(0x6986e7,(undefined4)uStack_5c);
      uVar3 = (**(code **)(*local_84 + 0x34))(local_84,&DAT_00698c44);
      uStack_5c = (double)CONCAT44(0x6986f3,(undefined4)uStack_5c);
      local_28 = FUN_00698d4c(param_1,uVar3);
      fVar9 = in_ST0;
      if (local_28 != 0) {
        uStack_5c = (double)CONCAT44(0x69870b,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x698719,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_88);
        uStack_5c = (double)CONCAT44(0x698729,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_88 + 0x34))(local_88,u_goldprice_00698c50);
        *(undefined4 *)(local_28 + 0x18) = uVar3;
        uStack_5c = (double)CONCAT44(0x69873a,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x698748,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_8c);
        uStack_5c = (double)CONCAT44(0x698758,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_8c + 0x34))(local_8c,u_price_00698c68);
        *(undefined4 *)(local_28 + 0x14) = uVar3;
        uStack_5c = (double)CONCAT44(0x698769,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x698777,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_90);
        uStack_5c = (double)CONCAT44(0x698787,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_90 + 0x34))(local_90,u_productprice_00698c78);
        *(undefined4 *)(local_28 + 0x1c) = uVar3;
        uStack_5c = (double)CONCAT44(0x698798,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x6987a6,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_94);
        uStack_5c = (double)CONCAT44(0x6987b6,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_94 + 0x34))(local_94,u_byproductprice_00698c98);
        *(undefined4 *)(local_28 + 0x20) = uVar3;
        uStack_5c = (double)CONCAT44(0x6987c7,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x6987d5,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_98);
        uStack_5c = (double)CONCAT44(0x6987e5,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_98 + 0x34))(local_98,u_harvestpExp_00698cbc);
        *(undefined4 *)(local_28 + 0x24) = uVar3;
        uStack_5c = (double)CONCAT44(0x6987f6,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x698804,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_9c);
        uStack_5c = (double)CONCAT44(0x698814,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_9c + 0x34))(local_9c,u_harvestbExp_00698cd8);
        *(undefined4 *)(local_28 + 0x28) = uVar3;
        uStack_5c = (double)CONCAT44(0x698825,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x698833,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_a0);
        uStack_5c = (double)CONCAT44(0x698843,(undefined4)uStack_5c);
        uVar3 = (**(code **)(*local_a0 + 0x34))(local_a0,u_output_00698cf4);
        *(undefined4 *)(local_28 + 0x44) = uVar3;
        uStack_5c = (double)CONCAT44(0x698853,(undefined4)uStack_5c);
        fVar9 = in_ST1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        uStack_5c = (double)in_ST0;
        uStack_60 = 0x698864;
        in_ST7 = in_ST6;
        uVar6 = FUN_006cc9f0(PTR_DAT_006cc700);
        iVar8 = (int)*(uint *)(local_28 + 0x68) >> 0x1f;
        if (iVar8 == extraout_EDX) {
          if (uVar6 <= *(uint *)(local_28 + 0x68)) goto LAB_0069888d;
LAB_00698880:
          if (*(int *)(local_28 + 0x68) == 0) goto LAB_0069888d;
          uVar1 = 0;
        }
        else {
          if (iVar8 < extraout_EDX) goto LAB_00698880;
LAB_0069888d:
          uVar1 = 1;
        }
        *(undefined1 *)(local_28 + 0x49) = uVar1;
        uStack_5c = (double)CONCAT44(0x6988a0,uVar6);
        uVar3 = (**(code **)(*local_20 + 0x90))();
        uStack_5c = (double)CONCAT44(0x6988ae,(undefined4)uStack_5c);
        FUN_005ecadc(uVar3,local_c,&local_a4);
        uStack_5c = (double)CONCAT44(0x6988be,(undefined4)uStack_5c);
        iVar8 = (**(code **)(*local_a4 + 0x34))(local_a4,u_isvip_00698d08);
        if ((extraout_EDX_00 == 0) && (iVar8 == 1)) {
          *(undefined1 *)(local_28 + 0x4a) = 1;
        }
      }
      *in_FS_OFFSET = iStack_54;
      local_c = local_c + 1;
      local_2c = local_2c + -1;
      in_ST0 = fVar9;
    } while (local_2c != (undefined1 *)0x0);
  }
  puStack_50 = (undefined1 *)0x6988f5;
  puStack_4c = local_64 + 0x60;
  FUN_00697efc();
  puStack_4c = (undefined1 *)0x698901;
  puVar7 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 4));
  puVar5 = puStack_40;
  if (-1 < (int)(puVar7 + -1)) {
    local_c = 0;
    local_2c = puVar7;
    do {
      if ((*(char *)(*(int *)(param_1 + 4) + 0x88 + local_c * 0x90) == '\0') &&
         (*(char *)(*(int *)(param_1 + 4) + 0x49 + local_c * 0x90) != '\0')) {
        puStack_50 = &LAB_00698a0a;
        iStack_54 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_54;
        *(double *)(*(int *)(param_1 + 4) + 0x58 + local_c * 0x90) =
             (double)((float)((*(int *)(*(int *)(param_1 + 4) + 0x44 + local_c * 0x90) *
                               *(int *)(*(int *)(param_1 + 4) + 0x20 + local_c * 0x90) *
                               *(int *)(*(int *)(param_1 + 4) + 0x40 + local_c * 0x90) +
                              *(int *)(*(int *)(param_1 + 4) + 0x1c + local_c * 0x90)) -
                             *(int *)(*(int *)(param_1 + 4) + 0x14 + local_c * 0x90)) /
                     ((float)*(int *)(*(int *)(param_1 + 4) + 0x34 + local_c * 0x90) / _DAT_00698d14
                     ));
        *(double *)(*(int *)(param_1 + 4) + 0x60 + local_c * 0x90) =
             (double)((float)((*(int *)(*(int *)(param_1 + 4) + 0x28 + local_c * 0x90) + 5) *
                              *(int *)(*(int *)(param_1 + 4) + 0x40 + local_c * 0x90) +
                             *(int *)(*(int *)(param_1 + 4) + 0x24 + local_c * 0x90)) /
                     ((float)*(int *)(*(int *)(param_1 + 4) + 0x34 + local_c * 0x90) / _DAT_00698d14
                     ));
        *in_FS_OFFSET = iStack_54;
        puStack_4c = local_64 + 0x60;
      }
      local_c = local_c + 1;
      local_2c = local_2c + -1;
    } while (local_2c != (undefined1 *)0x0);
  }
  *in_FS_OFFSET = (int)puStack_48;
  puStack_40 = &LAB_00698a3d;
  puStack_44 = (undefined1 *)0x698a35;
  FUN_004043ac(piVar2,puStack_48,puVar5);
  return;
}

