// rea decompile_all
// name: FUN_006371f0
// address: 0x6371f0
// body: available
// range: 0x6371f0-0x637250 inclusive
// range: 0x637258-0x637266 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x637235 (push 0x637251 followed by fs-segment stack chaining); handler 0x637251 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006371f0(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  cVar3 = (char)param_2;
  if (cVar3 != *(char *)(param_1 + 0x42)) {
    if (*(int *)(param_1 + 0x3c) != 0) {
      uStack_14 = 0x63720f;
      FUN_006359b4(*(int *)(param_1 + 0x3c),param_2,param_1);
    }
    iVar1 = *(int *)(param_1 + 0x34);
    if ((iVar1 != 0) && (*(int *)(iVar1 + 0x6c) != 0)) {
      uVar2 = *(undefined4 *)(iVar1 + 0x6c);
      uStack_14 = 0x63722a;
      FUN_0063468c(uVar2);
      uStack_1c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_1c;
      *(char *)(param_1 + 0x42) = cVar3;
      *in_FS_OFFSET = uStack_1c;
      uStack_14 = 0x637262;
      uStack_18 = 0x637250;
      FUN_006346c4(uVar2,uStack_1c,(int)register0x00000010 + -4);
      return;
    }
    uStack_14 = 0x63725f;
    FUN_006360b8(param_1);
    *(char *)(param_1 + 0x42) = cVar3;
  }
  return;
}

