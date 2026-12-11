// rea decompile_all
// name: FUN_005cb38c
// address: 0x5cb38c
// body: available
// range: 0x5cb38c-0x5cb4f9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cb3a9 (push 0x5cb4fa followed by fs-segment stack chaining); handler 0x5cb4fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cb38c(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 5;
  do {
    local_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_18 = &LAB_005cb4fa;
  local_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  local_20 = 0x5cb3b3;
  FUN_005c9e1c(param_1);
  local_20 = 0x5cb3c3;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Accept_005cb510,&local_8);
  local_20 = 0x5cb3d1;
  FUN_00405330(param_1 + 0x88,local_8);
  local_20 = 0x5cb3e1;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Accept_Charset_005cb520,&local_c);
  local_20 = 0x5cb3ef;
  FUN_00405330(param_1 + 0x8c,local_c);
  local_20 = 0x5cb3ff;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Accept_Encoding_005cb538,
               (int)register0x00000010 + -0x10);
  local_20 = 0x5cb40d;
  FUN_00405330(param_1 + 0x90,unaff_EBX);
  local_20 = 0x5cb41d;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Accept_Language_005cb550,&local_14);
  local_20 = 0x5cb42b;
  FUN_00405330(param_1 + 0x94,local_14);
  local_20 = 0x5cb43b;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),&DAT_005cb568,&local_18);
  local_20 = 0x5cb449;
  FUN_00405330(param_1 + 0xb0,local_18);
  local_20 = 0x5cb459;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),&DAT_005cb578,&local_1c);
  local_20 = 0x5cb467;
  FUN_00405330(param_1 + 0x9c,local_1c);
  local_20 = 0x5cb477;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Referer_005cb588,&local_20);
  uVar1 = local_20;
  local_20 = 0x5cb485;
  FUN_00405330(param_1 + 0xa4,uVar1);
  local_20 = 0x5cb495;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_User_Agent_005cb598,&local_24);
  local_20 = 0x5cb4a3;
  FUN_00405330(param_1 + 0xa8,local_24);
  local_20 = 0x5cb4b3;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Range_005cb5ac,&local_28);
  local_20 = 0x5cb4c1;
  FUN_005cb0dc(*(undefined4 *)(param_1 + 0xb8),local_28);
  local_20 = 0x5cb4d1;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_X_HTTP_Method_Override_005cb5bc,&local_2c);
  local_20 = 0x5cb4df;
  FUN_00405330(param_1 + 0xc4,local_2c);
  puVar2 = local_14;
  *in_FS_OFFSET = local_1c;
  local_14 = &LAB_005cb501;
  local_18 = (undefined1 *)0x5cb4f9;
  FUN_00405300(&local_2c,10,puVar2);
  return;
}

