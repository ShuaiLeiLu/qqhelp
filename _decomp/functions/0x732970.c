// rea decompile_all
// name: FUN_00732970
// address: 0x732970
// body: available
// range: 0x732970-0x732cb3 inclusive
// range: 0x732cbe-0x732ce6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73299c (push 0x732ce7 followed by fs-segment stack chaining); handler 0x732ce7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7329aa (push 0x732cb4 followed by fs-segment stack chaining); handler 0x732cb4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00732970(int param_1,int *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_1c;
  int *local_18;
  int *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_2c = (undefined1 *)0x732991;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_30 = &LAB_00732ce7;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_00732cb4;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  iVar3 = 1;
  do {
    *(int *)(param_1 + 0x350 + iVar3 * 0x10) = iVar3;
    *(undefined4 *)(param_1 + 0x354 + iVar3 * 0x10) = 0;
    *(undefined4 *)(param_1 + 0x358 + iVar3 * 0x10) = 0;
    *(undefined1 *)(param_1 + 0x35c + iVar3 * 0x10) = 0;
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x25);
  *(undefined4 *)(param_1 + 0x350) = 0;
  *(undefined1 *)(param_1 + 0x34c) = 0;
  *(undefined4 *)(param_1 + 0x354) = 0;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = (**(code **)(*local_8 + 0x90))();
  if (-1 < *(int *)(iVar3 + 8) + -1) {
    iVar4 = 0;
    local_10 = *(int *)(iVar3 + 8);
    do {
      uVar2 = (**(code **)(*local_8 + 0x90))();
      FUN_005ecadc(uVar2,iVar4,&local_14);
      local_c = (**(code **)(*local_14 + 0x34))(local_14,&DAT_00732cfc);
      uVar2 = (**(code **)(*local_8 + 0x90))();
      FUN_005ecadc(uVar2,iVar4,&local_18);
      uVar2 = (**(code **)(*local_18 + 0x34))(local_18,u_status_00732d08);
      *(undefined4 *)(param_1 + 0x354 + local_c * 0x10) = uVar2;
      uVar2 = (**(code **)(*local_8 + 0x90))();
      FUN_005ecadc(uVar2,iVar4,&local_1c);
      uVar2 = (**(code **)(*local_1c + 0x34))(local_1c,u_type_00732d1c);
      *(undefined4 *)(param_1 + 0x358 + local_c * 0x10) = uVar2;
      uVar1 = *(uint *)(param_1 + 0x358 + local_c * 0x10);
      if (uVar1 < 2) {
LAB_00732bb8:
        if (*(int *)(param_1 + 0x354 + local_c * 0x10) == 1) {
          if (*(int *)(param_1 + 0x358 + local_c * 0x10) == 3) {
            *(int *)(param_1 + 0x354) = *(int *)(param_1 + 0x354) + 1;
          }
          *(undefined1 *)(param_1 + 0x35c + local_c * 0x10) = 0;
          if ((local_c % 6 != 0) && (local_c + 1 < 0x25)) {
            *(bool *)(param_1 + 0x36c + local_c * 0x10) =
                 *(int *)(param_1 + 0x364 + local_c * 0x10) == 0;
          }
          if ((local_c % 6 != 1) && (0 < local_c + -1)) {
            *(bool *)(param_1 + 0x34c + local_c * 0x10) =
                 *(int *)(param_1 + 0x344 + local_c * 0x10) == 0;
          }
          if (local_c + 6 < 0x25) {
            *(bool *)(param_1 + 0x3bc + local_c * 0x10) =
                 *(int *)(param_1 + 0x3b4 + local_c * 0x10) == 0;
          }
          if (0 < local_c + -6) {
            *(bool *)(param_1 + 0x2fc + local_c * 0x10) =
                 *(int *)(param_1 + 0x2f4 + local_c * 0x10) == 0;
          }
        }
      }
      else if (uVar1 == 2) {
LAB_00732ab7:
        if (*(int *)(param_1 + 0x354 + local_c * 0x10) == 2) {
          iVar3 = *(int *)(param_1 + 0x358 + local_c * 0x10);
          if (iVar3 == 2) {
            *(int *)(param_1 + 0x350) = *(int *)(param_1 + 0x350) + 1;
          }
          else if (iVar3 == 4) {
            *(undefined1 *)(param_1 + 0x34c) = 1;
          }
          *(undefined1 *)(param_1 + 0x35c + local_c * 0x10) = 0;
          if ((local_c % 6 != 0) && (local_c + 1 < 0x25)) {
            *(bool *)(param_1 + 0x36c + local_c * 0x10) =
                 *(int *)(param_1 + 0x364 + local_c * 0x10) == 0;
          }
          if ((local_c % 6 != 1) && (0 < local_c + -1)) {
            *(bool *)(param_1 + 0x34c + local_c * 0x10) =
                 *(int *)(param_1 + 0x344 + local_c * 0x10) == 0;
          }
          if (local_c + 6 < 0x25) {
            *(bool *)(param_1 + 0x3bc + local_c * 0x10) =
                 *(int *)(param_1 + 0x3b4 + local_c * 0x10) == 0;
          }
          if (0 < local_c + -6) {
            *(bool *)(param_1 + 0x2fc + local_c * 0x10) =
                 *(int *)(param_1 + 0x2f4 + local_c * 0x10) == 0;
          }
        }
      }
      else {
        if (uVar1 == 3) goto LAB_00732bb8;
        if (uVar1 == 4) goto LAB_00732ab7;
      }
      iVar4 = iVar4 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00732cee;
  puStack_30 = (undefined1 *)0x732cde;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,3);
  puStack_30 = (undefined1 *)0x732ce6;
  FUN_00407300(&local_8);
  return;
}

