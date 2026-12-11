// rea decompile_all
// name: FUN_006c1384
// address: 0x6c1384
// body: available
// range: 0x6c1384-0x6c146f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c139d (push 0x6c14a5 followed by fs-segment stack chaining); handler 0x6c14a5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c13ba (push 0x6c1470 followed by fs-segment stack chaining); handler 0x6c1470 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c1384(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  int *local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (int *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  local_1c = 0;
  puStack_30 = &LAB_006c14a5;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6c13ac;
  local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_3c = &LAB_006c1470;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x5c))
                    (*(int **)(in_stack_00000004 + -4),u_fish_info_006c14bc);
  FUN_005ecadc(uVar2,*(undefined4 *)(in_stack_00000004 + -8),&local_18);
  (**(code **)(*local_18 + 0x4c))(local_18,u_cycle_006c14d4,&local_14);
  FUN_00405564(&local_10,local_14);
  FUN_0042b0d4(local_c,local_10);
  iVar3 = (**(code **)(*local_c + 0x14))();
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      (**(code **)(*local_c + 0xc))(local_c,iVar4,&local_1c);
      uVar2 = FUN_0040d214(local_1c);
      *(undefined4 *)
       (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0xc) + 8) +
                *(int *)(in_stack_00000004 + -8) * 4) + 0xc + iVar4 * 4) = uVar2;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = puStack_38;
  local_8 = *(undefined4 *)
             (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0xc) + 8) +
                      *(int *)(in_stack_00000004 + -8) * 4) + 0x14);
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_006c1477;
  puStack_3c = (undefined1 *)0x6c146f;
  FUN_004043ac(local_c,uStack_40,puVar1);
  return;
}

