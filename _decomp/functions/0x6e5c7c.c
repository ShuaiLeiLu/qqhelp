// rea decompile_all
// name: FUN_006e5c7c
// address: 0x6e5c7c
// body: available
// range: 0x6e5c7c-0x6e5fe4 inclusive
// range: 0x6e5fef-0x6e6009 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e5c9e (push 0x6e600a followed by fs-segment stack chaining); handler 0x6e600a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e5cac (push 0x6e5fe5 followed by fs-segment stack chaining); handler 0x6e5fe5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e5c7c(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined1 *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined1 *local_58;
  undefined4 local_54;
  undefined1 *local_50;
  undefined4 local_4c;
  undefined1 *local_48;
  undefined4 local_44;
  undefined1 *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 0xd;
  do {
    local_8 = (undefined1 *)0x0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = &LAB_006e600a;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_006e5fe5;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (((DAT_0078da7c != 0) &&
      (puVar1 = (undefined1 *)((int)register0x00000010 + -4),
      puVar2 = (undefined1 *)((int)register0x00000010 + -4), *(int *)PTR_DAT_007871bc != 0)) &&
     (uVar5 = *(int *)(*(int *)PTR_DAT_007871bc + 0x394) == 0,
     puVar1 = (undefined1 *)((int)register0x00000010 + -4),
     puVar2 = (undefined1 *)((int)register0x00000010 + -4), !(bool)uVar5)) {
    local_34 = (undefined1 *)0x6e5ce9;
    FUN_0061ceac(DAT_0078da7c,&DAT_006e6020,&local_8);
    local_34 = local_8;
    local_38 = 0x6e5d00;
    FUN_004055e8((int)register0x00000010 + -0x10,DAT_0078da6c,&DAT_006e6020);
    local_38 = 0x6e5d18;
    FUN_0042a880(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),unaff_EBX,&local_c);
    puVar1 = local_34;
    local_34 = (undefined1 *)0x6e5d21;
    FUN_004056e8(puVar1,local_c);
    if (!(bool)uVar5) {
      local_34 = (undefined1 *)0x6e5d32;
      FUN_0061ceac(DAT_0078da7c,&DAT_006e6020,(int)register0x00000010 + -0x14);
      local_38 = 0x6e5d49;
      local_34 = unaff_ESI;
      FUN_004055e8((int)register0x00000010 + -0x18,DAT_0078da6c,&DAT_006e6020);
      puVar1 = local_34;
      local_34 = (undefined1 *)0x6e5d5f;
      FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),unaff_EDI,puVar1);
      local_34 = (undefined1 *)0x6e5d6b;
      FUN_006c6f40(*(undefined4 *)PTR_DAT_007871bc);
    }
    local_34 = (undefined1 *)0x6e5d7a;
    FUN_0061ceac(DAT_0078da7c,&DAT_006e6030,&local_1c);
    local_34 = local_1c;
    local_38 = 0x6e5d91;
    FUN_004055e8(&local_24,DAT_0078da6c,&DAT_006e6030);
    local_38 = 0x6e5da9;
    FUN_0042a880(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_24,&local_20);
    puVar1 = local_34;
    local_34 = (undefined1 *)0x6e5db2;
    FUN_004056e8(puVar1,local_20);
    if ((bool)uVar5) {
      local_34 = (undefined1 *)0x6e5dc7;
      FUN_0061ceac(DAT_0078da7c,s_openid_006e6040,&local_28);
      local_34 = local_28;
      local_38 = 0x6e5dde;
      FUN_004055e8(&local_30,DAT_0078da6c,s_openid_006e6040);
      local_38 = 0x6e5df6;
      FUN_0042a880(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_30,&local_2c);
      puVar1 = local_34;
      local_34 = (undefined1 *)0x6e5dff;
      FUN_004056e8(puVar1,local_2c);
      if ((bool)uVar5) {
        local_34 = (undefined1 *)0x6e5e10;
        FUN_0061ceac(DAT_0078da7c,s_token_006e6050,&local_34);
        local_38 = 0x6e5e27;
        FUN_004055e8(&local_3c,DAT_0078da6c,s_token_006e6050);
        local_38 = 0x6e5e3f;
        FUN_0042a880(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_3c,&local_38);
        puVar1 = local_34;
        local_34 = (undefined1 *)0x6e5e48;
        FUN_004056e8(puVar1,local_38);
        puVar1 = local_28;
        puVar2 = local_1c;
        if ((bool)uVar5) goto LAB_006e5f45;
      }
    }
    local_34 = (undefined1 *)0x6e5e5d;
    FUN_0061ceac(DAT_0078da7c,&DAT_006e6030,&local_40);
    local_34 = local_40;
    local_38 = 0x6e5e74;
    FUN_004055e8(&local_44,DAT_0078da6c,&DAT_006e6030);
    puVar1 = local_34;
    local_34 = (undefined1 *)0x6e5e8a;
    FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_44,puVar1);
    local_34 = (undefined1 *)0x6e5e99;
    FUN_0061ceac(DAT_0078da7c,s_openid_006e6040,&local_48);
    local_34 = local_48;
    local_38 = 0x6e5eb0;
    FUN_004055e8(&local_4c,DAT_0078da6c,s_openid_006e6040);
    puVar1 = local_34;
    local_34 = (undefined1 *)0x6e5ec6;
    FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_4c,puVar1);
    local_34 = (undefined1 *)0x6e5ed5;
    FUN_0061ceac(DAT_0078da7c,s_token_006e6050,&local_50);
    local_34 = local_50;
    local_38 = 0x6e5eec;
    FUN_004055e8(&local_54,DAT_0078da6c,s_token_006e6050);
    puVar1 = local_34;
    local_34 = (undefined1 *)0x6e5f02;
    FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_54,puVar1);
    local_34 = (undefined1 *)0x6e5f0c;
    FUN_0042a4a4(DAT_0078da7c,&local_58);
    local_34 = local_58;
    local_38 = 0x6e5f23;
    FUN_004055e8(&local_5c,DAT_0078da6c,s_cookie_006e6060);
    puVar1 = local_34;
    local_34 = (undefined1 *)0x6e5f39;
    FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_007871bc + 0x394),local_5c,puVar1);
    local_34 = (undefined1 *)0x6e5f45;
    FUN_006c6f40(*(undefined4 *)PTR_DAT_007871bc);
    puVar1 = local_28;
    puVar2 = local_1c;
  }
