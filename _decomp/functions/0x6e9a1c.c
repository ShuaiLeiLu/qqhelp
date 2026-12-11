// rea decompile_all
// name: FUN_006e9a1c
// address: 0x6e9a1c
// body: available
// range: 0x6e9a1c-0x6e9ae6 inclusive
// range: 0x6e9af1-0x6e9b0b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9a34 (push 0x6e9b0c followed by fs-segment stack chaining); handler 0x6e9b0c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e9a42 (push 0x6e9ae7 followed by fs-segment stack chaining); handler 0x6e9ae7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e9a1c(void)

{
  int iVar1;
  uint uVar2;
  LPCSTR lpCmdLine;
  int *in_FS_OFFSET;
  char *uCmdShow;
  undefined4 *in_stack_ffffffb4;
  int *piVar3;
  int iStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  int iStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  iStack_28 = (int)register0x00000010 + -4;
  iStack_34 = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_006e9b0c;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  puStack_38 = &LAB_006e9ae7;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_8);
  piVar3 = &local_c;
  FUN_00582b5c(local_8,&DAT_006e9b34,&DAT_006e9b24,piVar3,1);
  if (local_c != 0) {
    FUN_004055e8(&local_8,&DAT_006e9b34,local_c);
    uVar2 = (uint)DAT_006e9b38;
    in_stack_ffffffb4 = &local_10;
    FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_14);
    FUN_00413aa4(local_14,local_8,0,in_stack_ffffffb4,uVar2);
    FUN_00405374(&local_8,local_10);
  }
  iVar1 = local_8;
  uCmdShow = s___Clear_006e9b50;
  FUN_0040565c(&local_18,3);
  lpCmdLine = (LPCSTR)FUN_0040579c(local_18);
  WinExec(lpCmdLine,(UINT)uCmdShow);
  *in_FS_OFFSET = iVar1;
  *in_FS_OFFSET = (int)in_stack_ffffffb4;
  FUN_00405300(&local_18,5,piVar3,&LAB_006e9b13);
  return;
}

