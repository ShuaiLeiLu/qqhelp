// rea decompile_all
// name: FUN_004a869c
// address: 0x4a869c
// body: available
// range: 0x4a869c-0x4a8898 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a8742 (push 0x4a8899 followed by fs-segment stack chaining); handler 0x4a8899 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a869c(undefined4 param_1,undefined4 param_2,char *param_3)

{
  char cVar1;
  int *in_FS_OFFSET;
  undefined1 *puStack_70;
  int iStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined1 local_54 [8];
  undefined1 local_4c [8];
  undefined1 local_44 [8];
  undefined1 local_3c [8];
  undefined1 local_34 [8];
  undefined1 local_2c [8];
  undefined1 local_24 [8];
  undefined1 local_1c [8];
  undefined1 local_14 [8];
  undefined1 local_c [8];
  
  puStack_64 = (undefined1 *)0x4a86b9;
  FUN_00405e38(local_c,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a86c7;
  FUN_00405e38(local_14,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a86d5;
  FUN_00405e38(local_1c,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a86e3;
  FUN_00405e38(local_24,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a86f1;
  FUN_00405e38(local_2c,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a86ff;
  FUN_00405e38(local_34,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a870d;
  FUN_00405e38(local_3c,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a871b;
  FUN_00405e38(local_44,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a8729;
  FUN_00405e38(local_4c,PTR_LAB_004a5d10);
  puStack_64 = (undefined1 *)0x4a8737;
  FUN_00405e38(local_54,PTR_LAB_004a5d10);
  puStack_68 = &LAB_004a8899;
  iStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_6c;
  puStack_64 = local_c + 8;
  FUN_004a64a4(&DAT_004a88b0,local_14);
  FUN_004a8554(param_1,param_2,local_3c);
  puStack_70 = (undefined1 *)0x4a8769;
  cVar1 = FUN_004a6730(local_14,local_3c);
  if (cVar1 == '\x02') {
    FUN_004a6d6c(param_2,local_1c);
    FUN_004a6d6c(param_1,local_24);
    FUN_004a64a4(&LAB_004a88bc,local_c);
    FUN_004a64a4(&LAB_004a88bc,param_3);
    FUN_004a64a4(&DAT_004a88b0,local_34);
    do {
      FUN_004a671c(local_2c);
      puStack_70 = local_2c;
      FUN_004a7624(local_1c,local_24,local_44);
      FUN_004a6d6c(local_24,local_1c);
      FUN_004a6d6c(local_2c,local_24);
      FUN_004a6f5c(local_34,local_44,local_4c);
      FUN_004a6b54(param_3,local_4c,local_54);
      FUN_004a671c(param_3);
      FUN_004a671c(local_4c);
      FUN_004a6d6c(local_34,param_3);
      FUN_004a6d6c(local_54,local_34);
      FUN_004a671c(local_44);
      cVar1 = FUN_004a6730(local_2c,local_c);
    } while (cVar1 != '\x02');
    if (*param_3 == '\0') {
      FUN_004a6800(param_2,param_3,local_44);
      FUN_004a6d6c(local_44,param_3);
    }
    FUN_004a671c(local_34);
    FUN_004a671c(local_1c);
    FUN_004a671c(local_24);
  }
  FUN_004a671c(local_3c);
  FUN_004a671c(local_14);
  *in_FS_OFFSET = (int)puStack_70;
  puStack_68 = &LAB_004a88a0;
  iStack_6c = 0x4a8898;
  FUN_00405f54(local_54,PTR_LAB_004a5d10,10);
  return;
}

