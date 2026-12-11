// rea decompile_all
// name: FUN_00431df4
// address: 0x431df4
// body: available
// range: 0x431df4-0x431e9d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431e1f (push 0x431e9e followed by fs-segment stack chaining); handler 0x431e9e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431df4(int param_1,char param_2,undefined1 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  DWORD DVar3;
  undefined1 extraout_CL;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined1 local_5;
  
  local_14 = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x431e0d;
    param_1 = FUN_00404724();
    local_5 = extraout_DL;
    param_3 = extraout_CL;
  }
  puStack_34 = &LAB_00431e9e;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040437c(param_1,0);
  FUN_00431b94();
  *(undefined1 *)(param_1 + 0xe) = param_3;
  *(undefined1 *)(param_1 + 0xc) = param_3;
  iVar2 = FUN_00405290(0,0,FUN_00431d4c,param_1 + 8,4,param_1);
  *(int *)(param_1 + 4) = iVar2;
  if (iVar2 == 0) {
    DVar3 = GetLastError();
    FUN_00411c98(DVar3,&local_14);
    local_10 = local_14;
    local_c = 0xb;
    FUN_004125d8(PTR_DAT_00426f18,1,PTR_PTR_00787554,0,&local_10);
    FUN_00404c50();
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00431ea5;
  puStack_34 = (undefined1 *)0x431e9d;
  FUN_004052dc(&local_14,uStack_38,puVar1);
  return;
}

