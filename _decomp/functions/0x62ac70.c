// rea decompile_all
// name: FUN_0062ac70
// address: 0x62ac70
// body: available
// range: 0x62ac70-0x62ae4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62ac95 (push 0x62ae4e followed by fs-segment stack chaining); handler 0x62ae4e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062ac70(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int local_28;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_3c = &LAB_0062ae4e;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  iVar2 = FUN_0062a7f4(param_1,param_2);
  if (iVar2 < 0) {
    FUN_00405374(&local_10,param_1);
    FUN_00405374(&local_c,param_2);
    FUN_00405330(param_3,&DAT_0062ae64);
  }
  else {
    FUN_00405374(&local_c,param_1);
    FUN_00405374(&local_10,param_2);
    FUN_004052dc(param_3);
  }
  if ((local_c == 0) || (uVar4 = 0, local_10 == 0)) {
    uVar4 = local_c == 0;
    if ((bool)uVar4) {
      FUN_004055e8(param_3,&DAT_0062ae64,local_10);
    }
    else {
      FUN_00405330(param_3,local_c);
    }
  }
  FUN_004056e8(local_c,&DAT_0062ae70);
  if (!(bool)uVar4) {
    FUN_004056e8(local_10,&DAT_0062ae70);
    if (!(bool)uVar4) {
      local_21 = 0;
      local_14 = FUN_0040579c(local_c);
      local_18 = FUN_0040579c(local_10);
      iVar2 = FUN_0040559c(local_c);
      local_1c = FUN_0040559c(local_10);
      local_28 = FUN_0043db50(iVar2,local_1c);
      FUN_004052dc(param_3);
      if (0 < local_28) {
        iVar3 = 1;
        do {
          local_20 = local_1c - iVar3;
          if (iVar2 < iVar3) {
            local_22 = 0x30;
          }
          else {
            local_22 = *(undefined1 *)(local_14 + (iVar2 - iVar3));
          }
          if (local_1c < iVar3) {
            local_23 = 0x30;
          }
          else {
            local_23 = *(undefined1 *)(local_18 + local_20);
          }
          FUN_0062aac0(CONCAT31((int3)((uint)&local_8 >> 8),local_22),local_23,&local_21,&local_8);
          FUN_004055e8(param_3,local_8,*param_3);
          iVar3 = iVar3 + 1;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
      if (*param_3 == 0) {
        FUN_00405330(param_3,&DAT_0062ae70);
      }
      goto LAB_0062ae33;
    }
  }
  FUN_004056e8(local_10,&DAT_0062ae70);
  if ((bool)uVar4) {
    FUN_00405330(param_3,local_c);
  }
  else {
    FUN_004056e8(local_c,&DAT_0062ae70);
    if ((bool)uVar4) {
      FUN_00405330(param_3,&DAT_0062ae70);
    }
    else {
      FUN_00405330(param_3,local_10);
    }
  }
LAB_0062ae33:
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0062ae55;
  puStack_3c = (undefined1 *)0x62ae4d;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

