// rea decompile_all
// name: FUN_0062a5e8
// address: 0x62a5e8
// body: available
// range: 0x62a5e8-0x62a79c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62a60b (push 0x62a79d followed by fs-segment stack chaining); handler 0x62a79d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062a5e8(int param_1,short param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_0062a79d;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_5 = *PTR_DAT_0078765c;
  local_c = param_3;
  FUN_004054c4(&local_14,local_5);
  sVar2 = FUN_004058e0(local_14,param_1);
  if (sVar2 < 1) {
    if (param_2 < 1) {
      if (param_2 == 0) {
        FUN_00405374(&local_10,param_1);
      }
      else {
        puVar5 = &local_10;
        iVar3 = FUN_0040559c(param_1);
        uVar4 = (uint)param_2;
        FUN_004057fc(param_1,1,iVar3 + uVar4,puVar5);
        iVar3 = FUN_0040559c(local_10);
        if (0x34 < *(byte *)(param_1 + iVar3)) {
          FUN_0062a4a8(&local_10);
        }
        if (0x7fffffff < uVar4) {
          do {
            FUN_004055a4(&local_10,&DAT_0062a7b4);
            uVar4 = uVar4 + 1;
          } while (uVar4 != 0);
        }
      }
    }
    else {
      FUN_00405374(&local_10,param_1);
    }
  }
  else if (param_2 < 1) {
    if (param_2 == 0) {
      FUN_004057fc(param_1,1,sVar2 + -1,&local_10);
      iVar3 = FUN_0040559c(local_10);
      if (0x34 < *(byte *)(param_1 + 1 + iVar3)) {
        FUN_0062a4a8(&local_10);
      }
    }
    else {
      FUN_004057fc(param_1,1,(int)sVar2 + (int)param_2 + -1,&local_10);
      iVar3 = FUN_0040559c(local_10);
      if (0x34 < *(byte *)(param_1 + iVar3)) {
        FUN_0062a4a8(&local_10);
      }
      uVar4 = (uint)param_2;
      if (0x7fffffff < uVar4) {
        do {
          FUN_004055a4(&local_10,&DAT_0062a7b4);
          uVar4 = uVar4 + 1;
        } while (uVar4 != 0);
      }
    }
  }
  else {
    FUN_004057fc(param_1,1,(int)sVar2 + (int)param_2,&local_10);
    iVar3 = FUN_0040559c(local_10);
    if (0x34 < *(byte *)(param_1 + iVar3)) {
      FUN_0062a4a8(&local_10);
    }
  }
  FUN_00405330(local_c,local_10);
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0062a7a4;
  puStack_28 = (undefined1 *)0x62a79c;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

