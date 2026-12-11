// rea decompile_all
// name: FUN_006ebda4
// address: 0x6ebda4
// body: available
// range: 0x6ebda4-0x6ec6ed inclusive
// range: 0x6ec6f8-0x6ec806 inclusive
// range: 0x6ec811-0x6ec8a1 inclusive
// range: 0x6ec8ac-0x6ecbe8 inclusive
// range: 0x6ecc35-0x6ece31 inclusive
// range: 0x6ecf89-0x6ed0b9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ebdfe (push 0x6ed0ba followed by fs-segment stack chaining); handler 0x6ed0ba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ebe16 (push 0x6ece91 followed by fs-segment stack chaining); handler 0x6ece91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ebe6f (push 0x6ece7d followed by fs-segment stack chaining); handler 0x6ece7d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ebec0 (push 0x6ece32 followed by fs-segment stack chaining); handler 0x6ece32 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ebefe (push 0x6ec6ee followed by fs-segment stack chaining); handler 0x6ec6ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ec703 (push 0x6ec807 followed by fs-segment stack chaining); handler 0x6ec807 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ec81c (push 0x6ec8a2 followed by fs-segment stack chaining); handler 0x6ec8a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006ecb03) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006ebda4(int param_1,undefined2 param_2,undefined4 param_3,int *param_4,char param_5)

