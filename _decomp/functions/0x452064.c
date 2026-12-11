// rea decompile_all
// name: FUN_00452064
// address: 0x452064
// body: available
// range: 0x452064-0x45216c inclusive
// range: 0x45218c-0x45219d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x452095 (push 0x452185 followed by fs-segment stack chaining); handler 0x452185 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00452064(int *param_1,int param_2)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  if ((char)param_1[0x17] == '\0') {
    puStack_2c = (undefined1 *)0x452197;
    FUN_0045f778(param_1,param_2);
  }
  else {
    *(undefined1 *)(param_1 + 0x84) = 1;
    puStack_30 = &LAB_00452185;
    uStack_34 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_34;
    iVar3 = *(int *)(param_2 + 4);
    cVar1 = *(char *)((int)param_1 + 0x5b);
    if (cVar1 == '\x01') {
      puVar2 = (undefined1 *)((int)register0x00000010 + -4);
      if (param_1[0x13] == 0) {
        FUN_00459990(param_1,*(int *)(iVar3 + 0x50) - *(int *)(iVar3 + 0x48));
        puVar2 = puStack_2c;
      }
    }
    else if (cVar1 == '\x02') {
      puVar2 = (undefined1 *)((int)register0x00000010 + -4);
      if (param_1[0x13] == 0) {
        iVar3 = *(int *)(iVar3 + 0x50) - *(int *)(iVar3 + 0x48);
        puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*param_1 + 0x84))
                  (param_1,param_1[0x10],param_1[0x11] - iVar3,iVar3,param_1[0x12]);
        puVar2 = puStack_2c;
      }
    }
    else if (cVar1 == '\x03') {
      puVar2 = (undefined1 *)((int)register0x00000010 + -4);
      if (param_1[0x12] == 0) {
        puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0045996c(param_1,*(int *)(iVar3 + 0x4c) - *(int *)(iVar3 + 0x44));
        puVar2 = puStack_2c;
      }
    }
    else {
      puVar2 = (undefined1 *)((int)register0x00000010 + -4);
      if ((cVar1 == '\x04') &&
         (puVar2 = (undefined1 *)((int)register0x00000010 + -4), param_1[0x12] == 0)) {
        iVar3 = *(int *)(iVar3 + 0x4c) - *(int *)(iVar3 + 0x44);
        puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*param_1 + 0x84))
                  (param_1,param_1[0x10] - iVar3,param_1[0x11],param_1[0x13],iVar3);
        puVar2 = puStack_2c;
      }
    }
    puStack_2c = puVar2;
    FUN_0045f778(param_1,param_2);
    FUN_00404cfc();
  }
  return;
}

