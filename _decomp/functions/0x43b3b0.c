// rea decompile_all
// name: FUN_0043b3b0
// address: 0x43b3b0
// body: available
// range: 0x43b3b0-0x43b46f inclusive
// range: 0x43b497-0x43b4a6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43b3f3 (push 0x43b470 followed by fs-segment stack chaining); handler 0x43b470 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043b3b0(int param_1,int param_2)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffff84;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 local_5c [84];
  int local_8;
  
  local_8 = param_1;
  if (param_2 != 0) {
    cVar1 = FUN_00404544(param_2,PTR_LAB_00434d90);
    if (cVar1 == '\0') {
      FUN_0042947c(local_8,param_2);
      return;
    }
  }
  FUN_0043bb78(local_8);
  puStack_6c = (undefined1 *)0x43b3e8;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac64);
  puStack_6c = &LAB_0043b470;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  if (param_2 == 0) {
    FUN_00403aac(local_5c,0x54,0);
    in_stack_ffffff84 = 0;
    FUN_0043be48(local_8,0,0,0,0,local_5c);
  }
  else {
    FUN_0043a864(*(undefined4 *)(param_2 + 0x28));
    FUN_0043a868(*(undefined4 *)(local_8 + 0x28));
    *(undefined4 *)(local_8 + 0x28) = *(undefined4 *)(param_2 + 0x28);
    *(undefined1 *)(local_8 + 0x21) = *(undefined1 *)(param_2 + 0x21);
    *(undefined4 *)(local_8 + 0x34) = *(undefined4 *)(param_2 + 0x34);
    *(undefined1 *)(local_8 + 0x38) = *(undefined1 *)(param_2 + 0x38);
  }
  *in_FS_OFFSET = in_stack_ffffff84;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0078ac64);
  return;
}

