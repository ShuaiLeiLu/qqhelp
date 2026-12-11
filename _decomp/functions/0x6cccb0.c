// rea decompile_all
// name: FUN_006cccb0
// address: 0x6cccb0
// body: available
// range: 0x6cccb0-0x6cd070 inclusive
// range: 0x6cd08d-0x6cd096 inclusive
// range: 0x6cd0a1-0x6cd0c8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ccceb (push 0x6cd0c9 followed by fs-segment stack chaining); handler 0x6cd0c9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ccd0d (push 0x6cd097 followed by fs-segment stack chaining); handler 0x6cd097 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ccd23 (push 0x6cd071 followed by fs-segment stack chaining); handler 0x6cd071 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006cccb0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  int iVar5;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar4 = 6;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_10 = 0;
  local_24 = (undefined1 *)0x6cccd8;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  local_24 = (undefined1 *)0x6ccce0;
  FUN_0040578c(local_10);
  local_28 = &LAB_006cd0c9;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_30 = (undefined1 *)0x6cccf6;
  local_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_4);
  iVar5 = 0;
  local_34 = &LAB_006cd097;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  local_3c = (undefined1 *)0x6ccd15;
  local_30 = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = FUN_0061d548();
  puStack_40 = &LAB_006cd071;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(iVar4 + 0x38,local_c);
  FUN_0061df94(iVar4,local_10);
  *(undefined1 *)(iVar4 + 0x48) = 1;
  iVar2 = FUN_004058e0(s_ptlogin_006cd0e4,*(undefined4 *)(iVar4 + 0x38));
  if (0 < iVar2) {
    *(undefined1 *)(iVar4 + 0x48) = 0;
  }
  FUN_00405330(iVar4 + 0x4c,DAT_0078dab8);
  *(undefined4 *)(iVar4 + 0x50) = DAT_0078dabc;
  iVar2 = FUN_004058e0(s_localhost_006cd0f4,local_c);
  if (0 < iVar2) {
    iVar5 = 3;
    *(undefined4 *)(iVar4 + 0x60) = 30000;
    *(undefined4 *)(iVar4 + 0x5c) = 30000;
  }
  iVar2 = FUN_004058e0(s_login_php_006cd108,local_c);
  if (iVar2 < 1) {
    iVar2 = FUN_004058e0(s_r_qzone_qq_com_006cd11c,local_c);
    if (0 < iVar2) goto LAB_006ccdcc;
    *(undefined4 *)(iVar4 + 0x3c) = DAT_0078da7c;
  }
  else {
LAB_006ccdcc:
    iVar2 = FUN_004058e0(s_login_php_006cd108,local_c);
    if (0 < iVar2) {
      iVar5 = 3;
    }
    *(undefined4 *)(iVar4 + 0x60) = 1000;
    *(undefined4 *)(iVar4 + 0x5c) = 1000;
    FUN_0061cf28(DAT_0078da80,&PTR_u_HAN__00736560_1_006cd134,0);
    FUN_0061cf28(DAT_0078da80,s_collect_006cd140,0);
    *(undefined4 *)(iVar4 + 0x3c) = DAT_0078da80;
  }
  FUN_0061e394(iVar4);
  iVar2 = *(int *)(iVar4 + 0x24);
  FUN_006e5c7c(local_8);
  if (iVar2 == 200) {
    FUN_0061d6b4(iVar4,param_4);
LAB_006ccf83:
    puVar1 = local_3c;
    *in_FS_OFFSET = uStack_44;
    local_3c = &DAT_006cd07b;
    if (*(int *)(iVar4 + 0x28) != 0) {
      puStack_40 = (undefined1 *)0x1;
      uStack_44 = 0x6ccfa6;
      FUN_0040d0a8(iVar5,&local_2c,puVar1);
      uStack_44 = local_2c;
      FUN_0040d0a8(iVar2,&local_30);
      FUN_0040565c(&local_28,7);
      puStack_40 = (undefined1 *)0x6ccfed;
      FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,local_28,0);
    }
    puStack_40 = (undefined1 *)0x6ccff5;
    FUN_0061d554(iVar4);
    if (*param_4 == 0) {
      puStack_40 = (undefined1 *)0x6cd00d;
      iVar3 = FUN_004058e0(s_openplat_006cd1c8,local_c);
      if ((iVar3 == 0) && (*(char *)(iVar4 + 0x48) != '\0')) {
        puStack_40 = (undefined1 *)0x1;
        uStack_44 = 0x6cd027;
        FUN_0040d0a8(iVar5 + 1,&local_38);
        uStack_44 = local_38;
        FUN_0040d0a8(iVar2,&local_3c);
        FUN_0040565c(&local_34,5);
        puStack_40 = (undefined1 *)0x6cd063;
        FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,local_34,0);
      }
      puStack_40 = (undefined1 *)0x6cd070;
      FUN_006ccbd0(local_8,500);
    }
    return;
  }
  FUN_004052dc(param_4);
  if (((iVar2 == 0x12d) || (iVar2 == 0x12e)) && (*(char *)(iVar4 + 0x48) == '\0')) {
    FUN_0040d0a8(iVar5,&local_24);
    FUN_005e357c(*(undefined4 *)(iVar4 + 0x10));
    FUN_0040565c((int)register0x00000010 + -0x20,3);
    FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,unaff_EDI,0);
  }
  if (((iVar2 != 0x12e) && (iVar2 != 0x12d)) && (iVar2 != 500)) goto LAB_006ccf83;
  if (iVar2 == 0x12e) {
    iVar2 = FUN_004058e0(s_ptlogin_006cd0e4,*(undefined4 *)(iVar4 + 0x38));
    if (iVar2 < 1) goto LAB_006ccefd;
  }
  else {
LAB_006ccefd:
    iVar2 = FUN_005e357c(*(undefined4 *)(iVar4 + 0x10));
    iVar2 = FUN_004058e0(s_https_006cd16c,*(undefined4 *)(iVar2 + 0x90));
    if (iVar2 < 1) {
      FUN_00404cfc();
      *in_FS_OFFSET = local_38;
      goto LAB_006cd0a1;
    }
  }
  iVar2 = FUN_005e357c(*(undefined4 *)(iVar4 + 0x10));
  iVar2 = FUN_004058e0(s_loginsucc_html_para_izone_006cd17c,*(undefined4 *)(iVar2 + 0x90));
  if (iVar2 == 0) {
    iVar4 = FUN_005e357c(*(undefined4 *)(iVar4 + 0x10));
    FUN_006cccb0(PTR_DAT_006cc700,*(undefined4 *)(iVar4 + 0x90),0,param_4);
  }
  FUN_00404cfc();
  *in_FS_OFFSET = local_38;
LAB_006cd0a1:
  puVar1 = local_24;
  *in_FS_OFFSET = local_2c;
  local_24 = &LAB_006cd0d0;
  local_28 = (undefined1 *)0x6cd0bb;
  FUN_00405300(&local_3c,8,puVar1);
  local_28 = (undefined1 *)0x6cd0c8;
  FUN_00405300(&local_10,2);
  return;
}

