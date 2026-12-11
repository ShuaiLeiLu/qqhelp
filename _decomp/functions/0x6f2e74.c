// rea decompile_all
// name: FUN_006f2e74
// address: 0x6f2e74
// body: available
// range: 0x6f2e74-0x6f348c inclusive
// range: 0x6f3497-0x6f3550 inclusive
// range: 0x6f356f-0x6f3578 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f2e8f (push 0x6f3565 followed by fs-segment stack chaining); handler 0x6f3565 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f2f0d (push 0x6f3551 followed by fs-segment stack chaining); handler 0x6f3551 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f343b (push 0x6f348d followed by fs-segment stack chaining); handler 0x6f348d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_006f2e74(uint param_1)

{
  double dVar1;
  double dVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  char cVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  int extraout_EDX;
  int iVar9;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int iVar10;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar11;
  float10 in_ST1;
  float10 fVar12;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  byte local_9;
  undefined1 local_8 [4];
  
  puStack_1c = local_8 + 4;
  puStack_28 = local_8 + 4;
  local_9 = 0;
  puStack_20 = &LAB_006f3565;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (*(char *)(DAT_0078dc08 + 0x140) != '\0') {
    *in_FS_OFFSET = uStack_24;
    goto LAB_006f356f;
  }
  if (((*(char *)(param_1 + 0x112) != '\0') || (*(char *)(param_1 + 0x113) != '\0')) ||
     (param_1 == DAT_0078dc08)) {
    *in_FS_OFFSET = uStack_24;
    goto LAB_006f356f;
  }
  if ((*(char *)(param_1 + 0xb0) != '\0') || (*(char *)(param_1 + 0x11f) != '\0')) {
    *in_FS_OFFSET = uStack_24;
    goto LAB_006f356f;
  }
  uStack_30 = (double)CONCAT44(&LAB_006f3551,*in_FS_OFFSET);
  *in_FS_OFFSET = &uStack_30;
  puVar3 = local_8 + 4;
  puVar4 = local_8 + 4;
  if (*(char *)(param_1 + 0x121) != '\0') {
    puVar3 = local_8 + 4;
    puVar4 = local_8 + 4;
    if ((0 < *(int *)(param_1 + 0x88)) &&
       (puVar3 = local_8 + 4, puVar4 = local_8 + 4, *(char *)(param_1 + 0x90) == '\0')) {
      uStack_38 = (double)CONCAT44(0x6f2f4c,(undefined4)uStack_38);
      cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_isDog_006f3580);
      puVar3 = puStack_28;
      puVar4 = puStack_1c;
      if (cVar5 != '\0') {
        uStack_38 = (double)CONCAT44(0x6f2f64,(undefined4)uStack_38);
        cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_isDogSteal_006f3590);
        puVar3 = puStack_28;
        puVar4 = puStack_1c;
        if (cVar5 == '\0') {
          uStack_38 = (double)CONCAT44(0x6f2f6d,(undefined4)uStack_38);
          FUN_00404cfc();
          *in_FS_OFFSET = uStack_24;
          goto LAB_006f356f;
        }
      }
    }
    puStack_1c = puVar4;
    puStack_28 = puVar3;
    uStack_38 = (double)CONCAT44(0x6f2f8e,(undefined4)uStack_38);
    cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NCWhiteNoScrounge_006f35ac);
    if (cVar5 != '\0') {
      uStack_38 = (double)CONCAT44(0x6f2f9a,(undefined4)uStack_38);
      cVar5 = FUN_006f1f18(param_1);
      if (cVar5 != '\0') {
        uStack_38 = (double)CONCAT44(0x6f2fa3,(undefined4)uStack_38);
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_24;
        goto LAB_006f356f;
      }
    }
    uStack_38 = (double)CONCAT44(0x6f2fb8,(undefined4)uStack_38);
    FUN_006f0c48(param_1);
    if ((*(char *)(param_1 + 0x11c) != '\0') || (*(char *)(DAT_0078dc08 + 0x11c) != '\0')) {
      uStack_38 = (double)CONCAT44(0x6f2fd7,(undefined4)uStack_38);
      FUN_00404cfc();
      *in_FS_OFFSET = uStack_24;
      goto LAB_006f356f;
    }
    uStack_38 = (double)CONCAT44(0x6f2ff8,(undefined4)uStack_38);
    cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LowLevel_006f35d4);
    if (cVar5 != '\0') {
      uStack_38 = (double)CONCAT44(0x6f3010,(undefined4)uStack_38);
      uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LowLevelNum_006f35ec);
      uStack_38 = (double)CONCAT44(extraout_EDX,uVar6);
      iVar9 = (int)*(uint *)(param_1 + 100) >> 0x1f;
      if (iVar9 == extraout_EDX) {
        if (*(uint *)(param_1 + 100) < uVar6) {
LAB_006f302c:
          uStack_38 = (double)CONCAT44(0x6f3031,uVar6);
          FUN_00404cfc(extraout_EDX,uVar6);
          *in_FS_OFFSET = uStack_24;
LAB_006f356f:
          return (uint)local_9;
        }
      }
      else if (iVar9 < extraout_EDX) goto LAB_006f302c;
    }
    puVar3 = puStack_28;
    puVar4 = puStack_1c;
    if (*(int *)(DAT_0078dc08 + 0x658) < 3) {
      uStack_38 = (double)CONCAT44(0x6f3064,(undefined4)uStack_38);
      cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NCNoScrounge_006f3608);
      puVar3 = puStack_28;
      puVar4 = puStack_1c;
      if (cVar5 == '\0') {
        uStack_38 = (double)CONCAT44(0x6f307a,(undefined4)uStack_38);
        iVar9 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
        puVar3 = puStack_28;
        puVar4 = puStack_1c;
        if (-1 < iVar9 + -1) {
          iVar10 = 0;
          fVar11 = in_ST0;
          do {
            in_ST0 = fVar11;
            if ((((*(char *)(*(int *)(param_1 + 0xa0) + 0x18 + iVar10 * 0x68) == '\0') &&
                 ((byte)(*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar10 * 0x68) - 1U) < 2)) &&
                (*(char *)(*(int *)(param_1 + 0xa0) + 0x41 + iVar10 * 0x68) == '\0')) &&
               ((*(char *)(*(int *)(param_1 + 0xa0) + 0x40 + iVar10 * 0x68) == '\0' &&
                (0 < *(int *)(*(int *)(param_1 + 0xa0) + 4 + iVar10 * 0x68))))) {
              uStack_38 = (double)CONCAT44(0x6f30f2,(undefined4)uStack_38);
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = in_ST7;
              FUN_006cee98(PTR_DAT_006cc754);
              in_ST7 = in_ST6;
              if ((float10)*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar10 * 0x68) <= fVar11) {
                uStack_38 = (double)CONCAT44(0x6f310e,(undefined4)uStack_38);
                cVar5 = FUN_006eded0(param_1,iVar10);
                if (cVar5 != '\0') {
                  *(undefined1 *)(param_1 + 0xb0) = 1;
                  local_9 = 1;
                  uStack_38 = (double)CONCAT44(0x6f3125,(undefined4)uStack_38);
                  FUN_00404cfc();
                  *in_FS_OFFSET = uStack_24;
                  goto LAB_006f356f;
                }
              }
            }
            iVar10 = iVar10 + 1;
            iVar9 = iVar9 + -1;
            fVar11 = in_ST0;
            puVar3 = puStack_28;
            puVar4 = puStack_1c;
          } while (iVar9 != 0);
        }
      }
    }
  }
  puStack_1c = puVar4;
  puStack_28 = puVar3;
  puVar3 = puStack_28;
  *in_FS_OFFSET = (uint)uStack_30;
  puStack_28 = &DAT_006f355b;
  iVar9 = *(int *)(param_1 + 0xa8);
  if (iVar9 == 0) {
    if (*(char *)(DAT_0078dc08 + 0x668) == '\0') {
      return DAT_0078dc08;
    }
    uStack_30 = (double)CONCAT44(0x6f3542,(uint)uStack_30);
    uVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0),(uint)uStack_30,puVar3);
    if (uVar6 == 0) {
      *(undefined1 *)(param_1 + 0x11f) = 1;
      return param_1;
    }
    return uVar6;
  }
  dVar1 = *(double *)(iVar9 + 0x60);
  dVar2 = (double)_DAT_006f3624;
  if (dVar1 < dVar2 || (dVar1 == dVar2) != 0) {
    return (uint)(ushort)((ushort)(dVar1 < dVar2) << 8 | (ushort)(NAN(dVar1) || NAN(dVar2)) << 10 |
                         (ushort)(dVar1 == dVar2) << 0xe);
  }
  uStack_30 = (double)CONCAT44(0x6f317e,(uint)uStack_30);
  FUN_006cee98(PTR_DAT_006cc754);
  if (in_ST0 < (float10)*(double *)(iVar9 + 0x50)) {
    uStack_30 = *(double *)(*(int *)(param_1 + 0xa8) + 0x50);
    uStack_38 = (double)CONCAT44(0x6f34f4,(undefined4)uStack_38);
    FUN_006cee98(PTR_DAT_006cc754);
    uStack_38 = (double)in_ST1;
    uVar6 = FUN_004ad568();
    if (extraout_EDX_07 == 0) {
      if (9 < uVar6) {
LAB_006f351a:
        *(undefined1 *)(param_1 + 0x121) = 0;
        return param_1;
      }
    }
    else if (-1 < extraout_EDX_07) goto LAB_006f351a;
    *(undefined1 *)(param_1 + 0x121) = 1;
    return param_1;
  }
  uStack_30 = (double)CONCAT44(0x6f3192,(uint)uStack_30);
  cVar5 = FUN_006f448c(param_1);
  if (cVar5 == '\0') {
    uStack_30 = 9.88131291682493e-324;
    uStack_38 = (double)CONCAT44(0x6f335c,(undefined4)uStack_38);
    iVar9 = FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
    if ((extraout_EDX_03 == 0) && (iVar9 == 0)) {
      iVar9 = 0x18;
    }
    else {
      iVar9 = 0x30;
    }
    uStack_30 = (double)CONCAT44(0x6f337c,(uint)uStack_30);
    FUN_006cee98(PTR_DAT_006cc754);
    uStack_30 = (double)in_ST1;
    uStack_38 = (double)CONCAT44(0x6f3388,(undefined4)uStack_38);
    uVar6 = FUN_004ad46c();
    uStack_30 = (double)(ulonglong)(uVar6 & 0xffff);
    uStack_38 = 1.18575755001899e-322;
    uVar6 = FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
    if (extraout_EDX_04 + (uint)(0xfffffffe < uVar6) == uStack_30._4_4_ &&
        uVar6 + 1 == (uint)uStack_30) {
      uStack_30 = (double)CONCAT44(0x6f33be,(uint)uStack_30);
      FUN_006cee98(PTR_DAT_006cc754);
      uStack_30 = (double)in_ST2;
      uStack_38 = *(double *)(param_1 + 0xb8);
      uStack_30._0_4_ = FUN_004ad538();
      uStack_38 = 2.96439387504748e-322;
      uStack_30._4_4_ = extraout_EDX_05;
      uVar6 = FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
      iVar10 = extraout_EDX_06 + (uint)CARRY4(iVar9 * 0x3c,uVar6);
      if (iVar10 == uStack_30._4_4_) {
        if (iVar9 * 0x3c + uVar6 <= (uint)uStack_30) {
LAB_006f3410:
          if (*(char *)(param_1 + 0x11f) == '\0') {
            *(undefined1 *)(param_1 + 0x11f) = 1;
          }
        }
      }
      else if (iVar10 <= uStack_30._4_4_) goto LAB_006f3410;
    }
    *(undefined1 *)(param_1 + 0x121) = 0;
    uStack_30 = (double)CONCAT44(local_8 + 4,&LAB_006f348d);
    uStack_38._4_4_ = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&uStack_38 + 4;
    if ((*(char *)(param_1 + 0x11d) == '\0') && (*(int *)PTR_DAT_00786c48 != 0)) {
      *(undefined1 *)(param_1 + 0x11d) = 1;
      uStack_38._0_4_ = *(undefined4 *)(param_1 + 0x24);
      iVar9 = FUN_006a5a8c(*(undefined4 *)PTR_DAT_00786c48);
      if (iVar9 != 0) {
        *(undefined1 *)(iVar9 + 0xce) = 1;
        uStack_38._0_4_ = 0x6f3483;
        FUN_0069be68();
      }
    }
    *in_FS_OFFSET = uStack_38._4_4_;
    goto LAB_006f3497;
  }
  uStack_30._0_4_ = 0x18;
  uStack_30._4_4_ = 0;
  uStack_38 = (double)CONCAT44(0x6f31ac,(undefined4)uStack_38);
  iVar9 = FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
  fVar11 = in_ST1;
  fVar12 = in_ST2;
  if ((double)_DAT_006f3624 < *(double *)(param_1 + 0xd0)) {
    uStack_30._4_4_ = 0x6f31cd;
    fVar12 = in_ST3;
    FUN_006cee98(PTR_DAT_006cc754);
    fVar11 = in_ST2;
    if (in_ST1 < (float10)*(double *)(param_1 + 0xd0)) goto LAB_006f31db;
    goto LAB_006f324b;
  }