{
  uint uVar1;
  char cVar2;
  ushort uVar3;
  DWORD DVar4;
  DWORD DVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  HWND pHVar11;
  int iVar12;
  int extraout_ECX;
  undefined2 uVar13;
  undefined2 extraout_var;
  int extraout_ECX_00;
  int extraout_ECX_01;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined2 extraout_var_02;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int unaff_EBX;
  undefined *puVar14;
  int *unaff_ESI;
  undefined4 *puVar15;
  undefined **ppuVar16;
  int *in_FS_OFFSET;
  undefined1 uVar17;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar18;
  undefined1 local_1f4 [24];
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined1 local_19c [4];
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined *local_18c;
  undefined4 local_188;
  undefined4 local_184;
  int *local_180;
  int *local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  int local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined1 local_14c [5];
  undefined1 local_147;
  undefined1 local_146;
  undefined1 local_140 [16];
  undefined1 local_130 [156];
  undefined4 uStackY_94;
  int iStackY_90;
  undefined *local_8c;
  int iStackY_88;
  undefined *local_84;
  undefined4 local_80;
  undefined8 uStackY_7c;
  undefined8 uStackY_74;
  int *local_6c;
  undefined4 uStackY_68;
  UINT UVar19;
  undefined1 *puVar20;
  WPARAM WVar21;
  LPARAM LVar22;
  undefined4 uStack_54;
  undefined *puStack_50;
  undefined1 *puStack_4c;
  int iStack_48;
  int iStack_44;
  undefined1 *puStack_40;
  int iStack_3c;
  int local_38;
  undefined1 *local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  undefined4 local_14;
  int local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar12 = 0x3d;
  do {
    uStack_c = 0;
    iVar12 = iVar12 + -1;
  } while (iVar12 != 0);
  LOCK();
  UNLOCK();
  local_14 = 0;
  puVar15 = (undefined4 *)0x0;
  ppuVar16 = &local_8c;
  for (iVar12 = 0x14; iVar12 != 0; iVar12 = iVar12 + -1) {
    *ppuVar16 = (undefined *)*puVar15;
    puVar15 = puVar15 + 1;
    ppuVar16 = ppuVar16 + 1;
  }
  uStack_c = CONCAT22(param_2,(undefined2)uStack_c);
  local_24 = (undefined1 *)0x6ebde2;
  local_8 = param_1;
  FUN_0040604c(&local_8c,PTR_DAT_006cc4e0);
  local_24 = (undefined1 *)0x6ebdf3;
  FUN_00405e38(local_14c,PTR_DAT_0040c508);
  *in_FS_OFFSET = (int)&local_2c;
  local_28 = 0;
  local_2c = 0;
  local_34 = &LAB_006ece91;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_38;
  local_30 = (int)register0x00000010 + -4;
  iVar12 = (int)register0x00000010 + -4;
  local_24 = (undefined1 *)((int)register0x00000010 + -4);
  iVar7 = (int)register0x00000010 + -4;
  if (param_5 == '\0') {
    while( true ) {
      local_24 = (undefined1 *)iVar7;
      local_30 = iVar12;
      iStack_3c = 0x6ebe60;
      cVar2 = FUN_004ae1f4(*(undefined4 *)PTR_DAT_00786bd4);
      if (cVar2 != '\0') break;
      local_2c = local_2c + 1;
      if (0x3b < local_2c) {
        iStack_3c = 0x6ebe3b;
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed0d8,0);
        break;
      }
      iStack_3c = 0x6ebe54;
      FUN_006ccbd0(PTR_DAT_006cc700,100);
      iVar12 = local_30;
      iVar7 = (int)local_24;
    }
  }
  puStack_40 = &LAB_006ece7d;
  iStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_44;
  iStack_3c = (int)register0x00000010 + -4;
  if (DAT_0078dc08 == 0) {
    iStack_48 = 0x6ebe80;
    iStack_3c = (int)register0x00000010 + -4;
    FUN_00404cfc();
    *in_FS_OFFSET = local_38;
LAB_006ecf89:
    iVar12 = (int)local_24;
    *in_FS_OFFSET = local_2c;
    local_24 = &LAB_006ed0c4;
    local_28 = 0x6ecfa6;
    FUN_00405300(local_1f4,7,iVar12);
    local_28 = 0x6ecfb6;
    FUN_00405a00(&local_1d8,7);
    local_28 = 0x6ecfc1;
    FUN_004052dc(&local_1bc);
    local_28 = 0x6ecfcc;
    FUN_004059e8(&local_1b8);
    local_28 = 0x6ecfd7;
    FUN_004052dc(&local_1b4);
    local_28 = 0x6ecfe2;
    FUN_004059e8(&local_1b0);
    local_28 = 0x6ecfed;
    FUN_004052dc(&local_1ac);
    local_28 = 0x6ecff8;
    FUN_004059e8(&local_1a8);
    local_28 = 0x6ed008;
    FUN_00405300(&local_1a4,4);
    local_28 = 0x6ed013;
    FUN_004059e8(&local_194);
    local_28 = 0x6ed023;
    FUN_00405300(&local_190,3);
    local_28 = 0x6ed02e;
    FUN_004059e8(&local_184);
    local_28 = 0x6ed039;
    FUN_00407300(&local_180);
    local_28 = 0x6ed049;
    FUN_00405300(&local_17c,2);
    local_28 = 0x6ed054;
    FUN_004059e8(&local_174);
    local_28 = 0x6ed064;
    FUN_00405300(&local_170,8);
    local_28 = 0x6ed06f;
    FUN_004059e8(&local_150);
    local_28 = 0x6ed080;
    FUN_00405f08(local_14c,PTR_DAT_0040c508);
    local_28 = 0x6ed091;
    FUN_00405f08(&local_8c,PTR_DAT_006cc4e0);
    local_28 = 0x6ed099;
    FUN_004052dc(&local_38);
    local_28 = 0x6ed0a1;
    FUN_004052dc(&local_24);
    local_28 = 0x6ed0a9;
    FUN_00407300(local_130 + 0x114);
    local_28 = 0x6ed0b1;
    FUN_004052dc(local_130 + 0x118);
    local_28 = 0x6ed0b9;
    FUN_004052dc(&local_10);
    return;
  }
  while (*PTR_DAT_007866d4 != '\0') {
    iStack_48 = 0x6ebe9c;
    FUN_006ccbd0(PTR_DAT_006cc700,500);
  }
  iStack_48 = 0x6ebeb2;
  local_14 = FUN_0040437c(PTR_PTR_00426744,1);
  puStack_4c = &LAB_006ece32;
  puStack_50 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_50;
  iStack_48 = (int)register0x00000010 + -4;
  local_28 = FUN_006fdd18(DAT_0078dc08);
  uStack_54 = &local_10;
  FUN_006ceeb8(PTR_DAT_006cc754,CONCAT22(extraout_var_01,uStack_c._2_2_),&local_8c);
  iVar12 = 0;
  iVar7 = extraout_ECX;
