// rea decompile_all
// name: FUN_006c5a5c
// address: 0x6c5a5c
// body: available
// range: 0x6c5a5c-0x6c5c20 inclusive
// range: 0x6c5c2b-0x6c5d76 inclusive
// range: 0x6c5d93-0x6c5e42 inclusive
// range: 0x6c5e4a-0x6c5e53 inclusive
// range: 0x6c5e5e-0x6c5e79 inclusive
// range: 0x6c5e81-0x6c5eca inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5a7c (push 0x6c5ecb followed by fs-segment stack chaining); handler 0x6c5ecb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5a8a (push 0x6c5e7a followed by fs-segment stack chaining); handler 0x6c5e7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5a98 (push 0x6c5e54 followed by fs-segment stack chaining); handler 0x6c5e54 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5aed (push 0x6c5e43 followed by fs-segment stack chaining); handler 0x6c5e43 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5bac (push 0x6c5c21 followed by fs-segment stack chaining); handler 0x6c5c21 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5d11 (push 0x6c5d77 followed by fs-segment stack chaining); handler 0x6c5d77 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c5a5c(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  DWORD DVar4;
  int iVar5;
  undefined4 unaff_EBX;
  int unaff_ESI;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  undefined *puVar6;
  undefined *puVar7;
  undefined1 **ppuVar8;
  undefined1 *puVar9;
  undefined4 *puStack_58;
  char *local_54;
  undefined4 *local_50;
  int *local_4c;
  int local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  int local_3c;
  undefined4 *local_38;
  undefined1 *local_34;
  int local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_40 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 10;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_006c5ecb;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = &LAB_006c5e7a;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_38 = (undefined4 *)&LAB_006c5e54;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_3c;
  local_8 = param_1;
  if (*PTR_DAT_0078750c != '\0') {
    local_40 = (undefined1 *)0x6c5aaf;
    local_34 = (undefined1 *)((int)register0x00000010 + -4);
    local_28 = (undefined1 *)((int)register0x00000010 + -4);
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004771e4(DAT_0078da20);
    local_40 = (undefined1 *)0x6c5ac2;
    FUN_0050a03c(*(undefined4 *)(local_8 + 0x2f8),2);
    local_40 = (undefined1 *)0x6c5acd;
    FUN_006c67d8(local_8,local_8);
    *in_FS_OFFSET = local_3c;
    *in_FS_OFFSET = local_30;
    local_28 = (undefined1 *)0x6c5e81;
    local_2c = (undefined1 *)0x6c5e70;
    DVar4 = GetTickCount();
    *(DWORD *)(local_8 + 0x390) = DVar4;
    return;
  }
  *(undefined4 *)(*(int *)(param_1 + 0x334) + 0xc) = 1;
  local_44 = &LAB_006c5e43;
  local_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_48;
  if (*(int *)PTR_DAT_007872c8 == 0) {
    local_4c = (int *)0x6c5b10;
    local_40 = (undefined1 *)((int)register0x00000010 + -4);
    local_34 = (undefined1 *)((int)register0x00000010 + -4);
    local_28 = (undefined1 *)((int)register0x00000010 + -4);
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x330),*(undefined4 *)PTR_DAT_0078762c);
    local_4c = (int *)0x6c5b29;
    FUN_0042a880(*(undefined4 *)(local_8 + 0x394),*(undefined4 *)PTR_DAT_0078762c,&local_20);
    local_4c = (int *)0x6c5b39;
    FUN_00405330(local_8 + 0x37c,local_20);
    local_4c = (int *)0x6c5b50;
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x308),*(undefined4 *)(local_8 + 0x37c));
    local_4c = (int *)0x6c5b5a;
    FUN_006c770c(local_8,1);
  }
  else {
    local_4c = &local_24;
    local_50 = (undefined4 *)0x6c5b77;
    FUN_0061ceac(*(undefined4 *)PTR_DAT_007876f0,s_NewSpeedLogin_006c5ee4,&local_28);
    local_50 = (undefined4 *)0x6c5b86;
    FUN_006cccb0(PTR_DAT_006cc700,local_28,0);
    local_50 = (undefined4 *)0x6c5b9a;
    FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_pt_local_token_006c5efc,
                 (int)register0x00000010 + -0x10);
    local_1c = (undefined1 *)0x10cd;
    do {
      local_54 = &LAB_006c5c21;
      puStack_58 = (undefined4 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&puStack_58;
      *(undefined1 **)(local_8 + 0x35c) = local_1c;
      if (((uint)local_1c & 1) == 0) {
        *in_FS_OFFSET = (int)puStack_58;
      }
      else {
        local_50 = (undefined4 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(local_1c,&local_30);
        FUN_0040565c(&local_2c,4);
        FUN_006cccb0(PTR_DAT_006cc700,local_2c,s_https___xui_ptlogin2_qq_com__006c5f94);
        if (unaff_ESI != 0) {
          *in_FS_OFFSET = (int)puStack_58;
          break;
        }
        *in_FS_OFFSET = (int)puStack_58;
      }
      local_1c = (undefined1 *)((int)local_1c + 1);
    } while (local_1c != (undefined1 *)0x10d6);
    iVar5 = 0;
    do {
      iVar5 = iVar5 + 1;
      local_50 = &local_c;
      local_54 = s_https___localhost_ptlogin2_qq_co_006c5f14;
      puStack_58 = (undefined4 *)0x6c5c58;
      FUN_0040d0a8(*(undefined4 *)(local_8 + 0x35c),&local_38);
      puStack_58 = local_38;
      FUN_0040565c(&local_34,6);
      local_50 = (undefined4 *)0x6c5c8e;
      FUN_006cccb0(PTR_DAT_006cc700,local_34,s_https___xui_ptlogin2_qq_com_006c600c);
      if (3 < iVar5) break;
    } while (local_c == 0);
    if (local_c == 0) {
      local_50 = (undefined4 *)0x40040;
      local_54 = &DAT_006c6030;
      puStack_58 = *(undefined4 **)PTR_DAT_0078762c;
      puVar9 = &LAB_006c6040;
      puVar7 = &DAT_006c6054;
      puVar6 = &DAT_006c6060;
      FUN_0040565c(&local_3c,5);
      uVar3 = FUN_0040579c(local_3c);
      FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,uVar3,&DAT_006c6078,puVar6,puVar7,puVar9);
      FUN_006c5a5c(local_8);
      FUN_00404cfc();
      puVar1 = local_50;
      *in_FS_OFFSET = (int)puStack_58;
      local_50 = (undefined4 *)0x6c5d01;
      FUN_00404cfc(0,puStack_58,puVar1);
      puVar1 = local_38;
      *in_FS_OFFSET = (int)local_40;
      local_38 = (undefined4 *)&LAB_006c5ed2;
      local_3c = 0x6c5e9b;
      FUN_00405300(&local_54,3,puVar1);
      local_3c = 0x6c5ea8;
      FUN_00405a00(&local_48,2);
      local_3c = 0x6c5eb5;
      FUN_00405300(&local_40,9);
      local_3c = 0x6c5ebd;
      FUN_00407300((int)register0x00000010 + -0x18);
      local_3c = 0x6c5eca;
      FUN_00405300((int)register0x00000010 + -0x14,3);
      return;
    }
    local_54 = &LAB_006c5d77;
    puStack_58 = (undefined4 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&puStack_58;
    ppuVar8 = &local_40;
    local_50 = (undefined4 *)((int)register0x00000010 + -4);
    FUN_00582b5c(local_c,s_var_sso_get_st_uin__006c6094,&DAT_006c6088,ppuVar8,1);
    FUN_00405374(&local_c,local_40);
    FUN_00405b74(&local_44,local_c);
    FUN_005e5b04(local_44,(int)register0x00000010 + -0x18);
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_keyindex_006c60ac,&local_48);
    FUN_00405564(local_8 + 0x38c,local_48);
    puVar1 = puStack_58;
    *in_FS_OFFSET = (int)ppuVar8;
    puStack_58 = &local_c;
    FUN_0040565c(&local_4c,6,puVar1,unaff_EBX,s__pt_aid_549000912_u1_https_3A_2F_006c611c,
                 *(undefined4 *)(local_8 + 0x38c),s__keyindex__006c6108,
                 *(undefined4 *)PTR_DAT_0078762c,s_https___ssl_ptlogin2_qq_com_jump_006c60d4);
    piVar2 = local_4c;
    local_4c = (int *)0x6c5dd5;
    FUN_006cccb0(PTR_DAT_006cc700,piVar2,0);
    local_4c = (int *)0x6c5de9;
    FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,&DAT_006c6194,&local_50);
    local_4c = (int *)0x6c5df6;
    FUN_00405330(PTR_DAT_00787418,local_50);
    local_4c = (int *)0x6c5e03;
    FUN_006e4e5c(PTR_DAT_006cc700,&local_54);
    local_4c = (int *)0x6c5e15;
    FUN_004055e8(PTR_DAT_00787348,s_g_tk__006c61a4,local_54);
    local_4c = (int *)0x6c5e27;
    FUN_00405330(PTR_DAT_007872c8,*(undefined4 *)PTR_DAT_0078762c);
  }
  *in_FS_OFFSET = local_48;
  *(undefined4 *)(*(int *)(local_8 + 0x334) + 0xc) = 0;
  return;
}

