// rea decompile_all
// name: FUN_00472e74
// address: 0x472e74
// body: available
// range: 0x472e74-0x472f7f inclusive
// range: 0x472f9e-0x472fb7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x472ea5 (push 0x472fd8 followed by fs-segment stack chaining); handler 0x472fd8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x472ebf (push 0x472fb8 followed by fs-segment stack chaining); handler 0x472fb8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x472f09 (push 0x472f80 followed by fs-segment stack chaining); handler 0x472f80 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00472e74(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined *puVar4;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined1 **ppuVar6;
  undefined4 uStack_154;
  undefined1 *puStack_150;
  undefined1 *puStack_14c;
  undefined4 uStack_148;
  undefined4 uStack_144;
  undefined1 *puStack_140;
  undefined1 *puStack_13c;
  undefined4 uStack_138;
  undefined1 *puStack_134;
  undefined1 *puStack_130;
  undefined4 local_118;
  undefined1 local_114 [256];
  undefined1 *local_14;
  undefined1 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_118 = 0;
  local_9 = 0;
  if (param_2 != '\0') {
    puStack_130 = (undefined1 *)0x472e92;
    param_1 = (int *)FUN_00404724();
    param_3 = extraout_ECX;
    local_9 = extraout_DL;
  }
  puStack_134 = &LAB_00472fd8;
  uStack_138 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_138;
  puStack_13c = (undefined1 *)0x472eb4;
  puStack_130 = local_114 + 0x110;
  local_8 = param_1;
  (**(code **)(**(int **)PTR_DAT_007876cc + 0x14))();
  puStack_140 = &LAB_00472fb8;
  uStack_144 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_144;
  uStack_148 = 0;
  puStack_14c = (undefined1 *)0x472ed3;
  puStack_13c = local_114 + 0x110;
  (**(code **)(*local_8 + 0xe0))(local_8,0,param_3);
  puStack_14c = (undefined1 *)0x472edb;
  puVar4 = (undefined *)FUN_004042f0(local_8);
  puVar2 = puStack_140;
  if ((puVar4 == PTR_PTR_004701fc) || ((*(byte *)(local_8 + 7) & 0x10) != 0)) {
    *in_FS_OFFSET = uStack_148;
    puStack_140 = &LAB_00472fbf;
    iVar1 = **(int **)PTR_DAT_007876cc;
    uStack_144 = 0x472fb7;
    (**(code **)(iVar1 + 0x18))(*(int **)PTR_DAT_007876cc,iVar1,puVar2);
    return;
  }
  *(byte *)(local_8 + 0xbd) = *(byte *)(local_8 + 0xbd) | 1;
  puStack_150 = &LAB_00472f80;
  uStack_154 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_154;
  puStack_14c = local_114 + 0x110;
  cVar3 = FUN_004286b8(local_8,PTR_PTR_004701fc);
  if (cVar3 == '\0') {
    FUN_004042fc(*local_8,local_114);
    local_14 = local_114;
    local_10 = 4;
    ppuVar6 = &local_14;
    uVar5 = 0;
    FUN_004077e0(PTR_PTR_00786d80,&local_118);
    FUN_0041251c(PTR_DAT_00425e5c,1,local_118,uVar5,ppuVar6);
    FUN_00404c50();
  }
  *in_FS_OFFSET = uStack_154;
  *(byte *)(local_8 + 0xbd) = *(byte *)(local_8 + 0xbd) & 0xfe;
  return;
}

