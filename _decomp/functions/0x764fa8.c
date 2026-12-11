// rea decompile_all
// name: FUN_00764fa8
// address: 0x764fa8
// body: available
// range: 0x764fa8-0x76518c inclusive
// range: 0x765197-0x7651cd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x764fd2 (push 0x7651fe followed by fs-segment stack chaining); handler 0x7651fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x764ff4 (push 0x7651ce followed by fs-segment stack chaining); handler 0x7651ce lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765013 (push 0x76518d followed by fs-segment stack chaining); handler 0x76518d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00764fa8(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_18 = 0;
  local_14 = 0;
  puStack_28 = (undefined1 *)0x764fc7;
  local_c = param_2;
  local_8 = param_1;
  FUN_00406bc4(param_2);
  puStack_2c = &LAB_007651fe;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x764fe9;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c));
  puStack_38 = &LAB_007651ce;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x765008;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x510) + 0xd8))();
  puStack_44 = &LAB_0076518d;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_00406858(local_c);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    local_10 = iVar3;
    do {
      FUN_0040d0a8(iVar4 + 1,&local_14);
      (**(code **)(**(int **)(local_8 + 0x510) + 0xd4))
                (*(int **)(local_8 + 0x510),local_14,local_c + iVar4 * 0x20);
      if (*(int *)(local_c + 4 + iVar4 * 0x20) < 1) {
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),&DAT_00765224);
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
      }
      else {
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))
                  (*(int **)(iVar3 + 8),*(undefined4 *)(*(int *)(local_c + 8 + iVar4 * 0x20) + 8));
        if (*(int *)(*(int *)(local_c + 8 + iVar4 * 0x20) + 0x10) < 0) {
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
          (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),&DAT_00765214);
        }
        else {
          FUN_0040d0a8(*(undefined4 *)(*(int *)(local_c + 8 + iVar4 * 0x20) + 0x10),&local_18);
          uVar2 = local_18;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
          (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),uVar2);
        }
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
      }
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),iVar4);
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
      iVar4 = iVar4 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_48;
  puStack_40 = (undefined1 *)0x7651ac;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x510),1);
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_007651d5;
  puStack_38 = (undefined1 *)0x7651cd;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x510) + 0x22c),uStack_3c,puVar1);
  return;
}

