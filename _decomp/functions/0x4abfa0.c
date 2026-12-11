// rea decompile_all
// name: FUN_004abfa0
// address: 0x4abfa0
// body: available
// range: 0x4abfa0-0x4ac09d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4abff1 (push 0x4ac09e followed by fs-segment stack chaining); handler 0x4ac09e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004abfa0(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar1;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_28;
  undefined1 local_24 [8];
  undefined1 local_1c [8];
  undefined1 local_14 [8];
  undefined4 local_c;
  undefined4 local_8;
  
  local_28 = 0;
  local_c = 0;
  puStack_30 = (undefined1 *)0x4abfbc;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_30 = (undefined1 *)0x4abfca;
  FUN_00405e38(local_14,PTR_LAB_004a5d10);
  puStack_30 = (undefined1 *)0x4abfd8;
  FUN_00405e38(local_1c,PTR_LAB_004a5d10);
  puStack_30 = (undefined1 *)0x4abfe6;
  FUN_00405e38(local_24,PTR_LAB_004a5d10);
  puStack_34 = &LAB_004ac09e;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = local_14 + 0x10;
  FUN_004a5c08();
  FUN_00405374(&local_8,local_28);
  FUN_004a60b0(local_8,&local_c);
  FUN_004a64a4(s_458800520715642888596686783199_004ac0b4,local_14);
  FUN_004a64a4(s_545090731819066682888759385151_004ac0dc,local_1c);
  puVar1 = local_24;
  FUN_004a88f8(local_c,local_14,local_1c,param_2,local_24,puVar1,local_24,local_24);
  FUN_004a671c(local_14);
  FUN_004a671c(local_1c);
  FUN_004a671c(local_24);
  *in_FS_OFFSET = param_2;
  FUN_004052dc(&local_28,param_2,puVar1,&LAB_004ac0a5);
  FUN_00405f54(local_24,PTR_LAB_004a5d10,3);
  FUN_00405300(&local_c,2);
  return;
}

