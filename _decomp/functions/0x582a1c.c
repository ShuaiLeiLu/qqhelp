// rea decompile_all
// name: FUN_00582a1c
// address: 0x582a1c
// body: available
// range: 0x582a1c-0x582b4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x582a37 (push 0x582b4e followed by fs-segment stack chaining); handler 0x582b4e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00582a1c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_2c = &LAB_00582b4e;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_14 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
  if (-1 < local_14 + -1) {
    iVar5 = 0;
    do {
      iVar2 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar5);
      uVar3 = FUN_0040579c(*(undefined4 *)(iVar2 + 0x10));
      uVar4 = FUN_00460b1c(param_1);
      local_10 = FUN_0043e504(uVar4,uVar3);
      local_18 = FUN_00496560(*(undefined4 *)(param_1 + 0x22c));
      if (-1 < local_18 + -1) {
        local_c = 0;
        do {
          if (iVar5 == 0) {
            iVar2 = FUN_00496590(*(undefined4 *)(param_1 + 0x22c),local_c);
            FUN_00405374(&local_8,*(undefined4 *)(iVar2 + 0x24));
          }
          else {
            iVar2 = FUN_00496590(*(undefined4 *)(param_1 + 0x22c),local_c);
            iVar2 = (**(code **)(**(int **)(iVar2 + 8) + 0x14))();
            if (iVar5 <= iVar2) {
              iVar2 = FUN_00496590(*(undefined4 *)(param_1 + 0x22c),local_c);
              (**(code **)(**(int **)(iVar2 + 8) + 0xc))(*(int **)(iVar2 + 8),iVar5 + -1,&local_8);
            }
          }
          uVar3 = FUN_00460b1c(param_1);
          uVar4 = FUN_0040579c(local_8);
          iVar2 = FUN_0043e504(uVar3,uVar4);
          if (local_10 < iVar2) {
            local_10 = iVar2;
          }
          local_c = local_c + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
      uVar3 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar5);
      FUN_00495680(uVar3,local_10 + 0xe);
      iVar5 = iVar5 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00582b55;
  puStack_2c = (undefined1 *)0x582b4d;
  FUN_004052dc(&local_8,uStack_30,puVar1);
  return;
}

