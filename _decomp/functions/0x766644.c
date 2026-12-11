// rea decompile_all
// name: FUN_00766644
// address: 0x766644
// body: available
// range: 0x766644-0x76673d inclusive
// range: 0x766e1d-0x766e69 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x766665 (push 0x766e6a followed by fs-segment stack chaining); handler 0x766e6a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x766681 (push 0x766e04 followed by fs-segment stack chaining); handler 0x766e04 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7666c7 (push 0x76674f followed by fs-segment stack chaining); handler 0x76674f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7666d5 (push 0x76673e followed by fs-segment stack chaining); handler 0x76673e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00766644(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_e [2];
  undefined1 local_c [4];
  undefined4 local_8;
  
  local_20 = local_c + 8;
  puStack_2c = local_c + 8;
  iVar2 = 5;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_24 = &LAB_00766e6a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_1;
  if (*(int *)PTR_DAT_0078692c == 0) {
    *in_FS_OFFSET = uStack_28;
    local_20 = &LAB_00766e71;
    local_24 = (undefined1 *)0x766e37;
    FUN_00405a00(&local_30,3,local_c + 8);
    local_24 = (undefined1 *)0x766e3f;
    FUN_004052dc(&local_24);
    local_24 = (undefined1 *)0x766e4c;
    FUN_00405a00(&local_20,2);
    local_24 = (undefined1 *)0x766e54;
    FUN_004052dc(auStack_e + -10);
    local_24 = (undefined1 *)0x766e61;
    FUN_00405a00(auStack_e + -6,2);
    local_24 = (undefined1 *)0x766e69;
    FUN_004052dc(local_c);
    return;
  }
  local_30 = &LAB_00766e04;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x766694;
  FUN_00451b1c(*(undefined4 *)(param_1 + 0x470),0);
  puStack_38 = (undefined1 *)0x7666a8;
  FUN_006d28f8(PTR_DAT_006cc754,&LAB_00766e80,0xff0000);
  puStack_38 = (undefined1 *)0x7666bc;
  FUN_006d28f8(PTR_DAT_006cc754,&LAB_00766eb4,0xff0000);
  puStack_3c = &LAB_0076674f;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_48 = &LAB_0076673e;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  if (*(int *)PTR_DAT_00787630 == 0) {
    puStack_44 = local_c + 8;
    puStack_38 = local_c + 8;
    uVar1 = FUN_0040437c(PTR_DAT_006c1308,1);
    *(undefined4 *)PTR_DAT_00787630 = uVar1;
    FUN_007018e8(*(undefined4 *)PTR_DAT_0078692c);
    FUN_006ce714(PTR_DAT_006cc754);
    FUN_006c3144(*(undefined4 *)PTR_DAT_00787630);
    FUN_007465ac(*(undefined4 *)PTR_DAT_0078692c);
    FUN_0074b488(*(undefined4 *)PTR_DAT_0078692c);
  }
  *in_FS_OFFSET = uStack_4c;
  return;
}

