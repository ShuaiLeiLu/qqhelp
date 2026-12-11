// rea decompile_all
// name: FUN_0069a0c4
// address: 0x69a0c4
// body: available
// range: 0x69a0c4-0x69a81f inclusive
// range: 0x69a82a-0x69a8b5 inclusive
// range: 0x69a8c0-0x69ac95 inclusive
// range: 0x69adeb-0x69aec6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69a116 (push 0x69aec7 followed by fs-segment stack chaining); handler 0x69aec7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69a12e (push 0x69aced followed by fs-segment stack chaining); handler 0x69aced lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69a187 (push 0x69acd9 followed by fs-segment stack chaining); handler 0x69acd9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69a1d8 (push 0x69ac96 followed by fs-segment stack chaining); handler 0x69ac96 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69a212 (push 0x69a820 followed by fs-segment stack chaining); handler 0x69a820 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69a835 (push 0x69a8b6 followed by fs-segment stack chaining); handler 0x69a8b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0069a520) */
/* WARNING: Removing unreachable block (ram,0x0069aac1) */

void FUN_0069a0c4(int param_1,undefined1 param_2,undefined4 param_3,int *param_4,char param_5)

{
  uint uVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  DWORD DVar5;
  DWORD DVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  HWND pHVar10;
  int iVar11;
  undefined1 *extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined1 **ppuVar12;
  int unaff_ESI;
  undefined4 *puVar13;
  int *unaff_EDI;
  undefined8 *puVar14;
  int *in_FS_OFFSET;
  bool bVar15;
  undefined1 uVar16;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar17;
  undefined1 local_1c0 [24];
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined1 *local_16c;
  undefined4 local_168;
  undefined1 *local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  int local_150;
  undefined4 local_14c;
  undefined1 *local_148;
  undefined4 local_144;
  int local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined1 local_134 [5];
  undefined1 local_12f;
  undefined1 local_12e;
  undefined1 local_128 [16];
  undefined1 local_118 [136];
  undefined4 uStackY_90;
  undefined1 *puStackY_8c;
  undefined *puStackY_88;
  undefined1 *puStackY_84;
  undefined *puStackY_80;
  undefined8 uStackY_7c;
  undefined8 local_74;
  int local_6c;
  undefined1 *local_68;
  undefined4 uStackY_64;
  UINT UVar18;
  WPARAM WVar19;
  undefined1 *puVar20;
  LPARAM LVar21;
  undefined *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  int iStack_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  int local_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar11 = 0x37;
  do {
    uStack_c = 0;
    iVar11 = iVar11 + -1;
  } while (iVar11 != 0);
  LOCK();
  UNLOCK();
  puVar13 = (undefined4 *)0x0;
  puVar14 = &local_74;
  for (iVar11 = 0xe; iVar11 != 0; iVar11 = iVar11 + -1) {
    *(undefined4 *)puVar14 = *puVar13;
    puVar13 = puVar13 + 1;
    puVar14 = (undefined8 *)((int)puVar14 + 4);
  }
  uStack_c = CONCAT13(param_2,(undefined3)uStack_c);
  local_20 = (undefined1 *)0x69a0fa;
  local_8 = param_1;
  FUN_0040604c(&local_74,PTR_DAT_006cc510);
  local_20 = (undefined1 *)0x69a10b;
  FUN_00405e38(local_134,PTR_DAT_0040c508);
  local_24 = &LAB_0069aec7;
  *in_FS_OFFSET = (int)&local_28;
  local_28 = 0;
  local_3c = (undefined1 *)0x0;
  local_30 = &LAB_0069aced;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puVar20 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_5 == '\0') {
    while( true ) {
      local_20 = puVar2;
      puStack_2c = puVar20;
      local_38 = (undefined1 *)0x69a178;
      cVar3 = FUN_004ae1f4(*(undefined4 *)PTR_DAT_00786958);
      if (cVar3 != '\0') break;
      local_3c = (undefined1 *)((int)local_3c + 1);
      if (0x3b < (int)local_3c) {
        local_38 = (undefined1 *)0x69a153;
        FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_0069aee4,0);
        break;
      }
      local_38 = (undefined1 *)0x69a16c;
      FUN_006ccbd0(PTR_DAT_006cc700,100);
      puVar20 = puStack_2c;
      puVar2 = local_20;
    }
  }
  local_3c = &LAB_0069acd9;
  iStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_40;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_0078d9f8 == 0) {
    puStack_44 = (undefined1 *)0x69a198;
    local_38 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc();
    *in_FS_OFFSET = local_34;
LAB_0069adeb:
    puVar20 = local_24;
    *in_FS_OFFSET = (int)puStack_2c;
    local_24 = &LAB_0069aed1;
    local_28 = 0x69ae08;
    FUN_00405300(local_1c0,7,puVar20);
    local_28 = 0x69ae18;
    FUN_00405a00(&local_1a4,9);
    local_28 = 0x69ae23;
    FUN_004052dc(&local_180);
    local_28 = 0x69ae33;
    FUN_00405a00(&local_17c,2);
    local_28 = 0x69ae3e;
    FUN_004052dc(&local_174);
    local_28 = 0x69ae49;
    FUN_004059e8(&local_170);
    local_28 = 0x69ae59;
    FUN_00405300(&local_16c,4);
    local_28 = 0x69ae64;
    FUN_004059e8(&local_15c);
    local_28 = 0x69ae74;
    FUN_00405300(&local_158,8);
    local_28 = 0x69ae7f;
    FUN_004059e8(&local_138);
    local_28 = 0x69ae90;
    FUN_00405f08(local_134,PTR_DAT_0040c508);
    local_28 = 0x69ae9e;
    FUN_00405f08(&local_74,PTR_DAT_006cc510);
    local_28 = 0x69aea6;
    FUN_004052dc(&local_38);
    local_28 = 0x69aeae;
    FUN_004052dc(&local_24);
    local_28 = 0x69aeb6;
    FUN_00407300(local_118 + 0xfc);
    local_28 = 0x69aebe;
    FUN_004052dc(local_118 + 0x100);
    local_28 = 0x69aec6;
    FUN_004052dc(&local_10);
    return;
  }
  while (*PTR_DAT_007866d4 != '\0') {
    puStack_44 = (undefined1 *)0x69a1b4;
    FUN_006ccbd0(PTR_DAT_006cc700,500);
  }
  puStack_44 = (undefined1 *)0x69a1ca;
  uVar4 = FUN_0040437c(PTR_PTR_00426744,1);
  puStack_48 = &LAB_0069ac96;
  puStack_4c = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = FUN_006a5a8c(DAT_0078d9f8);
  FUN_006dd1fc(PTR_DAT_006cc7a8,uStack_c >> 0x18,&local_74);
  local_20 = (undefined1 *)0x0;
