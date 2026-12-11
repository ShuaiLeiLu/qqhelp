// rea decompile_all
// name: FUN_004c93a4
// address: 0x4c93a4
// body: available
// range: 0x4c93a4-0x4c948d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c93c7 (push 0x4c948e followed by fs-segment stack chaining); handler 0x4c948e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c93a4(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
  undefined1 local_1c [8];
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)0x4c93bc;
  FUN_00405e38(&local_20,PTR_DAT_004d4a90);
  puStack_30 = &LAB_004c948e;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = local_1c + 0x18;
  cVar2 = FUN_0056e41c(*(undefined4 *)(*(int *)(param_1 + 0xc) + 0xc0),0);
  if (cVar2 == '\0') {
    FUN_004c94b0(param_1);
  }
  else {
    FUN_004c94b0(param_1);
    FUN_00405374(local_1c,s_CHECKBOX_004c94a4);
    local_8 = 0xffffffff;
    local_10 = 0xffffffff;
    local_c = 0xffffffff;
    local_14 = 0xffffffff;
    local_20 = 0;
    uVar5 = 0;
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0xc) + 0xc0));
    iVar4 = FUN_004e5c98(PTR_PTR_004d569c,1,*(undefined4 *)(*(int *)(param_1 + 4) + 0x254),1,
                         &local_20,uVar3,uVar5);
    *(int *)(param_1 + 8) = iVar4;
    *(undefined4 *)(iVar4 + 0xa0) = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(iVar4 + 0xa4) = *(undefined4 *)(*(int *)(param_1 + 0xc) + 0xc0);
    *(undefined4 *)(iVar4 + 0xa8) = *(undefined4 *)(param_1 + 0xc);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004c9495;
  puStack_30 = (undefined1 *)0x4c948d;
  FUN_00405f08(&local_20,PTR_DAT_004d4a90,puVar1);
  return;
}