LAB_006ebef3:
  uVar13 = (undefined2)((uint)iVar7 >> 0x10);
  puVar20 = &LAB_006ec6ee;
  iVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)(local_130 + 0xd0);
  iVar12 = iVar12 + 1;
  iVar7 = (int)register0x00000010 + -4;
  if (1 < iVar12) {
    iVar7 = (int)register0x00000010 + -4;
    FUN_006ccbd0(PTR_DAT_006cc700,1000);
    uVar13 = extraout_var;
  }
  uStackY_68 = (undefined *)0x6ebf31;
  FUN_006cffe8(PTR_DAT_006cc754,&local_14,CONCAT22(uVar13,uStack_c._2_2_));
  uStackY_68 = (undefined *)0x6ebf36;
  DVar4 = GetTickCount();
  uStackY_68 = *(undefined **)PTR_DAT_00786d64;
  local_6c = (int *)(local_130 + 0x118);
  uStackY_74 = (double)CONCAT44(0x6ebf54,(undefined4)uStackY_74);
  FUN_006cd3e4(PTR_DAT_006cc700,local_10,local_14);
  uStackY_74 = (double)CONCAT44(0x6ebf59,(undefined4)uStackY_74);
  DVar5 = GetTickCount();
  uVar6 = DVar5 - DVar4;
  if (uStack_c._2_2_ == 0) {
    uStackY_74 = (double)CONCAT44(0x6ebf76,(undefined4)uStackY_74);
    FUN_00405b74(&local_150,unaff_EBX);
    uStackY_74 = (double)CONCAT44(0x6ebf84,(undefined4)uStackY_74);
    FUN_005e5b04(local_150,local_130 + 0x114);
    uStackY_74 = (double)CONCAT44(0x6ebf91,(undefined4)uStackY_74);
    local_34 = (undefined1 *)(**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_serverTime_time_006ed0ec);
    local_30 = extraout_EDX;
    if (extraout_EDX == 0 && local_34 == (undefined1 *)0x0) {
      uStackY_74 = (double)CONCAT44(0x6ebfef,(undefined4)uStackY_74);
      FUN_004052dc(&local_38);
    }
    else {
      uStackY_74 = (double)CONCAT44(extraout_EDX,local_34);
      uStackY_7c = (double)CONCAT44(0x6ebfb3,(undefined4)uStackY_7c);
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(DAT_0078dc08 + 0x128) = (double)in_ST0;
      uStackY_74 = *(double *)(DAT_0078dc08 + 0x128);
      uStackY_7c = (double)CONCAT44(0x6ebfd8,(undefined4)uStackY_7c);
      fVar18 = in_ST7;
      FUN_00410c3c(&local_38);
      uStackY_74 = (double)CONCAT44(0x6ebfe5,(undefined4)uStackY_74);
      FUN_006d8f10(PTR_DAT_006cc754,local_34);
      in_ST0 = in_ST1;
      in_ST1 = in_ST2;
      in_ST2 = in_ST3;
      in_ST3 = in_ST4;
      in_ST4 = in_ST5;
      in_ST5 = in_ST6;
      in_ST6 = in_ST7;
      in_ST7 = fVar18;
    }
  }
  if (*(int *)PTR_DAT_00786c44 == 0) {
    *(uint *)PTR_DAT_00786c44 = uVar6;
  }
  else {
    uStackY_74 = (double)(ulonglong)uVar6;
    uVar1 = *(int *)PTR_DAT_00786c44 * 2;
    if ((int)uVar1 < 0) {
      if (0 < (int)uVar1 >> 0x1f) goto LAB_006ec025;
    }
    else if (uVar6 < uVar1) {
LAB_006ec025:
      uStackY_74 = 9.88131291682493e-324;
      uVar1 = *(uint *)PTR_DAT_00786c44;
      uStackY_7c = (double)CONCAT44(0x6ec046,uVar1);
      uVar8 = FUN_00406420(uVar6 + uVar1,((int)uVar1 >> 0x1f) + (uint)CARRY4(uVar6,uVar1));
      *(undefined4 *)PTR_DAT_00786c44 = uVar8;
    }
  }
  if (local_28 == 0) {
    uStackY_74 = (double)CONCAT44(0x6ec0f6,(undefined4)uStackY_74);
    FUN_006dd1a8(PTR_DAT_006cc6a4,uStack_c._2_2_,&local_168);
    uStackY_74 = (double)CONCAT44(local_168,&DAT_006ed114);
    uStackY_7c = (double)(ulonglong)uVar6;
    local_80 = 0x6ec112;
    FUN_0040d194(&local_16c);
    uStackY_7c = (double)CONCAT44(local_16c,&DAT_006ed120);
    local_80 = 0x6ec12f;
    FUN_0040d0a8(*(undefined4 *)PTR_DAT_00786c44,&local_170);
    local_80 = local_170;
    local_84 = &DAT_006ed12c;
    iStackY_88 = local_38;
    local_8c = (undefined *)0x6ec14d;
    FUN_0040565c(&local_164,7);
    FUN_006d28f8(PTR_DAT_006cc754,local_164,0);
  }
  else {
    uStackY_74 = (double)CONCAT44(0x6ec06c,(undefined4)uStackY_74);
    FUN_006dd1a8(PTR_DAT_006cc6a4,uStack_c._2_2_,&local_158);
    uStackY_74 = (double)CONCAT44(local_158,&DAT_006ed114);
    uStackY_7c = (double)CONCAT44(*(undefined4 *)(local_28 + 0x18),&DAT_006ed114);
    local_80 = 0;
    iStackY_88 = 0x6ec093;
    local_84 = (undefined *)uVar6;
    FUN_0040d194(&local_15c);
    local_80 = local_15c;
    local_84 = &DAT_006ed120;
    iStackY_88 = 0x6ec0b0;
    FUN_0040d0a8(*(undefined4 *)PTR_DAT_00786c44,&local_160);
    iStackY_88 = local_160;
    local_8c = &DAT_006ed12c;
    iStackY_90 = local_38;
    uStackY_94 = 0x6ec0ce;
    FUN_0040565c(&local_154,9);
    FUN_006d28f8(PTR_DAT_006cc754,local_154,0);
  }
  if (unaff_EBX != 0) {
    DVar4 = GetTickCount();
    *(DWORD *)PTR_DAT_0078774c = DVar4;
    FUN_00405b74(&local_174,unaff_EBX);
    FUN_005e5b04(local_174,local_130 + 0x114);
    if (unaff_ESI == (int *)0x0) {
      *in_FS_OFFSET = iVar10;
      goto LAB_006ec8ac;
    }
    if (*(char *)(DAT_0078dc08 + 0x168) == '\0') {
      (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_ecode_006ed134);
      if ((extraout_EDX_00 == 0) || (-1 < extraout_EDX_00)) {
        iVar7 = (**(code **)(*unaff_ESI + 0x90))();
        uVar17 = iVar7 == 0;
        if (!(bool)uVar17) {
          iVar7 = (**(code **)(*unaff_ESI + 0x90))();
          uVar17 = *(int *)(iVar7 + 8) == 0;
          if (0 < *(int *)(iVar7 + 8)) {
            uVar8 = (**(code **)(*unaff_ESI + 0x90))();
            FUN_005ecadc(uVar8,0,&local_180);
            iVar7 = (**(code **)(*local_180 + 0x34))(local_180,u_ecode_006ed134);
            uVar17 = extraout_EDX_01 == 0;
            if ((bool)uVar17) {
              uVar17 = iVar7 == 0;
            }
            else if (extraout_EDX_01 < 0) goto LAB_006ec295;
          }
        }
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_code_006ed144,&local_184);
        FUN_00405cb0(local_184,&DAT_006ed154);
        if (!(bool)uVar17) goto LAB_006ec2d3;
      }
LAB_006ec295:
      uStackY_68 = (undefined *)0x6ec2ab;
      FUN_0042a4a4(local_14,&local_18c);
      uStackY_68 = local_18c;
      local_6c = (int *)0x6ec2c1;
      FUN_0040565c(&local_188,3);
      FUN_006d28f8(PTR_DAT_006cc754,local_188,0);
    }
    else {
      uStackY_68 = &DAT_006ed12c;
      local_6c = (int *)0x6ec1d2;
      FUN_0042a4a4(local_14,&local_17c);
      local_6c = local_17c;
      uStackY_74 = (double)CONCAT44(0x6ec1e8,(undefined4)uStackY_74);
      FUN_0040565c(&local_178,3);
      FUN_006d28f8(PTR_DAT_006cc754,local_178,0);
    }
