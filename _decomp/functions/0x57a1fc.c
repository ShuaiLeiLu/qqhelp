// rea decompile_all
// name: FUN_0057a1fc
// address: 0x57a1fc
// body: available
// range: 0x57a1fc-0x57a2fd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x57a299 (push 0x57a2fe followed by fs-segment stack chaining); handler 0x57a2fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057a1fc(int param_1,char param_2,undefined4 param_3)

{
  HANDLE pvVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b4 [128];
  
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
  }
  FUN_0057a9dc(param_1,&DAT_0057a340,5);
  FUN_00431df4(param_1,0,1);
  *(undefined4 *)(param_1 + 0x58) = param_3;
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined4 *)(param_1 + 0x4c) = 0;
  FUN_004052dc(param_1 + 0x44);
  pvVar1 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,-1,0,(LPCSTR)0x0);
  *(HANDLE *)(param_1 + 0x40) = pvVar1;
  pvVar1 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,-1,0,(LPCSTR)0x0);
  *(HANDLE *)(param_1 + 0x60) = pvVar1;
  uVar2 = FUN_004ae180(PTR_DAT_004adb2c,1);
  *(undefined4 *)(param_1 + 0x48) = uVar2;
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_b4 + 0x88;
  FUN_0057a9dc(param_1,s_TProcessorThread_Create__Resume_0057a358,3);
  FUN_004321f4(param_1);
  WaitForSingleObject(*(HANDLE *)(param_1 + 0x40),0xffffffff);
  if (*(int *)(param_1 + 0x44) != 0) {
    FUN_004124e0(PTR_DAT_0040ba38,1,*(undefined4 *)(param_1 + 0x44));
    FUN_00404c50();
  }
  *in_FS_OFFSET = uVar2;
  CloseHandle(*(HANDLE *)(param_1 + 0x40));
  return;
}

