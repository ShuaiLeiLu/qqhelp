// rea decompile_all
// name: FUN_0044ba38
// address: 0x44ba38
// body: available
// range: 0x44ba38-0x44bae0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44ba5e (push 0x44bae1 followed by fs-segment stack chaining); handler 0x44bae1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044ba38(int param_1,int param_2,int *param_3,undefined2 param_4)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  int local_14;
  int local_10;
  int iStack_c;
  undefined4 uStack_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  local_14 = *param_3;
  local_10 = param_3[1];
  iStack_c = param_3[2];
  uStack_8 = param_3[3];
  puStack_2c = &LAB_0044bae1;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_00458da4(*(undefined4 *)(param_1 + 0x208));
  if (*(short *)(param_1 + 0x282) == 0) {
    FUN_00436904(*(undefined4 *)(param_1 + 0x208),&local_14);
    if (-1 < param_2) {
      (**(code **)(**(int **)(param_1 + 0x23c) + 0xc))(*(int **)(param_1 + 0x23c),param_2,&local_18)
      ;
      FUN_00436b9c(*(undefined4 *)(param_1 + 0x208),local_14 + 2,local_10,local_18);
    }
  }
  else {
    (**(code **)(param_1 + 0x280))
              (*(undefined4 *)(param_1 + 0x284),param_1,param_2,
               CONCAT22((short)((uint)&local_14 >> 0x10),param_4),&local_14);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0044bae8;
  puStack_2c = (undefined1 *)0x44bae0;
  FUN_004052dc(&local_18,uStack_30,puVar1);
  return;
}

