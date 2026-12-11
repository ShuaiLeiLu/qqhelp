// rea decompile_all
// name: FUN_00696de0
// address: 0x696de0
// body: available
// range: 0x696de0-0x696f49 inclusive
// range: 0x696f54-0x696f6e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x696dfa (push 0x696f6f followed by fs-segment stack chaining); handler 0x696f6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x696e08 (push 0x696f4a followed by fs-segment stack chaining); handler 0x696f4a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00696de0(int param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined4 uVar7;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_00696f6f;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &LAB_00696f4a;
  puStack_3c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_3c;
  FUN_00405330(&DAT_0078d9dc,*(undefined4 *)PTR_DAT_00787200);
  FUN_00405330(&DAT_0078d9e0,&DAT_00696f88);
  FUN_00405330(&DAT_0078d9e4,&DAT_00696f88);
  FUN_00405330(&DAT_0078d9e8,&DAT_00696f88);
  if (*(int *)PTR_DAT_0078692c != 0) {
    FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 100),&local_8);
    FUN_00405330(&DAT_0078d9e0,local_8);
    FUN_0040d194(&local_c);
    FUN_00405330(&DAT_0078d9e8,local_c);
  }
  uVar2 = *(int *)PTR_DAT_00786c48 == 0;
  if (!(bool)uVar2) {
    FUN_0040d194(&local_10);
    FUN_00405330(&DAT_0078d9e4,local_10);
    FUN_004056e8(DAT_0078d9e8,&DAT_00696f88);
    if ((bool)uVar2) {
      FUN_0040d194(&local_14);
      FUN_00405330(&DAT_0078d9e8,local_14);
    }
  }
  puVar6 = &DAT_00696f94;
  puVar4 = &DAT_00696fa4;
  uVar3 = DAT_0078d9e8;
  uVar5 = DAT_0078d9e4;
  uVar7 = DAT_0078d9e0;
  FUN_0040565c(&DAT_0078d9d8,5);
  FUN_004055e8(&local_18,&LAB_00696fbc,DAT_0078d9d8,uVar3,puVar4,uVar5,puVar6,uVar7);
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x2fc),local_18);
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uVar3;
  *in_FS_OFFSET = puVar6;
  puStack_3c = &LAB_00696f76;
  FUN_00405300(&local_18,5,puVar1);
  return;
}

