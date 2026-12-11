// rea decompile_all
// name: FUN_00736914
// address: 0x736914
// body: available
// range: 0x736914-0x736a6d inclusive
// range: 0x736a78-0x736aa5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736939 (push 0x736aa6 followed by fs-segment stack chaining); handler 0x736aa6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736947 (push 0x736a6e followed by fs-segment stack chaining); handler 0x736a6e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00736914(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 extraout_EDX;
  int iVar6;
  int *in_FS_OFFSET;
  undefined4 uVar7;
  int iStack_4c;
  undefined1 *puStack_48;
  int iStack_44;
  int local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  undefined1 *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  iStack_44 = (int)register0x00000010 + -4;
  local_24 = 0;
  local_28 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_3c = &LAB_00736aa6;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  puStack_48 = &LAB_00736a6e;
  iStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_4c;
  local_8 = param_1;
  iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0x5a4));
  if (-1 < iVar3 + -1) {
    local_c = 0;
    local_18 = iVar3;
    do {
      iVar3 = *(int *)(*(int *)(local_8 + 0x5a4) + local_c * 4);
      if (iVar3 != 0) {
        local_14 = FUN_00735650(local_8,iVar3);
        do {
          if (*(int *)(local_14 + 0x18) <= *(int *)(local_14 + 0x14)) break;
          iVar6 = *(int *)(local_14 + 0x18) - *(int *)(local_14 + 0x14);
          iVar3 = (int)register0x00000010 + -4;
          iVar4 = FUN_00736654(iVar6);
          if (iVar4 < 1) break;
          FUN_0040d0a8(iVar4,&local_20,iVar3);
          FUN_004055a4(&local_20,s__crop_num_00736abc);
          FUN_00405b74(&local_1c,local_20);
          uVar5 = (**(code **)(**(int **)(local_8 + 0x310) + 0x34))
                            (*(int **)(local_8 + 0x310),local_1c);
          uVar7 = extraout_EDX;
          FUN_0040d0a8(iVar4,&local_28);
          FUN_004055a4(&local_28,s__addNum_00736ad0);
          FUN_00405b74(&local_24,local_28);
          iVar3 = **(int **)PTR_DAT_00786550;
          (**(code **)(iVar3 + 0x34))(*(int **)PTR_DAT_00786550,local_24,iVar3,uVar5,uVar7);
          FUN_00406420(iVar6,iVar6 >> 0x1f);
          puStack_48 = (undefined1 *)FUN_0043da94();
          iStack_4c = local_c;
          local_10 = puStack_48;
          cVar2 = FUN_00736ad8(local_8,*(undefined4 *)(local_14 + 4),iVar4);
        } while (cVar2 != '\0');
      }
      local_c = local_c + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = iStack_4c;
  *in_FS_OFFSET = local_40;
  puStack_38 = &LAB_00736aad;
  puStack_3c = (undefined1 *)0x736a8d;
  FUN_004052dc(&local_28,local_40,puVar1);
  puStack_3c = (undefined1 *)0x736a95;
  FUN_004059e8(&local_24);
  puStack_3c = (undefined1 *)0x736a9d;
  FUN_004052dc(&local_20);
  puStack_3c = (undefined1 *)0x736aa5;
  FUN_004059e8(&local_1c);
  return;
}