LAB_0069a207:
  iVar11 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)(local_118 + 0xbc);
  local_20 = local_20 + 1;
  puVar20 = (undefined1 *)((int)register0x00000010 + -4);
  if (1 < (int)local_20) {
    puVar20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_006ccbd0(PTR_DAT_006cc700,1000);
  }
  uStackY_64 = (code *)0x69a241;
  FUN_006e0d04(PTR_DAT_006cc7a8,local_118 + 0x104,uStack_c >> 0x18);
  uStackY_64 = (code *)0x69a246;
  DVar5 = GetTickCount();
  uStackY_64 = *(code **)PTR_DAT_00786b0c;
  local_68 = local_118 + 0x100;
  local_6c = 0x69a264;
  FUN_006cd3e4(PTR_DAT_006cc700,local_10,uVar4);
  local_6c = 0x69a269;
  DVar6 = GetTickCount();
  uVar7 = DVar6 - DVar5;
  if (uStack_c._3_1_ == '\0') {
    local_6c = 0x69a285;
    FUN_00405b74(&local_138,unaff_ESI);
    local_6c = 0x69a293;
    FUN_005e5b04(local_138,local_118 + 0xfc);
    local_6c = 0x69a2a0;
    local_34 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_serverTime_time_0069aef8);
    local_30 = extraout_EDX;
    if (extraout_EDX == (undefined1 *)0x0 && local_34 == 0) {
      local_6c = 0x69a2fe;
      FUN_004052dc(&local_38);
    }
    else {
      local_74 = (double)CONCAT44(local_34,0x69a2c2);
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(DAT_0078d9f8 + 0xd0) = (double)in_ST0;
      local_6c = *(undefined4 *)(DAT_0078d9f8 + 0xd4);
      local_74 = (double)CONCAT44(*(undefined4 *)(DAT_0078d9f8 + 0xd0),0x69a2e7);
      fVar17 = in_ST7;
      FUN_00410c3c(&local_38);
      local_6c = 0x69a2f4;
      FUN_006e4e18(PTR_DAT_006cc7a8,local_34);
      in_ST0 = in_ST1;
      in_ST1 = in_ST2;
      in_ST2 = in_ST3;
      in_ST3 = in_ST4;
      in_ST4 = in_ST5;
      in_ST5 = in_ST6;
      in_ST6 = in_ST7;
      in_ST7 = fVar17;
    }
  }
  if (*(int *)PTR_DAT_00786c44 == 0) {
    *(uint *)PTR_DAT_00786c44 = uVar7;
  }
  else {
    local_74 = (double)CONCAT44(uVar7,(undefined4)local_74);
    uVar1 = *(int *)PTR_DAT_00786c44 * 2;
    if ((int)uVar1 < 0) {
      if (0 < (int)uVar1 >> 0x1f) goto LAB_0069a334;
    }
    else if (uVar7 < uVar1) {
LAB_0069a334:
      local_6c = 0;
      uVar1 = *(uint *)PTR_DAT_00786c44;
      uStackY_7c = (double)CONCAT44(uVar1,(undefined4)uStackY_7c);
      local_74 = 4.24741204434481e-314;
      uVar8 = FUN_00406420(uVar7 + uVar1,((int)uVar1 >> 0x1f) + (uint)CARRY4(uVar7,uVar1));
      *(undefined4 *)PTR_DAT_00786c44 = uVar8;
    }
  }
  if (local_28 == 0) {
    local_6c = 0x69a403;
    FUN_006dd1c0(PTR_DAT_006cc6a4,uStack_c._3_1_,&local_150);
    local_6c = local_150;
    local_74 = 1.1429795901497783e-306;
    uStackY_7c = (double)CONCAT44(uVar7,0x69a41f);
    FUN_0040d194(&local_154);
    local_74 = (double)CONCAT44(local_74._4_4_,local_154);
    uStackY_7c = 1.1429877397082001e-306;
    FUN_0040d0a8(*(undefined4 *)PTR_DAT_00786c44,&local_158);
    uStackY_7c = (double)CONCAT44(uStackY_7c._4_4_,local_158);
    puStackY_80 = &DAT_0069af38;
    puStackY_84 = local_38;
    puStackY_88 = (undefined *)0x69a45a;
    FUN_0040565c(&local_14c,7);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_14c,0);
  }
  else {
    local_6c = 0x69a37a;
    FUN_006dd1c0(PTR_DAT_006cc6a4,uStack_c._3_1_,&local_140);
    local_6c = local_140;
    local_74 = (double)CONCAT44(&DAT_0069af20,*(undefined4 *)(local_28 + 0x18));
    uStackY_7c = 1.1429795901497783e-306;
    puStackY_84 = (undefined1 *)0x69a3a1;
    puStackY_80 = (undefined *)uVar7;
    FUN_0040d194(&local_144);
    uStackY_7c = (double)CONCAT44(uStackY_7c._4_4_,local_144);
    puStackY_80 = &DAT_0069af2c;
    puStackY_84 = (undefined1 *)0x69a3be;
    FUN_0040d0a8(*(undefined4 *)PTR_DAT_00786c44,&local_148);
    puStackY_84 = local_148;
    puStackY_88 = &DAT_0069af38;
    puStackY_8c = local_38;
    uStackY_90 = 0x69a3dc;
    FUN_0040565c(&local_13c,9);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_13c,0);
  }
  if (unaff_ESI != 0) {
    DVar5 = GetTickCount();
    *(DWORD *)PTR_DAT_0078752c = DVar5;
    FUN_00405b74(&local_15c,unaff_ESI);
    FUN_005e5b04(local_15c,local_118 + 0xfc);
    if (unaff_EDI == (int *)0x0) {
      *in_FS_OFFSET = iVar11;
      goto LAB_0069a8c0;
    }
    if (*(char *)(DAT_0078d9f8 + 0x12a) == '\0') {
      (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_ecode_0069af40);
      if ((extraout_EDX_00 != 0) && (extraout_EDX_00 < 0)) {
        uStackY_64 = (code *)&DAT_0069af38;
        local_68 = (undefined1 *)0x69a53a;
        FUN_0042a4a4(uVar4,&local_16c);
        local_68 = local_16c;
        local_6c = 0x69a550;
        FUN_0040565c(&local_168,3);
        FUN_006e23a0(PTR_DAT_006cc7a8,local_168,0);
      }
    }
    else {
      uStackY_64 = (code *)&DAT_0069af38;
      local_68 = (undefined1 *)0x69a4df;
      FUN_0042a4a4(uVar4,&local_164);
      local_68 = local_164;
      local_6c = 0x69a4f5;
      FUN_0040565c(&local_160,3);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_160,0);
    }
    if (((byte)(uStack_c._3_1_ - 0x16) < 6) || (uStack_c._3_1_ == '\'')) {
      bVar15 = true;
    }
    else {
      bVar15 = false;
    }
    if (!bVar15) {
      iVar9 = FUN_004058e0(&LAB_0069af54,unaff_ESI);
      if ((iVar9 < 1) && (iVar9 = FUN_004058e0(&DAT_0069af6c,unaff_ESI), iVar9 < 1)) {
        *(undefined4 *)PTR_DAT_00787588 = 0;
      }
      else {
        if (2 < *(int *)PTR_DAT_00787588) {
          if (*(int *)PTR_DAT_00787588 == 3) {
            FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_0069af8c,0xff);
            FUN_00770328(*(undefined4 *)PTR_DAT_00786710);
            uStackY_64 = (code *)&LAB_007702e8;
            local_68 = (undefined1 *)0x0;
            local_6c = 0;
            local_74 = (double)CONCAT44(0x69a5f6,(undefined4)local_74);
            FUN_00582888(180000,0,0);
          }
          *(int *)PTR_DAT_00787588 = *(int *)PTR_DAT_00787588 + 1;
          *in_FS_OFFSET = iVar11;
          FUN_00404cfc(0,iVar11,puVar20);
          puStack_48 = (undefined1 *)0x69a60f;
          FUN_00404cfc();
          *in_FS_OFFSET = (int)local_38;
          goto LAB_0069adeb;
        }
        *(int *)PTR_DAT_00787588 = *(int *)PTR_DAT_00787588 + 1;
      }
    }
    iVar9 = FUN_004058e0(&DAT_0069afd4,unaff_ESI);
    if (0 < iVar9) {
      FUN_006e23a0(PTR_DAT_006cc7a8,unaff_ESI,0);
    }
    if ((((uStack_c._3_1_ == '\0') && (*(undefined1 **)(DAT_0078d9f8 + 0x24) == local_68)) &&
        (*(int *)(DAT_0078d9f8 + 0x20) == local_6c)) &&
       (iVar9 = FUN_004058e0(&DAT_0069afd4,unaff_ESI), 0 < iVar9)) {
      uStackY_64 = (code *)&local_24;
      local_68 = (undefined1 *)0x69a6a2;
      FUN_00582b5c(unaff_ESI,&DAT_0069b034,&LAB_0069b01c);
      if (local_24 != (undefined1 *)0x0) {
        local_68 = (undefined1 *)0x69a6bc;
        FUN_00405374(local_128,s_yyyy_mm_dd_0069b044);
        local_12f = 0x2d;
        local_68 = (undefined1 *)0x69a6d3;
        FUN_00405374(local_118,s_HH_MM_SS_0069b058);
        local_12e = 0x3a;
        local_68 = (undefined1 *)0x69a6ed;
        (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_direction_0069b068,&local_170);
        bVar15 = true;
        local_68 = (undefined1 *)0x69a6fa;
        FUN_00405cb0(local_170);
        if (bVar15) {
          local_68 = (undefined1 *)0x69a70f;
          (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_errorContent_0069b080,&local_178);
          FUN_00405564(&local_174,local_178);
          FUN_006e23a0(PTR_DAT_006cc7a8,local_174,0xff);
        }
        else {
          local_68 = (undefined1 *)0x69a74a;
          (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_direction_0069b068,&local_17c);
          bVar15 = true;
          FUN_00405cb0(local_17c);
          if (bVar15) {
            (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_direction_0069b068,&local_184);
            FUN_00405564(&local_180,local_184);
            FUN_006e23a0(PTR_DAT_006cc7a8,local_180,0xff);
          }
          else {
            FUN_006e23a0(PTR_DAT_006cc7a8,unaff_ESI,0xff);
          }
        }
        FUN_00766628(*(undefined4 *)PTR_DAT_00786710);
        uStackY_64 = FUN_00766628;
        local_68 = (undefined1 *)0x0;
        local_6c = 0;
        local_74 = (double)CONCAT44(0x69a7cd,(undefined4)local_74);
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        local_74 = (double)in_ST0;
        uStackY_7c = (double)CONCAT44(0x69a7e2,(undefined4)uStackY_7c);
        FUN_00411b34(local_24,local_134);
        uStackY_7c = (double)in_ST1;
        puStackY_80 = (undefined *)0x69a7ee;
        uVar4 = FUN_004ad598();
        local_74 = (double)CONCAT44(0x69a7f7,(undefined4)local_74);
        FUN_00582888(uVar4,0,0);
        *in_FS_OFFSET = iVar11;
        FUN_00404cfc(0,iVar11,puVar20);
        puStack_48 = (undefined1 *)0x69a809;
        FUN_00404cfc();
        *in_FS_OFFSET = (int)local_38;
        goto LAB_0069adeb;
      }
    }
    *in_FS_OFFSET = iVar11;
    iVar11 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)(local_118 + 0xbc);
    *PTR_DAT_00786b80 = uStack_c._3_1_;
    if (uStack_c._3_1_ == '\0') {
      ppuVar12 = (undefined1 **)0x1388;
    }
    else if (*PTR_DAT_00786b80 == uStack_c._3_1_) {
      ppuVar12 = (undefined1 **)0x1388;
    }
    else {
      iVar9 = FUN_00403acc(5000,uStack_c._3_1_,puVar20);
      ppuVar12 = (undefined1 **)(iVar9 + 5000);
    }
    do {
      DVar5 = GetTickCount();
      uStackY_64 = (code *)(DVar5 - *(int *)PTR_DAT_0078752c);
      if ((int)ppuVar12 < 0) {
        if ((int)ppuVar12 >> 0x1f < 1) goto LAB_0069a8ac;
      }
      else if (ppuVar12 <= uStackY_64) goto LAB_0069a8ac;
      FUN_006ccbd0(PTR_DAT_006cc700,100);
    } while( true );
  }
  *in_FS_OFFSET = iVar11;
