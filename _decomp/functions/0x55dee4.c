// rea decompile_all
// name: FUN_0055dee4
// address: 0x55dee4
// body: available
// range: 0x55dee4-0x55dfca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55def9 (push 0x55dfcb followed by fs-segment stack chaining); handler 0x55dfcb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055dee4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  HDC hdc;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  int left;
  int top;
  int right;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_0055dfcb;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar3 = FUN_0056725c(*(undefined4 *)(param_4 + -8),s_GLOBALINFO_0055dfe0,param_1);
  if (-1 < iVar3) {
    piVar1 = (int *)(*(int *)(*(int *)(param_4 + -8) + 0x788c) + iVar3 * 0x38);
    if (*piVar1 == 0) {
      iVar3 = piVar1[6];
      right = piVar1[5];
      top = piVar1[4];
      left = piVar1[3];
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_4 + -8) + 0x7a80));
      hdc = (HDC)FUN_00436ed0();
      ExcludeClipRect(hdc,left,top,right,iVar3);
    }
    else {
      FUN_0055de94();
    }
    FUN_0040565c(&local_8,3);
    uVar4 = FUN_0056725c(*(undefined4 *)(param_4 + -8),s_GLOBALINFO_0055dfe0,local_8);
    *(undefined4 *)(param_4 + -0xc) = uVar4;
    if ((-1 < *(int *)(param_4 + -0xc)) && (*piVar1 != 0)) {
      FUN_0055de94(*(undefined4 *)(param_4 + -0xc));
    }
  }
  puVar2 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0055dfd2;
  puStack_1c = (undefined1 *)0x55dfca;
  FUN_004052dc(&local_8,uStack_20,puVar2);
  return;
}

