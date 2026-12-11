// rea decompile_all
// name: FUN_0076d210
// address: 0x76d210
// body: available
// range: 0x76d210-0x76d3fb inclusive
// range: 0x76d406-0x76d43c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d240 (push 0x76d46d followed by fs-segment stack chaining); handler 0x76d46d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d262 (push 0x76d43d followed by fs-segment stack chaining); handler 0x76d43d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d281 (push 0x76d3fc followed by fs-segment stack chaining); handler 0x76d3fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076d210(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  puStack_38 = (undefined1 *)0x76d235;
  local_c = param_2;
  local_8 = param_1;
  FUN_00406bc4(param_2);
  puStack_3c = &LAB_0076d46d;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x76d257;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x590) + 0x22c));
  puStack_48 = &LAB_0076d43d;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x76d276;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x590) + 0xd8))();
  puStack_54 = &LAB_0076d3fc;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00406858(local_c);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    local_14 = iVar2;
    do {
      iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x590) + 0x22c));
      FUN_00496048(iVar2,0);
      FUN_0040d0a8(iVar4 + 1,&local_1c);
      FUN_00495f98(iVar2,local_1c);
      if (*(int *)(local_c + 4 + iVar4 * 0x28) == 0) {
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&LAB_0076d49c);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      }
      else {
        FUN_00496048(iVar2,local_c + iVar4 * 0x28);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                  (*(int **)(iVar2 + 8),*(undefined4 *)(*(int *)(local_c + 4 + iVar4 * 0x28) + 0x20)
                  );
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(local_c + 4 + iVar4 * 0x28) + 0x28));
        if (-1 < iVar3 + -2) {
          local_18 = iVar3 + -1;
          local_10 = 0;
          do {
            if (local_10 < (int)(uint)*(byte *)(local_c + 8 + iVar4 * 0x28)) {
              (**(code **)(**(int **)(iVar2 + 8) + 0xc))(*(int **)(iVar2 + 8),1,&local_20);
              FUN_004055a4(&local_20,&DAT_0076d484);
              (**(code **)(**(int **)(iVar2 + 8) + 0x20))(*(int **)(iVar2 + 8),1,local_20);
            }
            else {
              (**(code **)(**(int **)(iVar2 + 8) + 0xc))(*(int **)(iVar2 + 8),1,&local_24);
              FUN_004055a4(&local_24,&DAT_0076d490);
              (**(code **)(**(int **)(iVar2 + 8) + 0x20))(*(int **)(iVar2 + 8),1,local_24);
            }
            local_10 = local_10 + 1;
            local_18 = local_18 + -1;
          } while (local_18 != 0);
        }
        FUN_0040d0a8(*(undefined4 *)(local_c + 0x18 + iVar4 * 0x28),&local_28);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_28);
      }
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      iVar4 = iVar4 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  *in_FS_OFFSET = uStack_58;
  puStack_50 = (undefined1 *)0x76d41b;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x590),1);
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_0076d444;
  puStack_48 = (undefined1 *)0x76d43c;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x590) + 0x22c),uStack_4c,puVar1);
  return;
}