LAB_0069a8c0:
  uVar16 = unaff_EDI == (int *)0x0;
  if (!(bool)uVar16) {
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_errorType_0069b0a0,&local_188);
    FUN_00405cb0(local_188,u_timeOut_0069b0b8);
    if (!(bool)uVar16) {
      iVar11 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_ecode_0069af40);
      uVar16 = extraout_EDX_01 == -1;
      if ((!(bool)uVar16) || (uVar16 = iVar11 == -10000, !(bool)uVar16)) goto LAB_0069a90e;
    }
  }
  uVar16 = local_20 == (undefined1 *)0x3;
  if (3 < (int)local_20) goto LAB_0069a90e;
  goto LAB_0069a207;
LAB_0069a8ac:
  *in_FS_OFFSET = iVar11;
  goto LAB_0069a8c0;
LAB_0069a90e:
  (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_errorContent_0069b080,&local_18c);
  FUN_00405cb0(local_18c,&DAT_0069b0cc);
  if ((bool)uVar16) {
    if (*(int *)PTR_DAT_00787008 < 5) {
      FUN_006dd1fc(PTR_DAT_006cc7a8,uStack_c >> 0x18,&local_74);
      FUN_006e0d04(PTR_DAT_006cc7a8,local_118 + 0x104,uStack_c >> 0x18);
      uStackY_64 = (code *)0x69a989;
      FUN_006cd3e4(PTR_DAT_006cc700,local_10,uVar4);
      uStackY_64 = (code *)0x69a98e;
      DVar5 = GetTickCount();
      *(DWORD *)PTR_DAT_0078752c = DVar5;
      uStackY_64 = (code *)0x69a9a4;
      FUN_00405b74(&local_190,unaff_ESI);
      uStackY_64 = (code *)0x69a9b2;
      FUN_005e5b04(local_190,local_118 + 0xfc);
      uVar16 = unaff_EDI == (int *)0x0;
      if (!(bool)uVar16) {
        uStackY_64 = (code *)0x69a9cb;
        (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_errorContent_0069b080,&local_194);
        FUN_00405cb0(local_194,&DAT_0069b0cc);
        if (!(bool)uVar16) {
          *(undefined4 *)PTR_DAT_00787008 = 0;
          goto LAB_0069ab68;
        }
      }
      *(int *)PTR_DAT_00787008 = *(int *)PTR_DAT_00787008 + 1;
    }
    else {
      do {
        do {
          *PTR_DAT_007866d4 = 1;
          FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_0069b0e0,0xff);
          while (*PTR_DAT_007866d4 != '\0') {
            FUN_006ccbd0(PTR_DAT_006cc700,200);
          }
          FUN_006ccbd0(PTR_DAT_006cc700,500);
          FUN_006dd1fc(PTR_DAT_006cc7a8,uStack_c >> 0x18,&local_74);
          FUN_006e0d04(PTR_DAT_006cc7a8,local_118 + 0x104,uStack_c >> 0x18);
          uStackY_64 = (code *)0x69aa81;
          FUN_006cd3e4(PTR_DAT_006cc700,local_10,uVar4);
          uStackY_64 = (code *)0x69aa86;
          DVar5 = GetTickCount();
          *(DWORD *)PTR_DAT_0078752c = DVar5;
          uStackY_64 = (code *)0x69aa9c;
          FUN_00405b74(&local_198,unaff_ESI);
          uStackY_64 = (code *)0x69aaaa;
          FUN_005e5b04(local_198,local_118 + 0xfc);
          uStackY_64 = (code *)0x69aab7;
          (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_ecode_0069af40);
          if ((extraout_EDX_02 != 0) && (extraout_EDX_02 < 0)) {
            FUN_006e23a0(PTR_DAT_006cc7a8,unaff_ESI,0);
          }
          uVar16 = unaff_EDI == (int *)0x0;
        } while ((bool)uVar16);
        (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_errorContent_0069b080,&local_19c);
        FUN_00405cb0(local_19c,&DAT_0069b0cc);
      } while ((bool)uVar16);
      (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_errorContent_0069b080,&local_1a0);
      FUN_00405cb0(local_1a0,&DAT_0069b0cc);
      if ((bool)uVar16) {
        *(undefined4 *)PTR_DAT_00787008 = 0;
        FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_0069b118,0xff0000);
      }
      else {
        *(undefined4 *)PTR_DAT_00787008 = 0;
        FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_0069b100,0xff0000);
      }
    }
  }
