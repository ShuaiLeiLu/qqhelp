// rea decompile_all
// name: FUN_0073a474
// address: 0x73a474
// body: available
// range: 0x73a474-0x73a584 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73a498 (push 0x73a585 followed by fs-segment stack chaining); handler 0x73a585 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073a474(int param_1,undefined4 *param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined4 local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_2c = &LAB_0073a585;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_10 = 0xffffffff;
  *param_2 = 0xffffffff;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = (**(code **)(**(int **)(param_4 + -4) + 0x5c))(*(int **)(param_4 + -4),u_skill_0073a59c);
  iVar1 = *(int *)(iVar1 + 8);
  if (-1 < iVar1 + -1) {
    iVar4 = 0;
    do {
      uVar2 = (**(code **)(**(int **)(param_4 + -4) + 0x5c))
                        (*(int **)(param_4 + -4),u_skill_0073a59c);
      FUN_005ecadc(uVar2,iVar4,&local_14);
      iVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_index_0073a5ac);
      if (local_8 >> 0x1f == extraout_EDX && local_8 == iVar3) {
        uVar2 = (**(code **)(**(int **)(param_4 + -4) + 0x5c))
                          (*(int **)(param_4 + -4),u_skill_0073a59c);
        FUN_005ecadc(uVar2,iVar4,&local_18);
        uVar2 = (**(code **)(*local_18 + 0x34))(local_18,&DAT_0073a5bc);
        *local_c = uVar2;
        uVar2 = (**(code **)(**(int **)(param_4 + -4) + 0x5c))
                          (*(int **)(param_4 + -4),u_skill_0073a59c);
        FUN_005ecadc(uVar2,iVar4,&local_1c);
        local_10 = (**(code **)(*local_1c + 0x34))(local_1c,u_level_0073a5c8);
        break;
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0073a58c;
  puStack_2c = (undefined1 *)0x73a584;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,3);
  return;
}

