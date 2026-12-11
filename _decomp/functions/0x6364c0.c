// rea decompile_all
// name: FUN_006364c0
// address: 0x6364c0
// body: available
// range: 0x6364c0-0x6365f5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6364ea (push 0x6365f6 followed by fs-segment stack chaining); handler 0x6365f6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006364c0(int *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uStack_1b0;
  undefined1 *puStack_1ac;
  undefined1 *puStack_1a8;
  undefined4 local_198;
  undefined1 *local_194;
  undefined1 local_190;
  undefined1 local_18c [64];
  undefined4 local_14c;
  undefined1 local_148 [256];
  byte local_48;
  char local_47;
  undefined4 local_8;
  
  puStack_1a8 = local_148 + 0x144;
  local_198 = 0;
  local_14c = 0;
  puStack_1ac = &LAB_006365f6;
  uStack_1b0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1b0;
  local_8 = param_2;
  FUN_004042fc(*param_1,local_148);
  FUN_0040399c(&local_48,local_148,0x3f);
  iVar4 = 1;
  uVar5 = (uint)local_48;
  if (local_47 == 'T') {
    iVar4 = 2;
  }
  if (4 < (int)(uVar5 - iVar4)) {
    FUN_00403124(&local_48,uVar5 - 4,5,local_18c);
    FUN_00405540(&local_14c,local_18c);
    iVar3 = FUN_0040c900(local_14c,s_FIELD_0063660c);
    if (iVar3 == 0) {
      uVar5 = uVar5 - 5;
    }
  }
  uVar6 = 0;
  FUN_00403124(&local_48,iVar4,(uVar5 + 1) - iVar4,local_18c);
  local_194 = local_18c;
  local_190 = 4;
  FUN_0040e8a4(local_8,&DAT_0063661c,&local_194,uVar6);
  cVar2 = (**(code **)(*param_1 + 0x84))();
  if (cVar2 == '\0') {
    FUN_0040c978(*local_8,&local_198);
    FUN_00405330(local_8,local_198);
  }
  puVar1 = puStack_1a8;
  *in_FS_OFFSET = uStack_1b0;
  puStack_1a8 = &LAB_006365fd;
  puStack_1ac = (undefined1 *)0x6365ea;
  FUN_004052dc(&local_198,uStack_1b0,puVar1);
  puStack_1ac = (undefined1 *)0x6365f5;
  FUN_004052dc(&local_14c);
  return;
}

