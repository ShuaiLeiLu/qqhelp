// rea decompile_all
// name: FUN_006e60a0
// address: 0x6e60a0
// body: available
// range: 0x6e60a0-0x6e623a inclusive
// range: 0x6e6245-0x6e625f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e60c1 (push 0x6e6260 followed by fs-segment stack chaining); handler 0x6e6260 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e60cf (push 0x6e623b followed by fs-segment stack chaining); handler 0x6e623b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e60a0(undefined4 param_1,int param_2,char param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_38 = &LAB_006e6260;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  puStack_44 = &LAB_006e623b;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_5 = param_3;
  local_20 = FUN_00429bc8(*(undefined4 *)(param_2 + 0x23c));
  if (-1 < local_20 + -1) {
    iVar5 = 0;
    do {
      if (local_5 == '\0') {
LAB_006e610d:
        local_1c = 0;
        FUN_004052dc(&local_10);
        iVar2 = FUN_00495824(*(undefined4 *)(param_2 + 0x23c),iVar5);
        uVar3 = FUN_0040579c(*(undefined4 *)(iVar2 + 0x10));
        uVar4 = FUN_00460b1c(param_2);
        local_18 = FUN_0043e504(uVar4,uVar3);
        local_24 = FUN_00496560(*(undefined4 *)(param_2 + 0x22c));
        if (-1 < local_24 + -1) {
          local_14 = 0;
          do {
            FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
            if (iVar5 == 0) {
              iVar2 = FUN_00496590(*(undefined4 *)(param_2 + 0x22c),local_14);
              FUN_00405374(&local_c,*(undefined4 *)(iVar2 + 0x24));
            }
            else {
              iVar2 = FUN_00496590(*(undefined4 *)(param_2 + 0x22c),local_14);
              iVar2 = (**(code **)(**(int **)(iVar2 + 8) + 0x14))();
              if (iVar5 <= iVar2) {
                iVar2 = FUN_00496590(*(undefined4 *)(param_2 + 0x22c),local_14);
                (**(code **)(**(int **)(iVar2 + 8) + 0xc))(*(int **)(iVar2 + 8),iVar5 + -1,&local_c)
                ;
              }
            }
            iVar2 = FUN_0040559c(local_c);
            if (local_1c < iVar2) {
              FUN_00405374(&local_10,local_c);
              local_1c = FUN_0040559c(local_c);
            }
            local_14 = local_14 + 1;
            local_24 = local_24 + -1;
          } while (local_24 != 0);
        }
        uVar3 = FUN_00460b1c(param_2);
        uVar4 = FUN_0040579c(local_10);
        iVar2 = FUN_0043e504(uVar3,uVar4);
        if (local_18 < iVar2) {
          local_18 = iVar2;
        }
        uVar3 = FUN_00495824(*(undefined4 *)(param_2 + 0x23c),iVar5);
        FUN_00495680(uVar3,local_18 + 0x10);
      }
      else {
        FUN_00495824(*(undefined4 *)(param_2 + 0x23c),iVar5);
        iVar2 = FUN_0049564c();
        if (iVar2 != -2) goto LAB_006e610d;
      }
      iVar5 = iVar5 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != 0);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_48;
  *in_FS_OFFSET = local_3c;
  puStack_34 = &LAB_006e6267;
  puStack_38 = (undefined1 *)0x6e625f;
  FUN_00405300(&local_10,2,puVar1);
  return;
}

