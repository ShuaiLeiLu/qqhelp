// rea decompile_all
// name: FUN_005c7a50
// address: 0x5c7a50
// body: available
// range: 0x5c7a50-0x5c7adc inclusive
// range: 0x5c7ae4-0x5c7aea inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c7a76 (push 0x5c7add followed by fs-segment stack chaining); handler 0x5c7add lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c7a50(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x5c7a68;
  piVar2 = (int *)FUN_005c7230(param_1[0x12]);
  puStack_20 = &LAB_005c7add;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  cVar1 = (**(code **)(*piVar2 + 0x30))(piVar2,param_2,param_3);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(*param_1 + 0x3c))(param_1,piVar2);
    if (cVar1 != '\0') {
      cVar1 = FUN_005c723c(param_1[0x12],piVar2,param_3,1);
      if (cVar1 != '\0') {
        FUN_00404cfc();
        return;
      }
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x5c7ae4;
  if (piVar2 != (int *)0x0) {
    puStack_20 = (undefined1 *)0x5c7ad4;
    (**(code **)(*piVar2 + 0x10))(piVar2,0);
    puStack_20 = (undefined1 *)0x5c7adc;
    FUN_004043ac(piVar2);
  }
  return;
}

