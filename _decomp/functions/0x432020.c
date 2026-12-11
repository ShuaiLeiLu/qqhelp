// rea decompile_all
// name: FUN_00432020
// address: 0x432020
// body: available
// range: 0x432020-0x432104 inclusive
// range: 0x43215a-0x43215e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x432062 (push 0x432142 followed by fs-segment stack chaining); handler 0x432142 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43207a (push 0x432124 followed by fs-segment stack chaining); handler 0x432124 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4320df (push 0x432105 followed by fs-segment stack chaining); handler 0x432105 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432020(undefined4 param_1,undefined4 *param_2)

{
  DWORD DVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 *local_10;
  HANDLE local_c;
  undefined4 *local_8;
  
  local_8 = param_2;
  DVar1 = GetCurrentThreadId();
  if (DVar1 == *(DWORD *)PTR_DAT_00787764) {
    (*(code *)local_8[2])(local_8[3]);
    return;
  }
  uStack_28 = (undefined1 *)0x432054;
  local_c = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,-1,0,(LPCSTR)0x0);
  *in_FS_OFFSET = (int)register0x00000010 + -0x20;
  uStack_28 = (undefined1 *)0x43206f;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac1c);
  uStack_28 = &LAB_00432124;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  if (DAT_0077638c == 0) {
    DAT_0077638c = FUN_0040437c(PTR_PTR_004260e0,1);
  }
  local_10 = local_8;
  FUN_00428b94(DAT_0077638c,&local_10);
  FUN_00431b88();
  if (DAT_007762f8._2_2_ != 0) {
    (*DAT_007762f8)(DAT_007762fc,*local_10);
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac1c);
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  WaitForSingleObject(local_c,0xffffffff);
  *in_FS_OFFSET = uStack_38;
  uStack_38 = 0x432104;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac1c);
  return;
}

