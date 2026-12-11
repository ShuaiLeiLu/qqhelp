// rea decompile_all
// name: FUN_006e9f10
// address: 0x6e9f10
// body: available
// range: 0x6e9f10-0x6ea04c inclusive
// range: 0x6ea0b4-0x6ea0db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9f30 (push 0x6ea0dc followed by fs-segment stack chaining); handler 0x6ea0dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9f3e (push 0x6ea0aa followed by fs-segment stack chaining); handler 0x6ea0aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9ff2 (push 0x6ea04d followed by fs-segment stack chaining); handler 0x6ea04d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e9f10(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uStack_4e;
  undefined *puVar6;
  undefined4 uVar7;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *local_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 6;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_20 = &LAB_006ea0dc;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uVar4 = 1;
  local_2c = &LAB_006ea0aa;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_34 = (undefined1 *)0x6e9f4e;
  local_8 = param_1;
  FUN_00403394(1,(int)register0x00000010 + -0x18);
  local_34 = (undefined1 *)0x6e9f5b;
  FUN_004056e8(unaff_EDI,s_Notice_006ea0f4);
  puVar1 = local_1c;
  if ((bool)uVar4) {
    *in_FS_OFFSET = uStack_30;
    *in_FS_OFFSET = local_24;
    local_1c = &LAB_006ea0e3;
    local_20 = (undefined1 *)0x6ea0ce;
    FUN_00405300(&local_34,8,puVar1);
    local_20 = (undefined1 *)0x6ea0db;
    FUN_00405300((int)register0x00000010 + -0x10,2);
    return;
  }
  if (DAT_0078dad0 == '\0') {
    local_34 = (undefined1 *)0x6e9f9f;
    FUN_00433a84(DAT_0078da30,&local_20);
    local_34 = (undefined1 *)0x6e9faf;
    FUN_004055e8(&local_c,s_http____006ea104,local_20);
  }
  else {
    local_34 = (undefined1 *)0x6e9f80;
    FUN_00433a84(DAT_0078da34,&local_1c);
    local_34 = (undefined1 *)0x6e9f90;
    FUN_004055e8(&local_c,s_http____006ea104,local_1c);
  }
  local_34 = (undefined1 *)0x6e9fbc;
  FUN_00433a84(s_L2xvZ2luLnBocD9pZD1h_006ea114,&local_24);
  local_34 = (undefined1 *)0x6e9fc7;
  FUN_004055a4(&local_c,local_24);
  local_34 = (undefined1 *)0x6e9fd8;
  FUN_0061cf28(DAT_0078da80,s_collect_006ea134,0);
  local_34 = (undefined1 *)0x6e9fe4;
  uVar2 = FUN_0040437c(PTR_PTR_00426744,1);
  puStack_38 = &LAB_006ea04d;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  uVar7 = 0;
  iVar3 = (int)register0x00000010 + -0x10;
  puVar6 = &DAT_006ea144;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00403ae8();
  FUN_0040f778(&local_2c);
  uVar5 = SUB42(local_2c,0);
  uStack_4e = (undefined2)((uint)local_2c >> 0x10);
  FUN_0040565c(&local_28,3);
  FUN_006cd3e4(PTR_DAT_006cc700,local_28,uVar2,uVar5,puVar6,local_c,iVar3,uVar7);
  *in_FS_OFFSET = CONCAT22(uStack_4e,uVar5);
  FUN_004043ac(uVar2,CONCAT22(uStack_4e,uVar5),local_c,&DAT_006ea054);
  return;
}

