// rea decompile_all
// name: FUN_005edc28
// address: 0x5edc28
// body: available
// range: 0x5edc28-0x5edcd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5edc6c (push 0x5edcd8 followed by fs-segment stack chaining); handler 0x5edcd8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005edc28(undefined4 param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x5edc40;
  iVar2 = FUN_005e5d38(PTR_PTR_005e5740,1,6);
  if (iVar2 != 0) {
    iVar2 = iVar2 + 0x1c;
  }
  puStack_14 = (undefined1 *)0x5edc50;
  FUN_00407318(param_2,iVar2);
  puStack_14 = (undefined1 *)0x5edc5e;
  uVar3 = FUN_005eda5c(PTR_PTR_005e4edc,1,param_1);
  puStack_18 = &LAB_005edcd8;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005eda88(uVar3);
  iVar2 = FUN_005edac0(uVar3);
  puVar1 = puStack_14;
  while (iVar2 != 0) {
    puStack_14 = puVar1;
    iVar2 = FUN_005e91d4(PTR_PTR_005e5740,1,*(undefined4 *)(iVar2 + 0x14));
    if (iVar2 != 0) {
      iVar2 = iVar2 + 0x1c;
    }
    uVar4 = (**(code **)(*(int *)*param_2 + 0x90))();
    FUN_005ec858(uVar4,iVar2);
    FUN_005edadc(uVar3);
    iVar2 = FUN_005edac0(uVar3);
    puVar1 = puStack_14;
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_005edcdf;
  puStack_18 = (undefined1 *)0x5edcd7;
  FUN_004043ac(uVar3,uStack_1c,puVar1);
  return;
}

