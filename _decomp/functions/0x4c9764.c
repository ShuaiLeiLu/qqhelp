// rea decompile_all
// name: FUN_004c9764
// address: 0x4c9764
// body: available
// range: 0x4c9764-0x4c986d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c9792 (push 0x4c986e followed by fs-segment stack chaining); handler 0x4c986e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c9764(undefined4 *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined1 local_10c [256];
  undefined4 local_c;
  undefined1 local_5;
  
  local_c = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_128 = (undefined1 *)0x4c9780;
    param_1 = (undefined4 *)FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_12c = &LAB_004c986e;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  puStack_128 = local_10c + 0x108;
  FUN_004322c8(param_1,0,param_3);
  cVar3 = FUN_00404544(param_3,DAT_007750d8);
  uVar5 = 0;
  if (cVar3 == '\0') {
    uVar5 = 1;
    param_1[0xd] = 0;
    FUN_004124e0(PTR_DAT_0040ba38,1,*(undefined4 *)PTR_DAT_00786ba4);
    FUN_00404c50();
  }
  uVar4 = FUN_0057078c(PTR_PTR_0056b50c,1,param_1,1);
  param_1[0xc] = uVar4;
  FUN_004042fc(*param_1,local_10c);
  FUN_00405540(&local_c,local_10c);
  FUN_004056e8(*(undefined4 *)(param_1[0xc] + 8),local_c);
  if (((bool)uVar5) || (*(int *)(param_1[0xc] + 8) == 0)) {
    FUN_0056e244(param_1[0xc],s_GROUPBOX_004c989c);
  }
  puVar2 = puStack_128;
  *(undefined4 *)(param_1[0xc] + 0x50) = 0xe2;
  param_1[0xd] = param_3;
  *(undefined4 *)(param_1[0xc] + 0x44) = param_3;
  iVar1 = param_1[0xd];
  if (iVar1 != 0) {
    param_1[0xe] = *(undefined4 *)(iVar1 + 0x38);
    param_1[0xf] = *(undefined4 *)(iVar1 + 0x3c);
    iVar1 = param_1[0xd];
    *(undefined4 **)(iVar1 + 0x3c) = param_1;
    *(undefined1 **)(iVar1 + 0x38) = &LAB_004c9a74;
  }
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_004c9875;
  puStack_12c = (undefined1 *)0x4c986d;
  FUN_004052dc(&local_c,uStack_130,puVar2);
  return;
}