LAB_006f31db:
  in_ST2 = fVar11;
  if (_DAT_006f3628 == (float10)*(double *)(param_1 + 0xd0)) {
    uStack_30 = (double)CONCAT44(0x6f31f9,(uint)uStack_30);
    in_ST2 = fVar12;
    FUN_006cee98(PTR_DAT_006cc754);
    uStack_30 = (double)fVar11;
    uStack_38 = *(double *)(*(int *)(param_1 + 0xa8) + 0x60);
    uStack_30._0_4_ = FUN_004ad538();
    uStack_38 = 2.96439387504748e-322;
    uStack_30._4_4_ = extraout_EDX_00;
    uVar6 = FUN_0040649c(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
    uStack_38 = (double)CONCAT44(extraout_EDX_01,uVar6);
    uVar7 = (iVar9 + 1) * 0x3c;
    iVar9 = ((int)uVar7 >> 0x1f) + extraout_EDX_01 + (uint)CARRY4(uVar7,uVar6);
    if (iVar9 == uStack_30._4_4_) {
      if ((uint)uStack_30 < uVar7 + uVar6) goto LAB_006f3263;
    }
    else if (uStack_30._4_4_ < iVar9) goto LAB_006f3263;
LAB_006f324b:
    if (*(char *)(param_1 + 0x11f) == '\0') {
      *(undefined1 *)(param_1 + 0x11f) = 1;
    }
  }
  else {
LAB_006f3263:
    if ((((*(char *)(param_1 + 0x121) != '\0') &&
         (iVar9 = *(int *)(param_1 + 0xa8), *(double *)(iVar9 + 0x60) < *(double *)(iVar9 + 0x50)))
        && ((byte)(*(char *)(iVar9 + 0x19) - 1U) < 2)) && (*(char *)(param_1 + 0x11f) == '\0')) {
      *(undefined1 *)(param_1 + 0x11f) = 1;
    }
  }
  if (*(int *)PTR_DAT_00786c48 != 0) {
    if (*(int *)(param_1 + 0xe0) == 0) {
      uStack_30._4_4_ = *(undefined4 *)(param_1 + 0x24);
      uStack_30._0_4_ = *(uint *)(param_1 + 0x20);
      uStack_38 = (double)CONCAT44(0x6f32d0,(undefined4)uStack_38);
      uVar8 = FUN_006a5a8c(*(undefined4 *)PTR_DAT_00786c48);
      *(undefined4 *)(param_1 + 0xe0) = uVar8;
    }
    iVar9 = *(int *)(param_1 + 0xe0);
    if (iVar9 != 0) {
      uStack_30 = (double)CONCAT44(0x6f32f1,(uint)uStack_30);
      cVar5 = FUN_0069f108(iVar9);
      if ((cVar5 == '\0') && (*(char *)(iVar9 + 0xae) == '\0')) {
        uStack_30 = *(double *)(iVar9 + 0x98);
        uStack_38 = (double)CONCAT44(0x6f331c,(undefined4)uStack_38);
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        uStack_38 = (double)in_ST2;
        uVar6 = FUN_004ad508();
        if (extraout_EDX_02 == 0) {
          if (uVar6 < 2) goto LAB_006f3497;
        }
        else if (extraout_EDX_02 < 1) goto LAB_006f3497;
        *(undefined1 *)(iVar9 + 0xae) = 1;
      }
    }
  }
LAB_006f3497:
  if ((*(char *)(*(int *)(param_1 + 0xa8) + 0x19) == '\x01') ||
     ((iVar9 = *(int *)(param_1 + 0xa8), *(double *)(iVar9 + 0x60) < *(double *)(iVar9 + 0x50) &&
      (*(char *)(iVar9 + 0x19) == '\x02')))) {
    *(undefined1 *)(param_1 + 0x121) = 1;
  }
  else {
    *(undefined1 *)(param_1 + 0x121) = 0;
  }
  return param_1;
}