LAB_0069ab68:
  FUN_00405330(param_4,unaff_ESI);
  if (*param_4 == 0) goto LAB_0069ac03;
  uVar7 = (uint)uStack_c._3_1_;
  if (uVar7 == 0x45 || uStack_c._3_1_ < 0x45) {
    if (uVar7 == 0x45) {
LAB_0069abb3:
      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_FreshExp_0069b12c);
      if (cVar3 != '\0') {
        LVar21 = 2;
        WVar19 = 0;
        UVar18 = 0x7eb;
        pHVar10 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
        uStackY_64 = (code *)0x69abe6;
        PostMessageA(pHVar10,UVar18,WVar19,LVar21);
      }
      goto LAB_0069ac03;
    }
    if ((((uVar7 == 8) || (uVar7 - 0x31 < 2)) || (uVar7 == 0x38)) || (uVar7 == 0x42))
    goto LAB_0069ac03;
  }
  else {
    if ((uVar7 == 0x46) || (uVar7 == 0x4b)) goto LAB_0069ac03;
    if (uVar7 == 0x5c) goto LAB_0069abb3;
  }
  LVar21 = 2;
  WVar19 = 0;
  UVar18 = 0x7eb;
  pHVar10 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  uStackY_64 = (code *)0x69ac03;
  PostMessageA(pHVar10,UVar18,WVar19,LVar21);
LAB_0069ac03:
  puVar20 = puStack_48;
  *in_FS_OFFSET = (int)&local_10;
  puStack_48 = &LAB_0069aca0;
  puStack_4c = (undefined *)0x69ac18;
  FUN_004043ac(uVar4,&local_10,puVar20);
  puStack_4c = (undefined *)0x69ac2b;
  (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_direction_0069b068,&local_1a4);
  puStack_4c = (undefined *)0x69ac3b;
  iVar11 = FUN_00405d80(&DAT_0069b154,local_1a4);
  if (0 < iVar11) {
    puStack_4c = (undefined *)0x69ac4c;
    iVar11 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_code_0069b164);
    if ((extraout_EDX_03 == 0) && (iVar11 == 0)) {
      puStack_4c = &DAT_0069b178;
      FUN_0040565c(&local_1a8,3);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_1a8,0xff);
      *(undefined1 *)(local_8 + 0xaf) = 1;
    }
  }
  return;
}