LAB_006ec2d3:
    iVar7 = FUN_004058e0(&DAT_006ed160,unaff_EBX);
    if ((((iVar7 < 1) && (iVar7 = FUN_004058e0(&DAT_006ed184,unaff_EBX), iVar7 < 1)) &&
        (iVar7 = FUN_004058e0(&DAT_006ed1a4,unaff_EBX), iVar7 < 1)) &&
       ((iVar7 = FUN_004058e0(&DAT_006ed1c0,unaff_EBX), iVar7 < 1 &&
        (iVar7 = FUN_004058e0(&DAT_006ed1e0,unaff_EBX), iVar7 < 1)))) {
      *(undefined4 *)PTR_DAT_00786440 = 0;
    }
    else {
      if (2 < *(int *)PTR_DAT_00786440) {
        if (*(int *)PTR_DAT_00786440 == 3) {
          FUN_006d28f8(PTR_DAT_006cc754,&DAT_006ed200,0xff);
          FUN_00770348(*(undefined4 *)PTR_DAT_00786710);
          uStackY_68 = (undefined *)0x0;
          local_6c = (int *)0x0;
          uStackY_74 = (double)CONCAT44(0x6ec37f,(undefined4)uStackY_74);
          FUN_00582888(180000,0,0);
        }
        *(int *)PTR_DAT_00786440 = *(int *)PTR_DAT_00786440 + 1;
        *in_FS_OFFSET = (int)puVar20;
        FUN_00404cfc(0,puVar20,uStack_54);
        iStack_48 = 0x6ec398;
        FUN_00404cfc();
        *in_FS_OFFSET = local_38;
        goto LAB_006ecf89;
      }
      *(int *)PTR_DAT_00786440 = *(int *)PTR_DAT_00786440 + 1;
    }
    iVar7 = FUN_004058e0(&DAT_006ed240,unaff_EBX);
    if (0 < iVar7) {
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_direction_006ed284,&local_194);
      FUN_00405564(&local_190,local_194);
      FUN_006d28f8(PTR_DAT_006cc754,local_190,0);
      if (local_28 == 0) {
        FUN_006dd1a8(PTR_DAT_006cc6a4,CONCAT22(extraout_var_02,uStack_c._2_2_),&local_1a0);
        FUN_006d28f8(PTR_DAT_006cc754,local_1a0,0);
      }
      else {
        FUN_006dd1a8(PTR_DAT_006cc6a4,CONCAT22(extraout_var_02,uStack_c._2_2_),local_19c);
        uStackY_68 = *(undefined **)(local_28 + 0x18);
        local_6c = (int *)0x6ec43d;
        FUN_0040565c(&local_198,3);
        FUN_006d28f8(PTR_DAT_006cc754,local_198,0);
      }
    }
    if ((((uStack_c._2_2_ < 5) || (uVar3 = uStack_c._2_2_ - 0x4f, uVar3 < 2)) ||
        ((uVar3 == 3 || (uVar3 == 6)))) &&
       (iVar7 = FUN_004058e0(&DAT_006ed240,unaff_EBX), 0 < iVar7)) {
      uStackY_68 = (undefined *)0x6ec4c7;
      FUN_00582b5c(unaff_EBX,&DAT_006ed2b8,&LAB_006ed2a0);
      if (local_24 != (undefined1 *)0x0) {
        uStackY_68 = (undefined *)0x6ec4e1;
        FUN_00405374(local_140,s_yyyy_mm_dd_006ed2c8);
        local_147 = 0x2d;
        uStackY_68 = (undefined *)0x6ec4f8;
        FUN_00405374(local_130,s_HH_MM_SS_006ed2dc);
        local_146 = 0x3a;
        if (uStack_c._2_2_ == 0) {
          uStackY_68 = (undefined *)0x6ec51d;
          (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_direction_006ed284,&local_1a8);
          FUN_00405564(&local_1a4,local_1a8);
          FUN_006d28f8(PTR_DAT_006cc754,local_1a4,0xff);
          FUN_00765e04(*(undefined4 *)PTR_DAT_00786710);
          uStackY_68 = (undefined *)0x0;
          local_6c = (int *)0x0;
          uStackY_74 = (double)CONCAT44(0x6ec56a,(undefined4)uStackY_74);
          FUN_006cee98(PTR_DAT_006cc754);
          uStackY_74 = (double)in_ST0;
          uStackY_7c = (double)CONCAT44(0x6ec57f,(undefined4)uStackY_7c);
          FUN_00411b34(local_24,local_14c);
          uStackY_7c = (double)in_ST1;
          local_80 = 0x6ec58b;
          uVar8 = FUN_004ad598();
          uStackY_74 = (double)CONCAT44(0x6ec594,(undefined4)uStackY_74);
          FUN_00582888(uVar8,0,0);
        }
        else if ((((ushort)(uStack_c._2_2_ - 0x4f) < 2) || (uStack_c._2_2_ == 0x52)) ||
                (uStack_c._2_2_ == 0x55)) {
          uStackY_68 = (undefined *)0x6ec5c9;
          (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_direction_006ed284,&local_1b0);
          FUN_00405564(&local_1ac,local_1b0);
          FUN_006d28f8(PTR_DAT_006cc754,local_1ac,0);
          uStackY_68 = (undefined *)0x0;
          local_6c = (int *)0x0;
          uStackY_74 = (double)CONCAT44(0x6ec605,(undefined4)uStackY_74);
          FUN_006cee98(PTR_DAT_006cc754);
          uStackY_74 = (double)in_ST0;
          uStackY_7c = (double)CONCAT44(0x6ec61a,(undefined4)uStackY_7c);
          FUN_00411b34(local_24,local_14c);
          uStackY_7c = (double)in_ST1;
          local_80 = 0x6ec626;
          uVar8 = FUN_004ad598();
          uStackY_74 = (double)CONCAT44(0x6ec62f,(undefined4)uStackY_74);
          FUN_00582888(uVar8,0,0);
          *(undefined1 *)(DAT_0078dc08 + 0x671) = 1;
        }
        else {
          uStackY_68 = (undefined *)0x6ec653;
          (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_direction_006ed284,&local_1b8);
          FUN_00405564(&local_1b4,local_1b8);
          FUN_006d28f8(PTR_DAT_006cc754,local_1b4,0);
          uStackY_68 = (undefined *)0x0;
          local_6c = (int *)0x0;
          uStackY_74 = (double)CONCAT44(0x6ec68f,(undefined4)uStackY_74);
          FUN_006cee98(PTR_DAT_006cc754);
          uStackY_74 = (double)in_ST0;
          uStackY_7c = (double)CONCAT44(0x6ec6a4,(undefined4)uStackY_7c);
          FUN_00411b34(local_24,local_14c);
          uStackY_7c = (double)in_ST1;
          local_80 = 0x6ec6b0;
          uVar8 = FUN_004ad598();
          uStackY_74 = (double)CONCAT44(0x6ec6b9,(undefined4)uStackY_74);
          FUN_00582888(uVar8,0,0);
          *(undefined1 *)(DAT_0078dc08 + 0x670) = 1;
        }
        *in_FS_OFFSET = (int)puVar20;
        FUN_00404cfc(0,puVar20,uStack_54);
        iStack_48 = 0x6ec6d7;
        FUN_00404cfc();
        *in_FS_OFFSET = local_38;
        goto LAB_006ecf89;
      }
    }
    *in_FS_OFFSET = (int)puVar20;
    puVar20 = &LAB_006ec807;
    iVar7 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)(local_130 + 0xd4);
    uVar17 = false;
    if (uStack_c._2_2_ == 0x18) {
      iVar10 = FUN_004058e0(s_NOT_FOUND_KEY_ErrNotFriend_006ed2f0,unaff_EBX,uStack_54);
      uVar17 = iVar10 == 0;
      if (0 < iVar10) {
        *(undefined1 *)(local_8 + 0x112) = 1;
        FUN_004055e8(&local_1bc,*(undefined4 *)(local_28 + 0x18),s__ErrNotFriend_006ed314);
        FUN_006d28f8(PTR_DAT_006cc754,local_1bc,0);
        *in_FS_OFFSET = iVar7;
        FUN_00404cfc(0,iVar7,(int)register0x00000010 + -4);
        iStack_48 = 0x6ec762;
        FUN_00404cfc();
        *in_FS_OFFSET = local_38;
        goto LAB_006ecf89;
      }
    }
    iVar7 = 0x6ec782;
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_errorContent_006ed328,&local_1c0);
    FUN_00405cb0(local_1c0,&DAT_006ed348);
    if ((((bool)uVar17) ||
        (iVar10 = FUN_004058e0(s_NOT_FOUND_KEY_NoLogin_006ed35c,unaff_EBX), 0 < iVar10)) ||
       (iVar10 = FUN_004058e0(s_Your_browse_does_not_support_fra_006ed37c,unaff_EBX), 0 < iVar10)) {
      _DAT_0078dc60 = uStack_c._2_2_;
      *(int *)PTR_DAT_00787008 = *(int *)PTR_DAT_00787008 + 1;
      if (*(int *)PTR_DAT_00787008 == 1) {
        DVar4 = GetTickCount();
        *(DWORD *)PTR_DAT_00786f4c = DVar4;
      }
    }
    else {
      DVar4 = GetTickCount();
      if (29999 < DVar4 - *(int *)PTR_DAT_00786f4c) {
        *(undefined4 *)PTR_DAT_00787008 = 0;
      }
    }
    *in_FS_OFFSET = iVar7;
    iVar10 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)(local_130 + 0xd0);
    *(ushort *)PTR_DAT_00786dc0 = uStack_c._2_2_;
    if (uStack_c._2_2_ == 0) {
      puVar14 = (undefined *)0x3e8;
      iVar7 = (int)register0x00000010 + -4;
    }
    else if (*(short *)PTR_DAT_00786dc0 == uStack_c._2_2_) {
      puVar14 = (undefined *)0x3e8;
      iVar7 = (int)register0x00000010 + -4;
    }
    else {
      iVar7 = (int)register0x00000010 + -4;
      iVar9 = FUN_00403acc(1000,uStack_c._2_2_,puVar20);
      puVar14 = (undefined *)(iVar9 + 1000);
    }
    do {
      DVar4 = GetTickCount();
      uStackY_68 = (undefined *)(DVar4 - *(int *)PTR_DAT_0078774c);
      if ((int)puVar14 < 0) {
        if ((int)puVar14 >> 0x1f < 1) goto LAB_006ec898;
      }
      else if (puVar14 <= uStackY_68) goto LAB_006ec898;
      FUN_006ccbd0(PTR_DAT_006cc700,100);
    } while( true );
  }
  *in_FS_OFFSET = iVar10;
