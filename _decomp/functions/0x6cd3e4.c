// rea decompile_all
// name: FUN_006cd3e4
// address: 0x6cd3e4
// body: available
// range: 0x6cd3e4-0x6cd91b inclusive
// range: 0x6cd93e-0x6cd947 inclusive
// range: 0x6cd952-0x6cd9a6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cd41e (push 0x6cd9a7 followed by fs-segment stack chaining); handler 0x6cd9a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cd448 (push 0x6cd948 followed by fs-segment stack chaining); handler 0x6cd948 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cd45e (push 0x6cd91c followed by fs-segment stack chaining); handler 0x6cd91c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006cd3e4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
                 undefined4 param_5)

{
  char *pcVar1;
  undefined1 *puVar2;
  undefined1 **ppuVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined1 **local_60;
  undefined4 local_5c;
  undefined1 *local_58;
  undefined1 **local_54;
  undefined4 local_50;
  int *local_4c;
  undefined1 **local_48;
  char *local_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 **local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int iVar8;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar6 = 0xb;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  UNLOCK();
  local_20 = (undefined1 *)0x6cd40b;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  local_20 = (undefined1 *)0x6cd413;
  FUN_0040578c(param_5);
  local_24 = &LAB_006cd9a7;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined1 **)0x6cd429;
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_4);
  iVar8 = 0;
  local_2c = (undefined1 **)0x6cd43d;
  FUN_00407300(&local_20);
  local_30 = &LAB_006cd948;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined1 *)0x6cd450;
  local_2c = (undefined1 **)((int)register0x00000010 + -4);
  iVar6 = FUN_0061d548();
  local_3c = &LAB_006cd91c;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = (char *)0x6cd46f;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(iVar6 + 0x38,local_c);
  local_44 = (char *)0x6cd47a;
  FUN_0061df94(iVar6,param_5);
  local_44 = (char *)0x6cd48b;
  FUN_00405330(iVar6 + 0x4c,DAT_0078dab8);
  *(undefined4 *)(iVar6 + 0x50) = DAT_0078dabc;
  local_44 = (char *)0x6cd4a4;
  iVar4 = FUN_004058e0(s_login_php_006cd9c0,local_c);
  if (iVar4 < 1) {
    *(undefined4 *)(iVar6 + 0x3c) = DAT_0078da7c;
  }
  else {
    iVar8 = 3;
    *(undefined4 *)(iVar6 + 0x60) = 1000;
    *(undefined4 *)(iVar6 + 0x5c) = 1000;
    local_44 = (char *)0x6cd4d4;
    FUN_0061cf28(DAT_0078da80,&PTR_u_HAN__00736560_1_006cd9d4,0);
    local_44 = (char *)0x6cd4e5;
    FUN_0061cf28(DAT_0078da80,s_collect_006cd9e0,0);
    *(undefined4 *)(iVar6 + 0x3c) = DAT_0078da80;
    *(undefined1 *)(iVar6 + 0x48) = 0;
  }
  local_44 = (char *)0x6cd514;
  (**(code **)(**(int **)(iVar6 + 0x30) + 8))(*(int **)(iVar6 + 0x30),0);
  local_44 = (char *)0x6cd51c;
  FUN_0061e39c(iVar6);
  iVar4 = *(int *)(iVar6 + 0x24);
  local_44 = (char *)0x6cd52d;
  FUN_006e5c7c(local_8);
  if (iVar4 == 200) {
    local_44 = (char *)0x6cd68d;
    FUN_0061d6b4(iVar6,&local_24);
    local_44 = (char *)0x6cd698;
    FUN_00405330(param_4,local_24);
    local_44 = (char *)0x6cd6a5;
    FUN_00405b74(&local_34,*param_4);
    local_44 = (char *)0x6cd6b0;
    FUN_005e5b04(local_34,&local_20);
    if (local_20 == (undefined1 *)0x0) {
      local_44 = (char *)0x6cd6c7;
      FUN_004076ec(*param_4,&local_38);
      bVar7 = true;
      local_44 = (char *)0x6cd6d1;
      FUN_00405cb0(local_38);
      if (bVar7) {
        local_44 = (char *)0x6cd6ff;
        FUN_006cca4c(PTR_DAT_006cc700,*param_4,&local_40);
        bVar7 = true;
        local_44 = (char *)0x6cd709;
        FUN_00405cb0(local_40);
        if (!bVar7) {
          local_44 = (char *)0x6cd71d;
          FUN_006cca4c(PTR_DAT_006cc700,*param_4,&local_44);
          pcVar1 = local_44;
          local_44 = (char *)0x6cd728;
          FUN_00405564(param_4,pcVar1);
        }
      }
      else {
        local_44 = (char *)0x6cd6e0;
        FUN_004076ec(*param_4,&local_3c);
        local_44 = (char *)0x6cd6eb;
        FUN_00405564(param_4,local_3c);
      }
      local_44 = (char *)0x6cd735;
      FUN_00405b74(&local_48,*param_4);
      local_44 = (char *)0x6cd740;
      FUN_005e5b04(local_48,&local_20);
    }
LAB_006cd740:
    puVar2 = local_38;
    *in_FS_OFFSET = local_40;
    local_38 = &DAT_006cd926;
    if (*(int *)(iVar6 + 0x28) != 0) {
      local_3c = (undefined1 *)0x1;
      local_40 = 0x6cd767;
      FUN_0040d0a8(iVar8,&local_50,puVar2);
      local_40 = local_50;
      local_44 = s_PostURL__006cda74;
      local_48 = (undefined1 **)0x6cd77a;
      FUN_0040d0a8(iVar4,&local_54);
      local_48 = local_54;
      local_4c = (int *)&DAT_006cda88;
      local_50 = local_c;
      local_54 = (undefined1 **)&DAT_006cda94;
      local_58 = *(undefined1 **)(iVar6 + 0x28);
      local_5c = 0x6cd79d;
      FUN_0040565c(&local_4c,7);
      local_3c = (undefined1 *)0x6cd7ae;
      FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,local_4c,0);
      local_3c = (undefined1 *)0x6cd7be;
      iVar5 = FUN_004058e0(s_11004_006cdaa0,*(undefined4 *)(iVar6 + 0x28));
      if (0 < iVar5) {
        local_3c = (undefined1 *)0x6cd7cf;
        iVar5 = FUN_004058e0(s_https_____006cdab0,local_c);
        if (0 < iVar5) {
          local_3c = (undefined1 *)0x6cd7e0;
          FUN_00405330(param_4,s_11004_006cdaa0);
          iVar8 = 3;
        }
      }
      local_3c = (undefined1 *)0x6cd7f7;
      iVar5 = FUN_004058e0(s_11001_006cdac4,*(undefined4 *)(iVar6 + 0x28));
      if (0 < iVar5) {
        local_3c = (undefined1 *)0x6cd808;
        iVar5 = FUN_004058e0(s_https_____006cdab0,local_c);
        if (0 < iVar5) {
          local_3c = (undefined1 *)0x6cd819;
          FUN_00405330(param_4,s_11001_006cdac4);
          iVar8 = 3;
        }
      }
      local_3c = (undefined1 *)0x6cd830;
      iVar5 = FUN_004058e0(s_10047_006cdad4,*(undefined4 *)(iVar6 + 0x28));
      if (0 < iVar5) {
        local_3c = (undefined1 *)0x6cd841;
        iVar5 = FUN_004058e0(s_https_____006cdab0,local_c);
        if (0 < iVar5) {
          local_3c = (undefined1 *)0x6cd852;
          FUN_00405330(param_4,s_10047_006cdad4);
          iVar8 = 3;
        }
      }
      local_3c = (undefined1 *)0x6cd869;
      iVar5 = FUN_004058e0(s_Connect_timed_out__006cdae4,*(undefined4 *)(iVar6 + 0x28));
      if (0 < iVar5) {
        local_3c = (undefined1 *)0x6cd87a;
        iVar5 = FUN_004058e0(s_cap_union_new_verify_006cdb00,local_c);
        if (0 < iVar5) {
          local_3c = (undefined1 *)0x6cd88b;
          FUN_00405330(param_4,s_11005_006cdb20);
          iVar8 = 3;
        }
      }
    }
    local_3c = (undefined1 *)0x6cd89a;
    FUN_0061d554(iVar6);
    if (*param_4 == 0) {
      local_3c = (undefined1 *)0x1;
      local_40 = 0x6cd8b2;
      FUN_0040d0a8(iVar8 + 1,&local_5c);
      local_40 = local_5c;
      local_44 = &LAB_006cdb30;
      local_48 = (undefined1 **)0x6cd8c5;
      FUN_0040d0a8(iVar4,&local_60);
      local_48 = local_60;
      local_4c = (int *)&DAT_006cda88;
      local_50 = local_c;
      local_54 = (undefined1 **)&DAT_006cda94;
      local_58 = local_24;
      local_5c = 0x6cd8e5;
      FUN_0040565c(&local_58,7);
      local_5c = 0x6cd8f6;
      FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,local_58,0);
      local_5c = 0x6cd903;
      FUN_004058e0(s_exchange_act_1067003_006cdb44,local_c);
      local_5c = 0x6cd91b;
      FUN_006ccbd0(local_8,500);
    }
    return;
  }
  local_44 = (char *)0x6cd542;
  FUN_004052dc(param_4);
  if (((iVar4 == 0x12d) || (iVar4 == 0x12e)) && (*(char *)(iVar6 + 0x48) == '\0')) {
    local_44 = (char *)0x1;
    local_48 = (undefined1 **)0x6cd56a;
    FUN_0040d0a8(iVar8,&local_2c);
    local_48 = local_2c;
    local_4c = (int *)s_URL_Redirect_to__006cd9f0;
    local_50 = 0x6cd57d;
    iVar5 = FUN_005e357c(*(undefined4 *)(iVar6 + 0x10));
    local_50 = *(undefined4 *)(iVar5 + 0x90);
    local_54 = (undefined1 **)0x6cd590;
    FUN_0040565c(&local_28,3);
    local_44 = (char *)0x6cd5a1;
    FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,local_28,0);
  }
  if (((iVar4 != 0x12e) && (iVar4 != 0x12d)) && ((iVar4 != 500 && (iVar4 != 0x1f5))))
  goto LAB_006cd740;
  if (iVar4 == 0x12e) {
    local_44 = (char *)0x6cd5e2;
    iVar4 = FUN_004058e0(s_ptlogin_006cda0c,*(undefined4 *)(iVar6 + 0x38));
    if (iVar4 < 1) goto LAB_006cd5e6;
  }
  else {
LAB_006cd5e6:
    local_44 = (char *)0x6cd5f1;
    iVar4 = FUN_005e357c(*(undefined4 *)(iVar6 + 0x10));
    local_44 = (char *)0x6cd601;
    iVar4 = FUN_004058e0(s_https_006cda1c,*(undefined4 *)(iVar4 + 0x90));
    if (iVar4 < 1) {
      local_44 = (char *)0x6cd678;
      FUN_00405330(param_4,&DAT_006cda50);
      local_44 = (char *)0x6cd67d;
      FUN_00404cfc();
      ppuVar3 = local_2c;
      *in_FS_OFFSET = local_34;
      local_2c = (undefined1 **)0x6cd95a;
      FUN_00407300(&local_20,local_34,ppuVar3);
      goto LAB_006cd95a;
    }
  }
  local_44 = (char *)0x1;
  local_48 = &local_30;
  local_4c = (int *)0x6cd616;
  iVar4 = FUN_005e357c(*(undefined4 *)(iVar6 + 0x10));
  local_4c = (int *)0x6cd62b;
  FUN_00582b5c(*(undefined4 *)(iVar4 + 0x90),s__access_token__006cda38,&DAT_006cda2c);
  local_4c = (int *)0x6cd638;
  FUN_00405330(&DAT_0078da74,local_30);
  local_4c = param_4;
  local_50 = 0x6cd647;
  iVar6 = FUN_005e357c(*(undefined4 *)(iVar6 + 0x10));
  local_50 = 0x6cd659;
  FUN_006cccb0(PTR_DAT_006cc700,*(undefined4 *)(iVar6 + 0x90),0);
  local_50 = 0x6cd65e;
  FUN_00404cfc();
  *in_FS_OFFSET = local_40;
LAB_006cd95a:
  puVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006cd9ae;
  local_24 = (undefined1 *)0x6cd974;
  FUN_00405300(&local_60,6,puVar2);
  local_24 = (undefined1 *)0x6cd981;
  FUN_00405a00(&local_48,6);
  local_24 = (undefined1 *)0x6cd98e;
  FUN_00405300(&local_30,4);
  local_24 = (undefined1 *)0x6cd996;
  FUN_00407300(&local_20);
  local_24 = (undefined1 *)0x6cd99e;
  FUN_004052dc(&local_c);
  local_24 = (undefined1 *)0x6cd9a6;
  FUN_004052dc(&param_5);
  return;
}

