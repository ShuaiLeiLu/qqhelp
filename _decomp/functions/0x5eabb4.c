// rea decompile_all
// name: FUN_005eabb4
// address: 0x5eabb4
// body: available
// range: 0x5eabb4-0x5eadd5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eabe0 (push 0x5eadd6 followed by fs-segment stack chaining); handler 0x5eadd6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005eabb4(uint param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_24 = (undefined1 *)0x5eabd5;
  local_c = param_3;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_28 = &LAB_005eadd6;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005ea07c(u_length_005eade8,local_8,&local_10);
  cVar1 = FUN_005e5b5c(local_10);
  if (cVar1 == '\0') goto LAB_005eadad;
  if (cVar1 != '\x05') {
    if (*(int *)(param_4 + 0xc) != 0) {
      (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),0,0);
    }
    goto LAB_005eadad;
  }
  uVar2 = (**(code **)(*local_10 + 0x94))();
  FUN_005edd7c(uVar2,&PTR_DAT_005eadfc,&local_14);
  iVar4 = (int)param_1 >> 0x1f;
  if (local_14 != (int *)0x0) {
    uVar3 = (**(code **)(*local_14 + 0x80))();
    if (iVar4 == extraout_EDX) {
      if (param_1 < uVar3) {
LAB_005eac53:
        if (*(int *)(param_4 + 0xc) != 0) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),7,local_c);
        }
      }
    }
    else if (iVar4 < extraout_EDX) goto LAB_005eac53;
  }
  uVar2 = (**(code **)(*local_10 + 0x94))();
  FUN_005edd7c(uVar2,&DAT_005eae08,&local_14);
  if (local_14 != (int *)0x0) {
    uVar3 = (**(code **)(*local_14 + 0x80))();
    if (iVar4 == extraout_EDX_00) {
      if (uVar3 < param_1) {
LAB_005eacb2:
        if (*(int *)(param_4 + 0xc) != 0) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),7,local_c);
        }
      }
    }
    else if (extraout_EDX_00 < iVar4) goto LAB_005eacb2;
  }
  uVar2 = (**(code **)(*local_10 + 0x94))();
  FUN_005edd7c(uVar2,u_minex_005eae14,&local_14);
  if (local_14 != (int *)0x0) {
    uVar3 = (**(code **)(*local_14 + 0x80))();
    if (iVar4 == extraout_EDX_01) {
      if (param_1 <= uVar3) {
LAB_005ead11:
        if (*(int *)(param_4 + 0xc) != 0) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),7,local_c);
        }
      }
    }
    else if (iVar4 <= extraout_EDX_01) goto LAB_005ead11;
  }
  uVar2 = (**(code **)(*local_10 + 0x94))();
  FUN_005edd7c(uVar2,u_maxex_005eae24,&local_14);
  if (local_14 != (int *)0x0) {
    uVar3 = (**(code **)(*local_14 + 0x80))();
    if (iVar4 == extraout_EDX_02) {
      if (param_1 < uVar3) goto LAB_005eadad;
    }
    else if (iVar4 < extraout_EDX_02) goto LAB_005eadad;
    if (*(int *)(param_4 + 0xc) != 0) {
      (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),7,local_c);
    }
  }
LAB_005eadad:
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005eaddd;
  puStack_28 = (undefined1 *)0x5eadcd;
  FUN_00405f54(&local_14,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x5eadd5;
  FUN_00407300(&local_8);
  return;
}