LAB_006ec8ac:
  uVar17 = unaff_ESI == (int *)0x0;
  if (!(bool)uVar17) {
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_errorType_006ed3a4,&local_1c4);
    FUN_00405cb0(local_1c4,u_timeOut_006ed3bc);
    iVar7 = extraout_ECX_00;
    if ((!(bool)uVar17) &&
       ((iVar10 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_ecode_006ed134),
        extraout_EDX_02 != -1 || (iVar7 = extraout_ECX_01, iVar10 != -10000)))) goto LAB_006ec8fa;
  }
  if (3 < iVar12) goto LAB_006ec8fa;
  goto LAB_006ebef3;
LAB_006ec898:
  *in_FS_OFFSET = iVar10;
  uStack_54 = (int *)((int)register0x00000010 + -4);
  goto LAB_006ec8ac;
LAB_006ec8fa:
  if (uStack_c._2_2_ == 0x18) {
    iVar12 = FUN_004058e0(&LAB_006ed3d4,unaff_EBX);
    if (iVar12 < 1) {
      iVar12 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_ecode_006ed134);
      if ((((extraout_EDX_03 == -1) && (iVar12 == -100)) &&
          (iVar12 = FUN_004058e0(&DAT_006ed418,unaff_EBX), iVar12 == 0)) &&
         (iVar12 = FUN_004058e0(&LAB_006ed42c,unaff_EBX), 0 < iVar12)) {
        if (*(int *)(DAT_0078dc08 + 0x658) < 3) {
          *(int *)(DAT_0078dc08 + 0x658) = *(int *)(DAT_0078dc08 + 0x658) + 1;
        }
        if (*(int *)(DAT_0078dc08 + 0x658) == 3) {
          FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed43c,0xff);
        }
      }
      else {
        *(undefined4 *)(DAT_0078dc08 + 0x658) = 0;
      }
    }
    else {
      if (*(int *)(DAT_0078dc08 + 0x224) < 3) {
        *(int *)(DAT_0078dc08 + 0x224) = *(int *)(DAT_0078dc08 + 0x224) + 1;
      }
      if (*(int *)(DAT_0078dc08 + 0x224) == 3) {
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed3f4,0xff);
      }
    }
  }
  if (uStack_c._2_2_ == 0xfa) {
    iVar12 = FUN_004058e0(&LAB_006ed42c,unaff_EBX);
    if (iVar12 < 1) {
      *(undefined4 *)(DAT_0078dc08 + 0x65c) = 0;
    }
    else {
      *(int *)(DAT_0078dc08 + 0x65c) = *(int *)(DAT_0078dc08 + 0x65c) + 1;
      if (2 < *(int *)(DAT_0078dc08 + 0x65c)) {
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed49c,0xff);
      }
    }
  }
  if (4 < *(int *)PTR_DAT_00787008) {
    do {
      do {
        *PTR_DAT_007866d4 = 1;
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed4fc,0xff);
        while (*PTR_DAT_007866d4 != '\0') {
          FUN_006ccbd0(PTR_DAT_006cc700,200);
        }
        FUN_006ceeb8(PTR_DAT_006cc754,uStack_c >> 0x10,&local_8c);
        FUN_006cffe8(PTR_DAT_006cc754,&local_14,CONCAT22(extraout_var_00,uStack_c._2_2_));
        uStackY_68 = (undefined *)0x6ecac3;
        FUN_006cd3e4(PTR_DAT_006cc700,local_10,local_14);
        uStackY_68 = (undefined *)0x6ecac8;
        DVar4 = GetTickCount();
        *(DWORD *)PTR_DAT_0078774c = DVar4;
        uStackY_68 = (undefined *)0x6ecade;
        FUN_00405b74(&local_1c8,unaff_EBX);
        uStackY_68 = (undefined *)0x6ecaec;
        FUN_005e5b04(local_1c8,local_130 + 0x114);
        uStackY_68 = (undefined *)0x6ecaf9;
        (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_ecode_006ed134);
        if ((extraout_EDX_04 != 0) && (extraout_EDX_04 < 0)) {
          FUN_006d28f8(PTR_DAT_006cc754,unaff_EBX,0);
        }
        uVar17 = unaff_ESI == (int *)0x0;
      } while ((bool)uVar17);
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_errorContent_006ed328,&local_1cc);
      FUN_00405cb0(local_1cc,&DAT_006ed348);
    } while ((bool)uVar17);
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_errorContent_006ed328,&local_1d0);
    FUN_00405cb0(local_1d0,&DAT_006ed348);
    if ((bool)uVar17) {
      *(undefined4 *)PTR_DAT_00787008 = 0;
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed534,0xff0000);
    }
    else {
      *(undefined4 *)PTR_DAT_00787008 = 0;
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_006ed51c,0xff0000);
    }
  }
  FUN_00405330(param_4,unaff_EBX);
  if (*param_4 == 0) goto switchD_006ecbe2_caseD_6;
  uVar6 = uStack_c >> 0x10;
  if (0x5a < uVar6) {
    if (uVar6 < 0x7f) {
      if (uVar6 == 0x7e) goto switchD_006ecbe2_caseD_6;
      if (uVar6 < 0x71) {
        if ((uVar6 == 0x70) || ((uVar6 == 0x5f || (uVar6 == 0x6e)))) goto switchD_006ecbe2_caseD_6;
      }
      else if ((uVar6 == 0x74) || (uVar6 == 0x77)) goto switchD_006ecbe2_caseD_6;
    }
    else if (((uVar6 - 0x80 < 2) || (uVar6 == 0x84)) || ((uVar6 == 0xaa || (uVar6 == 0xb0))))
    goto switchD_006ecbe2_caseD_6;
    goto switchD_006ecbe2_caseD_0;
  }
  if (uVar6 == 0x5a) goto switchD_006ecbe2_caseD_6;
  if (uVar6 < 0x1e) {
    switch(uVar6) {
    default:
      goto switchD_006ecbe2_caseD_0;
    case 2:
    case 3:
    case 7:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_006ed548);
      if (cVar2 != '\0') {
        LVar22 = 1;
        WVar21 = 0;
        UVar19 = 0x7eb;
        pHVar11 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
        uStackY_68 = (undefined *)0x6ecd22;
        PostMessageA(pHVar11,UVar19,WVar21,LVar22);
      }
      break;
    case 6:
    case 0xd:
    case 0xe:
    case 0x12:
      break;
    }
  }
  else {
    if (uVar6 < 0x50) {
      if (((uVar6 - 0x1e < 2) || (uVar6 == 0x39)) || (uVar6 == 0x43)) goto switchD_006ecbe2_caseD_6;
    }
    else {
      if (uVar6 - 0x50 < 2) goto switchD_006ecbe2_caseD_6;
      if (uVar6 == 0x52) {
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                           u_NCToday_FreshTimeExp_006ed570);
        if ((cVar2 != '\0') &&
           (iVar12 = FUN_006c27f8(*(undefined4 *)PTR_DAT_00787630,local_6c), iVar12 == 0)) {
          LVar22 = 1;
          WVar21 = 0;
          UVar19 = 0x7eb;
          pHVar11 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
          uStackY_68 = (undefined *)0x6ecd6a;
          PostMessageA(pHVar11,UVar19,WVar21,LVar22);
        }
        goto switchD_006ecbe2_caseD_6;
      }
      if (uVar6 == 0x53) goto switchD_006ecbe2_caseD_6;
    }