LAB_006e5f45:
  local_1c = puVar2;
  local_28 = puVar1;
  if ((DAT_0078da80 != 0) && (DAT_0078da7c != 0)) {
    local_34 = (undefined1 *)0x6e5f6d;
    FUN_0061ceac(DAT_0078da80,s_ModNum_006e6070,&local_60);
    local_34 = (undefined1 *)0x6e5f77;
    uVar3 = FUN_0040d250(local_60,0);
    *(undefined4 *)PTR_DAT_00786b9c = uVar3;
    local_34 = (undefined1 *)0x6e5f91;
    FUN_0061ceac(DAT_0078da80,&DAT_006e6080,&local_64);
    local_34 = (undefined1 *)0x6e5f9b;
    uVar3 = FUN_0040d250(local_64,0);
    *(undefined4 *)PTR_DAT_00787314 = uVar3;
    local_34 = (undefined1 *)0x6e5fb2;
    FUN_0061ceac(DAT_0078da7c,&DAT_006e6030,&local_68);
    local_34 = (undefined1 *)0x6e5fbf;
    FUN_00405330(&DAT_0078da88,local_68);
    local_34 = (undefined1 *)0x6e5fce;
    FUN_0061ceac(DAT_0078da7c,s_verifysession_006e6090,&local_6c);
    local_34 = (undefined1 *)0x6e5fdb;
    FUN_00405330(&DAT_0078dac0,local_6c);
  }
  puVar1 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006e6011;
  local_20 = (undefined1 *)0x6e6009;
  FUN_00405300(&local_6c,0x1a,puVar1);
  return;
}

