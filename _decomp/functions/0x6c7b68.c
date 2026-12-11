// rea decompile_all
// name: FUN_006c7b68
// address: 0x6c7b68
// body: available
// range: 0x6c7b68-0x6c7d55 inclusive
// range: 0x6c7d60-0x6c7da9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c7b88 (push 0x6c7daa followed by fs-segment stack chaining); handler 0x6c7daa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c7b9a (push 0x6c7d56 followed by fs-segment stack chaining); handler 0x6c7d56 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c7b68(int param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  int *unaff_EBX;
  int unaff_ESI;
  int iVar4;
  int unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 *local_38;
  undefined4 local_34;
  undefined4 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 7;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006c7daa;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  uStack_8 = 0;
  local_30 = (undefined4 *)&LAB_006c7d56;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined4 *)0x6c7ba4;
  FUN_006ca71c(param_1);
  local_38 = (undefined4 *)0x6c7bb1;
  FUN_0045a0d0(*(undefined4 *)(param_1 + 0x358),1);
  local_38 = (undefined4 *)0x6c7bc5;
  FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,&DAT_006c7dc4,(int)register0x00000010 + -0x18);
  if (unaff_ESI == 0) {
    local_38 = (undefined4 *)0x6c7bdf;
    FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_openid_006c7dd4,(int)register0x00000010 + -0x1c);
    if (unaff_EDI == 0) {
      local_38 = (undefined4 *)0x6c7bf9;
      FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_token_006c7de4,&local_20);
      if (local_20 == (undefined1 *)0x0) {
        *in_FS_OFFSET = local_34;
        goto LAB_006c7d60;
      }
    }
  }
  local_38 = (undefined4 *)0x6c7c19;
  FUN_006e4e5c(PTR_DAT_006cc700,&local_24);
  local_38 = (undefined4 *)0x6c7c2b;
  FUN_004055e8(PTR_DAT_00787348,s_g_tk__006c7df4,local_24);
  local_38 = (undefined4 *)0x6c7c38;
  FUN_00405374(&local_10,s_https___nc_qzone_qq_com_cgi_bin__006c7e04);
  local_38 = &local_c;
  uVar5 = 1;
  local_3c = 0x6c7c4b;
  FUN_006cccb0(PTR_DAT_006cc700,local_10);
  local_3c = 0x6c7c56;
  FUN_00405b74(&local_28,local_c);
  local_3c = 0x6c7c61;
  FUN_005e5b04(local_28,(int)register0x00000010 + -0x14);
  local_3c = 0x6c7c71;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_006c7e48,&local_2c);
  local_38 = (undefined4 *)0x6c7c7e;
  FUN_00405cb0(local_2c,&DAT_006c7e58);
  if ((bool)uVar5) {
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    local_38 = (undefined4 *)0x6c7c94;
    FUN_00405330(param_1 + 0x370,&DAT_006c7e64);
  }
  else {
    local_38 = (undefined4 *)0x6c7ca5;
    (**(code **)(**(int **)PTR_DAT_00786504 + 0x44))();
    local_38 = (undefined4 *)0x6c7cb0;
    iVar3 = (**(code **)(**(int **)(param_1 + 900) + 0x14))();
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        local_38 = (undefined4 *)0x6c7cca;
        FUN_0042a698(*(undefined4 *)(param_1 + 900),iVar4,&local_34);
        local_38 = (undefined4 *)0x6c7cdb;
        FUN_0042a880(*(undefined4 *)(param_1 + 900),local_34,&local_30);
        local_38 = local_30;
        local_3c = 0x6c7cef;
        FUN_0042a698(*(undefined4 *)(param_1 + 900),iVar4,&local_38);
        puVar1 = local_38;
        local_38 = (undefined4 *)0x6c7cff;
        FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,puVar1,puVar1);
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    local_38 = (undefined4 *)0x6c7d18;
    FUN_004055e8(&local_40,*(undefined4 *)PTR_DAT_0078762c,&LAB_006c7e70);
    local_38 = (undefined4 *)0x6c7d29;
    FUN_0042a880(*(undefined4 *)(param_1 + 0x394),local_40,&local_3c);
    local_38 = (undefined4 *)0x6c7d3d;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,&LAB_006c7e70,local_3c);
    local_38 = (undefined4 *)0x6c7d48;
    FUN_004052dc(param_1 + 0x370);
    uStack_8 = uStack_8 & 0xffffff;
  }
  *in_FS_OFFSET = local_34;
LAB_006c7d60:
  puVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006c7db1;
  local_24 = (undefined1 *)0x6c7d7a;
  FUN_00405300(&local_40,5,puVar2);
  local_24 = (undefined1 *)0x6c7d87;
  FUN_00405a00(&local_2c,2);
  local_24 = (undefined1 *)0x6c7d94;
  FUN_00405300(&local_24,4);
  local_24 = (undefined1 *)0x6c7d9c;
  FUN_00407300((int)register0x00000010 + -0x14);
  local_24 = (undefined1 *)0x6c7da9;
  FUN_00405300(&local_10,2);
  return;
}

