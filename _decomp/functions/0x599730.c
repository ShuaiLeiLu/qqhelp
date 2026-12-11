// rea decompile_all
// name: FUN_00599730
// address: 0x599730
// body: available
// range: 0x599730-0x599804 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x599759 (push 0x599805 followed by fs-segment stack chaining); handler 0x599805 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00599730(int param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  local_8 = 0;
  puStack_18 = (undefined1 *)0x599746;
  FUN_00407374(param_6);
  puStack_18 = (undefined1 *)0x59974e;
  FUN_00407374(param_5);
  puStack_1c = &LAB_00599805;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406b60(&local_8,PTR_DAT_005952f4);
  iVar2 = FUN_00598a14(param_1,param_2,param_3);
  if (iVar2 < 1) {
    FUN_00406a34(param_4,PTR_DAT_005952f4,1,0);
  }
  else {
    FUN_0059577c(&param_6,0);
    FUN_0059577c(&param_5,1);
    FUN_005999dc(param_1 + -1 + param_3,iVar2,&local_8);
    FUN_005957d0(&local_8,param_5,param_6);
    FUN_00406b9c(param_4,local_8,PTR_DAT_005952f4);
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0059980c;
  puStack_1c = (undefined1 *)0x5997f1;
  FUN_00406b60(&local_8,PTR_DAT_005952f4,puVar1);
  puStack_1c = (undefined1 *)0x599804;
  FUN_00405f54(&param_5,PTR_DAT_00595348,2);
  return;
}

