// rea decompile_all
// name: FUN_005aaba8
// address: 0x5aaba8
// body: available
// range: 0x5aaba8-0x5aacd0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5aabc4 (push 0x5aacd1 followed by fs-segment stack chaining); handler 0x5aacd1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005aaba8(int *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_005aacd1;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = (int *)(**(code **)(*param_1 + 0x20))();
  iVar2 = FUN_005a58ec(param_1);
  if (iVar2 < 1) {
    iVar2 = (**(code **)(*(int *)param_1[6] + 0x14))();
    if (0 < iVar2) {
      (**(code **)(*local_8 + 0x40))(local_8,param_1[6]);
    }
  }
  else {
    FUN_0040d0a8(iVar2,&local_c);
    iVar2 = (**(code **)(*(int *)param_1[6] + 0x14))();
    if (iVar2 < 1) {
      (**(code **)(*local_8 + 0x38))(local_8,local_c);
    }
    else {
      iVar2 = (**(code **)(*(int *)param_1[6] + 0x14))();
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        local_10 = iVar2;
        do {
          iVar2 = (**(code **)(*(int *)param_1[6] + 0x14))();
          if (iVar3 < iVar2 + -1) {
            (**(code **)(*(int *)param_1[6] + 0xc))
                      ((int *)param_1[6],iVar3,&local_18,&DAT_005aacec,local_c);
            uVar4 = local_18;
            FUN_0040565c(&local_14,3);
            (**(code **)(*local_8 + 0x38))(local_8,local_14,*local_8,uVar4);
          }
          else {
            (**(code **)(*(int *)param_1[6] + 0xc))
                      ((int *)param_1[6],iVar3,&local_20,&LAB_005aacf8,local_c);
            uVar4 = local_20;
            FUN_0040565c(&local_1c,3);
            (**(code **)(*local_8 + 0x38))(local_8,local_1c,*local_8,uVar4);
          }
          iVar3 = iVar3 + 1;
          local_10 = local_10 + -1;
        } while (local_10 != 0);
        local_10 = 0;
      }
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005aacd8;
  puStack_34 = (undefined1 *)0x5aacc8;
  FUN_00405300(&local_20,4,puVar1);
  puStack_34 = (undefined1 *)0x5aacd0;
  FUN_004052dc(&local_c);
  return;
}

