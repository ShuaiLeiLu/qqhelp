// rea decompile_all
// name: FUN_0065bb20
// address: 0x65bb20
// body: available
// range: 0x65bb20-0x65bbd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65bb3e (push 0x65bfed followed by fs-segment stack chaining); handler 0x65bfed lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65bb58 (push 0x65bbd8 followed by fs-segment stack chaining); handler 0x65bbd8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065bb20(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 unaff_EBX;
  int *in_FS_OFFSET;
  int iStack_28;
  undefined1 *puStack_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 uStack_14;
  
  uStack_14 = (int)register0x00000010 + -4;
  iVar3 = 10;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_18 = &LAB_0065bfed;
  local_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_1c;
  local_20 = (undefined1 *)0x65bb4a;
  local_1c = FUN_0061d548();
  puStack_24 = &LAB_0065bbd8;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(local_1c + 0x4c,*(undefined4 *)PTR_DAT_00787388);
  *(undefined4 *)(local_1c + 0x50) = *(undefined4 *)PTR_DAT_0078681c;
  uVar2 = FUN_0065a3ec(param_1);
  *(undefined4 *)(local_1c + 0x3c) = uVar2;
  FUN_00405330(local_1c + 0x38,s_https___dj_captcha_qq_com_dfpReg_0065c004);
  FUN_0061e394(local_1c);
  FUN_0061d6b4(local_1c,(int)register0x00000010 + -0x10);
  FUN_00405b74(&local_20,unaff_EBX);
  FUN_005e5b04(local_20,&local_18);
  puVar1 = local_20;
  *in_FS_OFFSET = iStack_28;
  local_20 = &LAB_0065bbdf;
  puStack_24 = (undefined1 *)0x65bbd7;
  FUN_0061d554(local_1c,iStack_28,puVar1);
  return;
}

