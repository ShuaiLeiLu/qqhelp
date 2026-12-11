// rea decompile_all
// name: FUN_0058ee2c
// address: 0x58ee2c
// body: available
// range: 0x58ee2c-0x58eed1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58ee57 (push 0x58eed2 followed by fs-segment stack chaining); handler 0x58eed2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058ee2c(int param_1,char param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5,
                 undefined1 param_6,undefined1 param_7)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 auStack_20 [16];
  
  if (param_2 != '\0') {
    puStack_24 = (undefined1 *)0x58ee3e;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
  }
  puStack_24 = (undefined1 *)0x58ee4c;
  FUN_0040578c(param_4);
  puStack_28 = &LAB_0058eed2;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = auStack_20 + 0x1c;
  FUN_004322c8(param_1,0,param_3);
  uVar2 = FUN_00584954(PTR_PTR_005844fc,1,param_1);
  *(undefined4 *)(param_1 + 0x3c) = uVar2;
  uVar2 = FUN_0058ebd0(PTR_PTR_005863ec,1,1);
  *(undefined4 *)(param_1 + 0x38) = uVar2;
  *(undefined1 *)(param_1 + 0x62) = param_7;
  *(undefined1 *)(param_1 + 99) = param_6;
  *(undefined1 *)(param_1 + 100) = param_5;
  FUN_00405330(param_1 + 0x70,param_4);
  FUN_0058fb54(param_1);
  FUN_0058ed54(param_1,*(undefined1 *)(param_1 + 0x62),*(undefined1 *)(param_1 + 99),
               *(undefined1 *)(param_1 + 100));
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0058eed9;
  puStack_28 = (undefined1 *)0x58eed1;
  FUN_004052dc(&param_4,uStack_2c,puVar1);
  return;
}

