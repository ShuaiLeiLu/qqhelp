// rea decompile_all
// name: FUN_00753374
// address: 0x753374
// body: available
// range: 0x753374-0x7534cb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7533a6 (push 0x7534cc followed by fs-segment stack chaining); handler 0x7534cc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00753374(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int *local_28;
  int local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_34 = 0;
  local_30 = 0;
  local_1c = 0;
  puStack_44 = (undefined1 *)0x75339b;
  local_8 = param_2;
  FUN_00405e38(&local_2c,PTR_DAT_005e580c);
  puStack_48 = &LAB_007534cc;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  local_c = 0xffffffff;
  local_18 = 0;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
            (*(int **)PTR_DAT_00786944,u_product_007534e4,&local_30);
  cVar2 = FUN_005e5b6c(local_30,&local_2c);
  while (cVar2 != '\0') {
    FUN_00405564(&local_1c,local_2c);
    local_10 = FUN_0040d250(local_1c,0);
    iVar3 = (**(code **)(*local_28 + 0x34))(local_28,u_qulity_007534f8);
    if (local_8 >> 0x1f == extraout_EDX && local_8 == iVar3) {
      FUN_00405b74(&local_34,local_1c);
      iVar3 = (**(code **)(**(int **)(param_1 + 0x68c) + 0x34))(*(int **)(param_1 + 0x68c),local_34)
      ;
      uVar4 = (**(code **)(*local_28 + 0x34))(local_28,u_needCrop_0075350c);
      local_14 = (**(code **)(*local_28 + 0x34))(local_28,u_needCropNum_00753524);
      local_20 = FUN_007087d8(param_1,uVar4);
      if (local_20 == 0) {
        iVar5 = 0;
      }
      else {
        iVar5 = *(int *)(local_20 + 8) / local_14;
      }
      if (local_18 < iVar3 + iVar5) {
        local_c = local_10;
        local_18 = iVar3 + iVar5;
      }
    }
    cVar2 = FUN_005e5c14(&local_2c);
  }
  FUN_005e5c8c(&local_2c);
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_007534d3;
  puStack_48 = (undefined1 *)0x7534ad;
  FUN_004059e8(&local_34,uStack_4c,puVar1);
  puStack_48 = (undefined1 *)0x7534b5;
  FUN_00407300(&local_30);
  puStack_48 = (undefined1 *)0x7534c3;
  FUN_00405f08(&local_2c,PTR_DAT_005e580c);
  puStack_48 = (undefined1 *)0x7534cb;
  FUN_004052dc(&local_1c);
  return;
}

