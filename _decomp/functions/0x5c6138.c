// rea decompile_all
// name: FUN_005c6138
// address: 0x5c6138
// body: available
// range: 0x5c6138-0x5c638f inclusive
// range: 0x5c63ac-0x5c6679 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c6159 (push 0x5c667a followed by fs-segment stack chaining); handler 0x5c667a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005c6138(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  double dVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 extraout_EDX;
  undefined2 extraout_var_02;
  undefined4 extraout_EDX_00;
  undefined4 unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar6;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  float10 local_6c;
  undefined4 local_60;
  char *local_58;
  char *local_54;
  char *local_50;
  undefined *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  int local_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  uStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 0xf;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_005c667a;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uStack_28._0_2_ = 0x616c;
  uStack_28._2_2_ = 0x5c;
  iVar5 = FUN_004058e0(&DAT_005c6690,*(undefined4 *)(param_4 + -4));
  if (iVar5 < 1) {
    uStack_28._0_2_ = 0x61af;
    uStack_28._2_2_ = 0x5c;
    FUN_00405374(&local_8,*(undefined4 *)(param_4 + -4));
    uStack_28._0_2_ = 0x61b7;
    uStack_28._2_2_ = 0x5c;
    FUN_004052dc(&local_c);
  }
  else {
    uStack_28 = &local_8;
    local_2c = 0x5c6189;
    FUN_004057fc(*(undefined4 *)(param_4 + -4),1,iVar5 + -1);
    uStack_28 = &local_c;
    local_2c = 0x5c619f;
    FUN_004057fc(*(undefined4 *)(param_4 + -4),iVar5,0x7fffffff);
  }
  uStack_28._0_2_ = 0x61c4;
  uStack_28._2_2_ = 0x5c;
  iVar5 = FUN_004058e0(&DAT_005c669c,local_8);
  if (iVar5 != 0) {
    uStack_28 = &uStack_30;
    local_2c = 0x5c61e2;
    FUN_004057fc(local_8,1,iVar5 + -1);
    uStack_28._0_2_ = 0x61ed;
    uStack_28._2_2_ = 0x5c;
    FUN_0040ca88(uStack_30,(int)register0x00000010 + -0x14);
    if (unaff_ESI != 0) {
      uStack_28 = &uStack_34;
      local_2c = 0x5c620b;
      FUN_004057fc(local_8,iVar5 + 1,0x7fffffff);
      uStack_28._0_2_ = 0x6216;
      uStack_28._2_2_ = 0x5c;
      FUN_0040ca88(uStack_34,(int)register0x00000010 + -0x18);
      uStack_28._0_2_ = 0x6223;
      uStack_28._2_2_ = 0x5c;
      FUN_0059a910(param_1,unaff_ESI,unaff_EDI);
      while (local_c != 0) {
        uStack_28._0_2_ = 0x623a;
        uStack_28._2_2_ = 0x5c;
        FUN_0059a340(&local_c,1,1);
        uStack_28._0_2_ = 0x6247;
        uStack_28._2_2_ = 0x5c;
        iVar5 = FUN_004058e0(&DAT_005c6690,local_c);
        if (iVar5 < 1) {
          uStack_28._0_2_ = 0x6281;
          uStack_28._2_2_ = 0x5c;
          FUN_00405374((int)register0x00000010 + -0x10,local_c);
          uStack_28._0_2_ = 0x6289;
          uStack_28._2_2_ = 0x5c;
          FUN_004052dc(&local_c);
          fVar6 = in_ST0;
        }
        else {
          uStack_28 = (undefined4 *)((int)register0x00000010 + -0x10);
          local_2c = 0x5c6261;
          FUN_004057fc(local_c,1,iVar5 + -1);
          uStack_28 = &local_c;
          local_2c = 0x5c6274;
          FUN_004057fc(local_c,iVar5,0x7fffffff);
          fVar6 = in_ST0;
        }
        uStack_28._0_2_ = 0x6296;
        uStack_28._2_2_ = 0x5c;
        iVar5 = FUN_004058e0(&DAT_005c669c,unaff_EBX);
        if (iVar5 < 1) {
          uStack_28._0_2_ = 0x632e;
          uStack_28._2_2_ = 0x5c;
          FUN_0040ca88(unaff_EBX,(int)register0x00000010 + -0x14);
          uStack_28._0_2_ = 0x6336;
          uStack_28._2_2_ = 0x5c;
          FUN_004052dc((int)register0x00000010 + -0x18);
        }
        else {
          uStack_28 = &local_38;
          local_2c = 0x5c62b4;
          FUN_004057fc(unaff_EBX,1,iVar5 + -1);
          uStack_28._0_2_ = 0x62bf;
          uStack_28._2_2_ = 0x5c;
          FUN_0040ca88(local_38,(int)register0x00000010 + -0x14);
          uStack_28 = &local_3c;
          local_2c = 0x5c62d3;
          FUN_004057fc(unaff_EBX,iVar5 + 1,0x7fffffff);
          uStack_28._0_2_ = 0x62de;
          uStack_28._2_2_ = 0x5c;
          FUN_0040ca88(local_3c,(int)register0x00000010 + -0x18);
          uStack_28._0_2_ = 0x62eb;
          uStack_28._2_2_ = 0x5c;
          cVar3 = FUN_0059a360(unaff_EDI,&DAT_005c66a8);
          if (cVar3 != '\0') {
            uStack_28._0_2_ = 0x6301;
            uStack_28._2_2_ = 0x5c;
            FUN_0059a340((int)register0x00000010 + -0x18,1,1);
            uStack_28._0_2_ = 0x630c;
            uStack_28._2_2_ = 0x5c;
            FUN_00405374(&local_8,unaff_EDI);
            uStack_28._0_2_ = 1;
            uStack_28._2_2_ = 0;
            local_2c = (int)register0x00000010 + -0x18;
            uStack_30 = 0x5c6321;
            FUN_00597884(&local_8,&DAT_005c66a8,1);
          }
        }
        uStack_28._0_2_ = 0;
        uStack_28._2_2_ = 0;
        local_58 = s_Expires_005c66b4;
        local_54 = s_Max_Age_005c66c4;
        local_50 = s_Domain_005c66d4;
        local_4c = &DAT_005c66e4;
        local_48 = s_Secure_005c66f4;
        local_44 = s_HttpOnly_005c6704;
        local_40 = s_SameSite_005c6718;
        local_2c = 0x5c6380;
        uVar4 = FUN_0059766c(unaff_ESI,&local_58,6);
        in_ST0 = fVar6;
        switch(uVar4) {
        case 0:
          uStack_28._0_2_ = 0x63b7;
          uStack_28._2_2_ = 0x5c;
          cVar3 = FUN_0040d300(unaff_EDI,&local_24);
          in_ST0 = in_ST1;
          if (cVar3 == '\0') {
            uStack_28._0_2_ = 0x6447;
            uStack_28._2_2_ = 0x5c;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = in_ST7;
            FUN_005b8380(unaff_EDI);
            dVar1 = (double)fVar6;
            local_2c = SUB84(dVar1,0);
            uStack_28._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
            uStack_28._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
            in_ST7 = in_ST6;
            if (dVar1 != (double)_DAT_005c6738) {
              fVar6 = (float10)dVar1;
              uStack_30 = SUB104(fVar6,0);
              local_2c = (int)((unkuint10)fVar6 >> 0x20);
              uStack_28._0_2_ = (undefined2)((unkuint10)fVar6 >> 0x40);
              uStack_34 = 0x5c646f;
              FUN_0040f778(&local_74);
              uStack_28._0_2_ = 0x647e;
              uStack_28._2_2_ = 0x5c;
              FUN_0059a910(param_1,s_EXPIRES_005c6730,local_74);
            }
          }
          else {
            if ((local_20 == (undefined1 *)0x0) || (-1 < (int)local_20)) {
              uStack_28._0_2_ = 0;
              uStack_28._2_2_ = 0;
              local_2c = 1000;
              uStack_30 = 0x5c63e1;
              local_60 = FUN_004063fc(local_24,local_20);
              local_6c = (float10)CONCAT44(extraout_EDX,local_60) / (float10)_DAT_005c6724;
              uStack_28._0_2_ = 0x63f9;
              uStack_28._2_2_ = 0x5c;
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              FUN_0040ffc0();
              dVar1 = (double)(local_6c + fVar6);
              local_2c = SUB84(dVar1,0);
              uStack_28._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
              uStack_28._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
              in_ST6 = in_ST5;
            }
            else {
              uStack_28._0_2_ = 0x6415;
              uStack_28._2_2_ = 0x5c;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = in_ST7;
              FUN_0040fd98(1,CONCAT22(extraout_var_01,1),CONCAT22(extraout_var,1));
              dVar1 = (double)fVar6;
              local_2c = SUB84(dVar1,0);
              uStack_28._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
              uStack_28._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
            }
            fVar6 = (float10)(double)CONCAT26(uStack_28._2_2_,
                                              CONCAT24((undefined2)uStack_28,local_2c));
            uStack_30 = SUB104(fVar6,0);
            local_2c = (int)((unkuint10)fVar6 >> 0x20);
            uStack_28._0_2_ = (undefined2)((unkuint10)fVar6 >> 0x40);
            uStack_34 = 0x5c642b;
            in_ST7 = in_ST6;
            FUN_0040f778(&local_70);
            uStack_28._0_2_ = 0x643a;
            uStack_28._2_2_ = 0x5c;
            FUN_0059a910(param_1,s_EXPIRES_005c6730,local_70);
          }
          break;
        case 1:
          uStack_28._0_2_ = 0x648e;
          uStack_28._2_2_ = 0x5c;
          cVar3 = FUN_0040d300(unaff_EDI,&local_24);
          in_ST0 = fVar6;
          if (cVar3 != '\0') {
            if ((local_20 == (undefined1 *)0x0) || (-1 < (int)local_20)) {
              uStack_28._0_2_ = 0;
              uStack_28._2_2_ = 0;
              local_2c = 1000;
              uStack_30 = 0x5c64b8;
              local_60 = FUN_004063fc(local_24,local_20);
              local_6c = (float10)CONCAT44(extraout_EDX_00,local_60) / (float10)_DAT_005c6724;
              uStack_28._0_2_ = 0x64d0;
              uStack_28._2_2_ = 0x5c;
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              FUN_0040ffc0();
              dVar1 = (double)(local_6c + fVar6);
              local_2c = SUB84(dVar1,0);
              uStack_28._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
              uStack_28._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
              in_ST6 = in_ST5;
            }
            else {
              uStack_28._0_2_ = 0x64ec;
              uStack_28._2_2_ = 0x5c;
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = in_ST7;
              FUN_0040fd98(1,CONCAT22(extraout_var_02,1),CONCAT22(extraout_var_00,1));
              dVar1 = (double)fVar6;
              local_2c = SUB84(dVar1,0);
              uStack_28._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
              uStack_28._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
            }
            fVar6 = (float10)(double)CONCAT26(uStack_28._2_2_,
                                              CONCAT24((undefined2)uStack_28,local_2c));
            uStack_30 = SUB104(fVar6,0);
            local_2c = (int)((unkuint10)fVar6 >> 0x20);
            uStack_28._0_2_ = (undefined2)((unkuint10)fVar6 >> 0x40);
            uStack_34 = 0x5c6502;
            in_ST7 = in_ST6;
            FUN_0040f778(&local_78);
            uStack_28._0_2_ = 0x6511;
            uStack_28._2_2_ = 0x5c;
            FUN_0059a910(param_1,s_MAX_AGE_005c6744,local_78);
          }
          break;
        case 2:
          if (unaff_EDI != 0) {
            uStack_28._0_2_ = 0x652d;
            uStack_28._2_2_ = 0x5c;
            cVar3 = FUN_0059a360(unaff_EDI,&DAT_005c6754);
            if (cVar3 != '\0') {
              uStack_28 = (undefined4 *)((int)register0x00000010 + -0x18);
              local_2c = 0x5c6547;
              FUN_004057fc(unaff_EDI,2,0x7fffffff);
            }
            uStack_28._0_2_ = 0x6554;
            uStack_28._2_2_ = 0x5c;
            iVar5 = FUN_004058e0(&DAT_005c6760,unaff_EDI);
            if (0 < iVar5) {
              uStack_28 = (undefined4 *)((int)register0x00000010 + -0x18);
              local_2c = 0x5c656d;
              FUN_004057fc(param_2,1,iVar5 + -1);
            }
            uStack_28._0_2_ = 0x6578;
            uStack_28._2_2_ = 0x5c;
            FUN_0040c860(unaff_EDI,&local_7c);
            uStack_28._0_2_ = 0x6587;
            uStack_28._2_2_ = 0x5c;
            FUN_0059a910(param_1,s_DOMAIN_005c676c,local_7c);
            in_ST0 = fVar6;
          }
          break;
        case 3:
          if (unaff_EDI == 0) {
LAB_005c65a3:
            uStack_28._0_2_ = 0x65b1;
            uStack_28._2_2_ = 0x5c;
            FUN_005c5b28(*(undefined4 *)(param_4 + -8),(int)register0x00000010 + -0x18);
          }
          else {
            uStack_28._0_2_ = 0x659f;
            uStack_28._2_2_ = 0x5c;
            cVar3 = FUN_0059a360(unaff_EDI,&DAT_005c677c);
            if (cVar3 == '\0') goto LAB_005c65a3;
          }
          uStack_28._0_2_ = 0x65c0;
          uStack_28._2_2_ = 0x5c;
          FUN_0059a910(param_1,&DAT_005c6788,unaff_EDI);
          in_ST0 = fVar6;
          break;
        case 4:
          uStack_28._0_2_ = 0x65d0;
          uStack_28._2_2_ = 0x5c;
          FUN_0059a910(param_1,s_SECURE_005c6798,0);
          in_ST0 = fVar6;
          break;
        case 5:
          uStack_28._0_2_ = 0x65e0;
          uStack_28._2_2_ = 0x5c;
          FUN_0059a910(param_1,s_HTTPONLY_005c67a8,0);
          in_ST0 = fVar6;
          break;
        case 6:
          uStack_28._0_2_ = 0x65ef;
          uStack_28._2_2_ = 0x5c;
          cVar3 = FUN_0059a348(unaff_EDI,s_Strict_005c67bc);
          if (cVar3 == '\0') {
            uStack_28._0_2_ = 0x6613;
            uStack_28._2_2_ = 0x5c;
            cVar3 = FUN_0059a348(unaff_EDI,&PTR_LAB_005c67e0);
            if (cVar3 == '\0') {
              uStack_28._0_2_ = 0x663b;
              uStack_28._2_2_ = 0x5c;
              FUN_0059a910(param_1,s_SAMESITE_005c67cc,&DAT_005c67ec);
              in_ST0 = fVar6;
            }
            else {
              uStack_28._0_2_ = 0x6628;
              uStack_28._2_2_ = 0x5c;
              FUN_0059a910(param_1,s_SAMESITE_005c67cc,&PTR_LAB_005c67e0);
              in_ST0 = fVar6;
            }
          }
          else {
            uStack_28._0_2_ = 0x6604;
            uStack_28._2_2_ = 0x5c;
            FUN_0059a910(param_1,s_SAMESITE_005c67cc,s_Strict_005c67bc);
            in_ST0 = fVar6;
          }
        }
      }
    }
  }
  puVar2 = uStack_1c;
  *in_FS_OFFSET = local_24;
  uStack_1c = &LAB_005c6681;
  local_20 = (undefined1 *)0x5c665f;
  FUN_00405300(&local_7c,4,puVar2);
  local_20 = (undefined1 *)0x5c666c;
  FUN_00405300(&local_3c,4);
  local_20 = (undefined1 *)0x5c6679;
  FUN_00405300((int)register0x00000010 + -0x18,5);
  return;
}

