// rea decompile_all
// name: FUN_0062da08
// address: 0x62da08
// body: available
// range: 0x62da08-0x62dae4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62da25 (push 0x62dae5 followed by fs-segment stack chaining); handler 0x62dae5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062da08(int *param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_20 = (int)register0x00000010 + -4;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_0062dae5;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  local_8 = *param_1;
  FUN_00405330(param_3,&DAT_0062dafc);
  while ((0 < *param_1 && (*(char *)(*param_2 + -2 + *param_1) == ' '))) {
    *param_1 = *param_1 + -1;
    FUN_004055e8(param_3,&DAT_0062db08,*param_3);
  }
  while ((iVar1 = FUN_0040559c(*param_2), local_8 < iVar1 && (*(char *)(*param_2 + local_8) == ' '))
        ) {
    local_8 = local_8 + 1;
    FUN_004055a4(param_3,&DAT_0062db08);
  }
  puVar3 = &local_c;
  FUN_00413aa4(*param_2,*param_3,0,puVar3,DAT_0062db0c);
  FUN_00405330(param_2,local_c);
  puVar2 = &local_10;
  FUN_00413aa4(*param_3,&DAT_0062dafc,*(undefined4 *)PTR_DAT_00787208,puVar2,DAT_0062db0c);
  FUN_00405330(param_3,local_10);
  *in_FS_OFFSET = (int)puVar2;
  FUN_00405300(&local_10,2,puVar3,&LAB_0062daec);
  return;
}