switchD_006ecbe2_caseD_0:
    LVar22 = 1;
    WVar21 = 0;
    UVar19 = 0x7eb;
    pHVar11 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
    uStackY_68 = (undefined *)0x6ecd87;
    PostMessageA(pHVar11,UVar19,WVar21,LVar22);
  }
switchD_006ecbe2_caseD_6:
  puVar20 = puStack_4c;
  *in_FS_OFFSET = (int)uStack_54;
  puStack_4c = &LAB_006ece3c;
  puStack_50 = (undefined *)0x6ecd9c;
  FUN_004043ac(local_14,uStack_54,puVar20);
  if (unaff_ESI != (int *)0x0) {
    puStack_50 = (undefined *)0x6ecdb9;
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_direction_006ed284,&local_1d4);
    puStack_50 = (undefined *)0x6ecdc9;
    iVar12 = FUN_00405d80(&DAT_006ed5a0,local_1d4);
    uVar17 = iVar12 == 0;
    if (0 < iVar12) {
      puStack_50 = (undefined *)0x6ecde0;
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_code_006ed144,&local_1d8);
      puStack_50 = (undefined *)0x6ecdf0;
      FUN_00405cb0(local_1d8,&DAT_006ed154);
      if ((bool)uVar17) {
        puStack_50 = &DAT_006ed5b4;
        FUN_0040565c(&local_1dc,3);
        FUN_006d28f8(PTR_DAT_006cc754,local_1dc,0xff);
        *(undefined1 *)(local_8 + 0x112) = 1;
      }
    }
  }
  return;
}

