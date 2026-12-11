// rea decompile_all
// name: FUN_006c8f98
// address: 0x6c8f98
// body: available
// range: 0x6c8f98-0x6c90a6 inclusive
// range: 0x6c90b1-0x6c90e0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8fd5 (push 0x6c90e1 followed by fs-segment stack chaining); handler 0x6c90e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8fe3 (push 0x6c90a7 followed by fs-segment stack chaining); handler 0x6c90a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c8f98(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = (undefined1 *)0x6c8fba;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_2c = (undefined1 *)0x6c8fc2;
  FUN_0040578c(local_c);
  puStack_2c = (undefined1 *)0x6c8fca;
  FUN_0040578c(param_5);
  puStack_30 = &LAB_006c90e1;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_006c90a7;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_14,local_8);
  (**(code **)(**(int **)(param_1 + 0x364) + 0x50))
            (*(int **)(param_1 + 0x364),&DAT_006c90f8,local_14);
  FUN_00405b74(&local_18,local_c);
  (**(code **)(**(int **)(param_1 + 0x364) + 0x50))
            (*(int **)(param_1 + 0x364),&DAT_006c9100,local_18);
  FUN_00405b74(&local_1c,param_5);
  (**(code **)(**(int **)(param_1 + 0x364) + 0x50))
            (*(int **)(param_1 + 0x364),&DAT_006c9108,local_1c);
  if (*PTR_DAT_0078757c == '\0') {
    FUN_00433a84(*(undefined4 *)PTR_DAT_007872cc,&local_10);
  }
  else {
    FUN_00433a84(*(undefined4 *)PTR_DAT_007870c0,&local_10);
  }
  FUN_00627a40(*(undefined4 *)(param_1 + 0x340),local_10);
  FUN_00627970(*(undefined4 *)(param_1 + 0x340),1);
  FUN_00582888(60000,0,0,0,0,&LAB_006c9510,param_1);
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006c90e8;
  puStack_30 = (undefined1 *)0x6c90cb;
  FUN_00405a00(&local_1c,3,puVar1);
  puStack_30 = (undefined1 *)0x6c90d8;
  FUN_00405300(&local_10,3);
  puStack_30 = (undefined1 *)0x6c90e0;
  FUN_004052dc(&param_5);
  return;
}

