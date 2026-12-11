// rea decompile_all
// name: FUN_00622ffc
// address: 0x622ffc
// body: available
// range: 0x622ffc-0x6230c0 inclusive
// range: 0x6230c8-0x6230dd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62301e (push 0x6230de followed by fs-segment stack chaining); handler 0x6230de lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x623046 (push 0x6230c1 followed by fs-segment stack chaining); handler 0x6230c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00622ffc(int param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_006230de;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if (*(char *)(param_1 + 0x248) != '\0') {
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = &LAB_006230e5;
    puStack_28 = (undefined1 *)0x6230dd;
    FUN_00407300(&local_14,uStack_2c,(int)register0x00000010 + -4);
    return;
  }
  *(undefined1 *)(param_1 + 0x248) = 1;
  puStack_34 = &LAB_006230c1;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar3 = *(int *)(*(int *)(param_1 + 0x244) + 8);
  if (-1 < iVar3 + -1) {
    iVar2 = 0;
    do {
      if (*(int *)(*(int *)(*(int *)(local_8 + 0x208) + 0x40) + iVar2 * 4) == local_c) {
        piVar1 = (int *)FUN_00428d5c(*(undefined4 *)(local_8 + 0x244),iVar2);
        (**(code **)(*piVar1 + 8))(piVar1,local_10);
        FUN_004b4a70(piVar1,&local_14);
        FUN_00622dfc(local_8,local_c,local_14);
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStack_38;
  *(undefined1 *)(local_8 + 0x248) = 0;
  return;
}

