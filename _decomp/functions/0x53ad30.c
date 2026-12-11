// rea decompile_all
// name: FUN_0053ad30
// address: 0x53ad30
// body: available
// range: 0x53ad30-0x53af35 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053ad30(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int local_44;
  POINT local_40;
  LONG local_38;
  LONG local_34;
  LONG local_30;
  LONG local_2c;
  LONG local_28;
  LONG local_24;
  LONG local_20;
  LONG local_1c;
  LONG local_18;
  LONG local_14;
  
  if (*(char *)(param_1 + 0x49) == '\x01') {
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') {
      iVar1 = *(int *)PTR_DAT_007872e8;
      iVar4 = *(int *)(iVar1 + 0x264);
      uVar2 = FUN_00460b1c(iVar4);
      iVar3 = FUN_00530800(uVar2,*(undefined4 *)(iVar1 + 0x280),1);
      iVar4 = iVar3 + *(int *)(iVar4 + 0x40) + *(int *)(*(int *)(iVar1 + 0x264) + 0x16c) + 1;
      uVar2 = FUN_00460b1c(*(undefined4 *)(iVar1 + 0x264));
      iVar3 = FUN_00530854(uVar2,*(undefined4 *)(iVar1 + 0x280),1);
      iVar3 = iVar3 * 2 + *(int *)(*(int *)(iVar1 + 0x264) + 0x44);
      iVar5 = FUN_00532494(iVar1,CONCAT31((int3)((uint)*(int *)(iVar1 + 0x264) >> 8),1));
      iVar3 = iVar3 + iVar5;
      iVar5 = FUN_00539f1c(iVar1);
      iVar6 = FUN_0053a60c(iVar1);
      iVar5 = iVar5 * iVar6;
      uVar7 = FUN_00539c8c(iVar1);
      local_34 = iVar3 + iVar5 * (uVar7 & 0x7f) + *(int *)(*(int *)(iVar1 + 0x264) + 0x16c) + -2;
      param_2 = param_2 + iVar4;
      local_44 = param_3 + local_34;
    }
    else {
      iVar4 = 0;
      local_34 = 0;
      local_44 = param_3;
    }
    if (DAT_0078cc44 == '\0') {
      local_40.x = DAT_0078cc54 + iVar4;
      local_40.y = DAT_0078cc50 + local_34;
      local_34 = DAT_0078cc58 + local_34;
      local_30 = DAT_0078cc5c + iVar4;
      local_38 = local_40.x;
      local_2c = local_34;
      local_28 = local_30;
      local_24 = local_40.y;
      local_20 = local_40.x;
      local_1c = local_40.y;
      Polyline(DAT_0078cc4c,&local_40,5);
    }
    else {
      FUN_00407b80(param_2,local_44,&local_18);
      local_40.x = local_18;
      local_40.y = local_14;
      FUN_00407b80(param_2,*(int *)(*(int *)(param_1 + 0x264) + 0x4c) + local_44,&local_18);
      local_38 = local_18;
      local_34 = local_14;
      FUN_00407b80(*(int *)(*(int *)(param_1 + 0x264) + 0x48) + param_2,
                   *(int *)(*(int *)(param_1 + 0x264) + 0x4c) + local_44,&local_18);
      local_30 = local_18;
      local_2c = local_14;
      FUN_00407b80(*(int *)(*(int *)(param_1 + 0x264) + 0x48) + param_2,local_44,&local_18);
      local_28 = local_18;
      local_24 = local_14;
      FUN_00407b80(param_2,local_44,&local_18);
      local_20 = local_18;
      local_1c = local_14;
      Polyline(DAT_0078cc4c,&local_40,5);
    }
  }
  return;
}

