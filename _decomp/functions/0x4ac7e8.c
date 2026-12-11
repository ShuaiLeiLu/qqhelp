// rea decompile_all
// name: FUN_004ac7e8
// address: 0x4ac7e8
// body: available
// range: 0x4ac7e8-0x4ac906 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ac809 (push 0x4ac922 followed by fs-segment stack chaining); handler 0x4ac922 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x4ac902 to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ac7e8(int param_1,UINT param_2)

{
  LPCSTR pCVar1;
  int iVar2;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  DWORD dwFileAttributes;
  char *pcVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = 5;
  do {
    local_8 = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_20 = &LAB_004ac922;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = 0x4ac81b;
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,(int)register0x00000010 + -0x14);
  local_28 = 0x4ac826;
  FUN_0040dac8(unaff_ESI,(int)register0x00000010 + -0x10);
  local_2c = 0x4ac82e;
  local_28 = unaff_EBX;
  GetTickCount();
  local_2c = 0;
  FUN_0040d194((int)register0x00000010 + -0x18);
  pcVar3 = s__uTMP_004ac938;
  FUN_0040565c(&local_8,3);
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_1c);
  FUN_004055e8(&local_c,local_1c,s__uTMP_004ac938,pcVar3);
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_20);
  FUN_0040da1c(local_20,local_8);
  dwFileAttributes = 0x100;
  pCVar1 = (LPCSTR)FUN_0040579c(local_8);
  SetFileAttributesA(pCVar1,dwFileAttributes);
  SetFileAttributesA(pCVar1,2);
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_24);
  FUN_0040da1c(local_c,local_24);
  *(undefined1 *)(param_1 + 0x234) = 1;
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_2c);
  FUN_0040565c(&local_28,4);
  pCVar1 = (LPCSTR)FUN_0040579c(local_28);
  WinExec(pCVar1,param_2);
                    /* WARNING: Subroutine does not return */
  ExitProcess(0);
}

