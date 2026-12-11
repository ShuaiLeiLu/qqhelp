// rea decompile_all
// name: FUN_00760284
// address: 0x760284
// body: available
// range: 0x760284-0x7604bb inclusive
// range: 0x7604c6-0x7604fc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7602b1 (push 0x76052d followed by fs-segment stack chaining); handler 0x76052d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7602d3 (push 0x7604fd followed by fs-segment stack chaining); handler 0x7604fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7602f2 (push 0x7604bc followed by fs-segment stack chaining); handler 0x7604bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00760284(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *in_FS_OFFSET;
  byte bVar6;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined1 local_28;
  undefined4 local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  bVar6 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  puStack_3c = (undefined1 *)0x7602a6;
  local_c = param_2;
  local_8 = param_1;
  FUN_00406bc4(param_2);
  puStack_40 = &LAB_0076052d;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x7602c8;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x50c) + 0x22c));
  puStack_4c = &LAB_007604fd;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x7602e7;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x50c) + 0xd8))();
  puStack_58 = &LAB_007604bc;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00406858(local_c);
  FUN_00406a34(local_8 + 0x7d8,PTR_DAT_00699b48,1,iVar2);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_10 = iVar2;
    do {
      puVar4 = (undefined4 *)(local_c + iVar3 * 0x48);
      puVar5 = (undefined4 *)(*(int *)(local_8 + 0x7d8) + iVar3 * 0x48);
      for (iVar2 = 0x12; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + (uint)bVar6 * -2 + 1;
        puVar5 = puVar5 + (uint)bVar6 * -2 + 1;
      }
      iVar3 = iVar3 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  iVar2 = FUN_00406858(*(undefined4 *)(local_8 + 0x7d8));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_10 = iVar2;
    do {
      iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x50c) + 0x22c));
      FUN_00496048(iVar2,0);
      FUN_0040d0a8(iVar3 + 1,&local_14);
      FUN_00495f98(iVar2,local_14);
      if (**(int **)(*(int *)(local_8 + 0x7d8) + 4 + iVar3 * 0x48) < 1) {
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_00760564);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      }
      else {
        FUN_00496048(iVar2,*(int *)(local_8 + 0x7d8) + iVar3 * 0x48);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                  (*(int **)(iVar2 + 8),
                   *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x7d8) + 4 + iVar3 * 0x48) + 8));
        if (*(int *)(*(int *)(*(int *)(local_8 + 0x7d8) + 4 + iVar3 * 0x48) + 0x10) < 0) {
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_00760544);
        }
        else {
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(local_8 + 0x7d8) + 4 + iVar3 * 0x48) + 0x10),&local_18);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_18);
        }
        local_2c = *(undefined4 *)(*(int *)(local_8 + 0x7d8) + 0x28 + iVar3 * 0x48);
        local_28 = 0;
        local_24 = *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x7d8) + 4 + iVar3 * 0x48) + 0x40);
        local_20 = 0;
        FUN_0040e878(s__d__d_00760554,&local_2c,1,&local_1c);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_1c);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      }
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      iVar3 = iVar3 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = (undefined1 *)0x7604db;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x50c),1);
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_00760504;
  puStack_4c = (undefined1 *)0x7604fc;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x50c) + 0x22c),uStack_50,puVar1);
  return;
}

