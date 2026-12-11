// rea decompile_all
// name: FUN_0072ef34
// address: 0x72ef34
// body: available
// range: 0x72ef34-0x72f9d6 inclusive
// range: 0x72f9e1-0x72fa39 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72ef92 (push 0x72fa3a followed by fs-segment stack chaining); handler 0x72fa3a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72efa4 (push 0x72f9d7 followed by fs-segment stack chaining); handler 0x72f9d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072ef34(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,
                 int param_6)

{
  int *piVar1;
  undefined *puVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  int iVar6;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  int *local_18;
  undefined4 local_14;
  undefined1 local_d;
  int local_c;
  undefined4 local_8;
  
  iVar3 = param_6;
  local_78 = 0;
  local_7c = 0;
  local_80 = 0;
  local_84 = 0;
  local_88 = 0;
  local_74 = 0;
  local_70 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  puStack_98 = (undefined1 *)0x72ef73;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_4);
  puStack_98 = (undefined1 *)0x72ef81;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puVar2 = PTR_DAT_00786530;
  puStack_9c = &LAB_0072fa3a;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  local_d = 0;
  puStack_a8 = &LAB_0072f9d7;
  uStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ac;
  puStack_a4 = local_6c + 0x68;
  puStack_98 = local_6c + 0x68;
  iVar6 = FUN_004058e0(&DAT_0072fa58,param_4);
  if (0 < iVar6) {
    iVar6 = FUN_004058e0(&DAT_0072fa6c,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLZSCJ_0072fa74), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fa98,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLZSHJ_0072faa0), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fac4,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLZSJZ_0072facc), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072faf0,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLZSSP_0072faf8), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
  }
  iVar6 = FUN_004058e0(&LAB_0072fb1c,param_4);
  if (0 < iVar6) {
    iVar6 = FUN_004058e0(&DAT_0072fb30,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLKZF_0072fb38), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fa98,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLKZRJ_0072fb54), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fac4,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLKZJZ_0072fb74), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072faf0,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_JLKZSP_0072fb94), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
  }
  iVar6 = FUN_004058e0(&DAT_0072fbb8,param_4);
  if (0 < iVar6) {
    iVar6 = FUN_004058e0(&DAT_0072fa6c,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSZSCJ_0072fbc8), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fa98,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSZSHJ_0072fbe8), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fac4,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSZSJZ_0072fc08), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072faf0,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSZSSP_0072fc28), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
  }
  iVar6 = FUN_004058e0(&DAT_0072fc4c,param_4);
  if (0 < iVar6) {
    iVar6 = FUN_004058e0(&DAT_0072fb30,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSKZF_0072fc5c), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fa98,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSKZRJ_0072fc78), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072fac4,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSKZJZ_0072fc98), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    iVar6 = FUN_004058e0(&DAT_0072faf0,param_4);
    if ((0 < iVar6) &&
       (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSKZSP_0072fcb8), cVar5 == '\0')) {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
  }
  if (local_8 < 0x62b) {
    if (local_8 == 0x62a) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SHHJS_0072fe40);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else if (local_8 < 0x98) {
      if (local_8 == 0x97) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_XW_0072fdf0);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else if (local_8 < 0xf) {
        if (local_8 == 0xe) {
          iVar6 = FUN_004058e0(&DAT_0072fcdc,param_4);
          if ((iVar6 == 0) ||
             (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                                (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TMZZ_0072fd04), cVar5 == '\0'
             )) {
            *in_FS_OFFSET = uStack_ac;
            goto LAB_0072f9e9;
          }
        }
        else if (local_8 == 7) {
          iVar6 = FUN_004058e0(&DAT_0072fcdc,param_4);
          if ((iVar6 == 0) ||
             (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                                (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJJYZZ_0072fd40),
             cVar5 == '\0')) {
            *in_FS_OFFSET = uStack_ac;
            goto LAB_0072f9e9;
          }
        }
        else if (local_8 == 8) {
          iVar6 = FUN_004058e0(&DAT_0072fcdc,param_4);
          if ((iVar6 == 0) ||
             (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                                (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJTLZZ_0072fd20),
             cVar5 == '\0')) {
            *in_FS_OFFSET = uStack_ac;
            goto LAB_0072f9e9;
          }
        }
        else {
          if (local_8 != 0xc) goto LAB_0072f8a1;
          iVar6 = FUN_004058e0(&DAT_0072fcdc,param_4);
          if ((iVar6 == 0) ||
             (cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                                (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SDZZ_0072fce8), cVar5 == '\0'
             )) {
            *in_FS_OFFSET = uStack_ac;
            goto LAB_0072f9e9;
          }
        }
      }
      else if (local_8 == 0x8e) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_ZQ_0072fda8);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else if (local_8 == 0x91) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_QL_0072fdc0);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else {
        if (local_8 != 0x94) goto LAB_0072f8a1;
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_BH_0072fdd8);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
    }
    else if (local_8 < 0x355) {
      if (local_8 == 0x354) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_GJFYSP_0072febc);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else if (local_8 == 0x351) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_GJBJSP_0072fe5c);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else if (local_8 == 0x352) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_GJSBSP_0072fe7c);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else {
        if (local_8 != 0x353) goto LAB_0072f8a1;
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_GJXXSP_0072fe9c);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
    }
    else if (local_8 == 0x628) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SHLJS_0072fe08);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else {
      if (local_8 != 0x629) goto LAB_0072f8a1;
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SHLBS_0072fe24);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
  }
  else if (local_8 < 0x8ba) {
    if (local_8 == 0x8b9) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJQLSP_0072ff7c);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else if (local_8 < 0x7e6) {
      if (local_8 == 0x7e5) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJFYSP_0072ff3c);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else if (local_8 == 0x7e2) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJBJSP_0072fedc);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else if (local_8 == 0x7e3) {
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJSBSP_0072fefc);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
      else {
        if (local_8 != 0x7e4) goto LAB_0072f8a1;
        cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                          (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJXXSP_0072ff1c);
        if (cVar5 == '\0') {
          *in_FS_OFFSET = uStack_ac;
          goto LAB_0072f9e9;
        }
      }
    }
    else if (local_8 == 0x861) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_XXS_0072fd90);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else if (local_8 == 0x87d) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_SSJH_0072ffb8);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else {
      if (local_8 != 0x8b8) goto LAB_0072f8a1;
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_GJQLSP_0072ff5c);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
  }
  else if (local_8 < 0xb1a) {
    if (local_8 == 0xb19) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_PTWCD_0072ffd4);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else if (local_8 == 0x900) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_KJD_0072fd78);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else if (local_8 == 0x96c) {
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_HMJ_0072fd60);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
    else {
      if (local_8 != 0x9a0) goto LAB_0072f8a1;
      cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_MP_XB_XCMP_0072ff9c);
      if (cVar5 == '\0') {
        *in_FS_OFFSET = uStack_ac;
        goto LAB_0072f9e9;
      }
    }
  }
  else if (local_8 == 0xb1a) {
    cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                      (*(int **)(*(int *)puVar2 + 4),u_MP_XB_GJWCD_0072fff0);
    if (cVar5 == '\0') {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
  }
  else {
    if (local_8 != 0xb1b) {
LAB_0072f8a1:
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
    cVar5 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                      (*(int **)(*(int *)puVar2 + 4),u_MP_XB_TJWCD_0073000c);
    if (cVar5 == '\0') {
      *in_FS_OFFSET = uStack_ac;
      goto LAB_0072f9e9;
    }
  }
  if (*(int *)(param_1 + 0x5b8) < iVar3) {
    *in_FS_OFFSET = uStack_ac;
  }
  else {
    piVar1 = (int *)(param_1 + 0x5b8);
    *piVar1 = *piVar1 - iVar3;
    uVar7 = *piVar1 == 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_48 = local_c >> 0x1f;
    local_4c = local_c;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZXBExchange_00730078,
                 s_http___nc_qzone_qq_com_cgi_bin_c_0073002c);
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xa8),local_6c,&local_14,1);
    FUN_00405b74(&local_70,local_14);
    FUN_005e5b04(local_70,&local_18);
    (**(code **)(*local_18 + 0x4c))(local_18,u_ecode_0073008c,&local_74);
    FUN_00405cb0(local_74,&DAT_0073009c);
    if ((bool)uVar7) {
      local_d = 1;
      FUN_0040d0a8(local_8,&local_7c);
      FUN_0040d0a8(param_5,&local_80);
      FUN_0040d0a8(iVar3,&local_84);
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x5b8),&local_88);
      FUN_0040565c(&local_78,10);
      FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
    }
    puVar4 = puStack_a4;
    *in_FS_OFFSET = uStack_ac;
    puStack_a4 = (undefined1 *)0x72f9e9;
    FUN_00407300(&local_18,uStack_ac,puVar4);
  }
LAB_0072f9e9:
  puVar4 = puStack_98;
  *in_FS_OFFSET = uStack_a0;
  puStack_98 = &LAB_0072fa41;
  puStack_9c = (undefined1 *)0x72fa06;
  FUN_00405300(&local_88,5,puVar4);
  puStack_9c = (undefined1 *)0x72fa13;
  FUN_00405a00(&local_74,2);
  puStack_9c = (undefined1 *)0x72fa21;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x72fa29;
  FUN_00407300(&local_18);
  puStack_9c = (undefined1 *)0x72fa31;
  FUN_004052dc(&local_14);
  puStack_9c = (undefined1 *)0x72fa39;
  FUN_004052dc(&param_4);
  return;
}

