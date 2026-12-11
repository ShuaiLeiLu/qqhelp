// rea decompile_all
// name: FUN_0060eedc
// address: 0x60eedc
// body: available
// range: 0x60eedc-0x60efb0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60eefb (push 0x60efb1 followed by fs-segment stack chaining); handler 0x60efb1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060eedc(int *param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  undefined1 *puVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18;
  undefined4 local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_2c = &LAB_0060efb1;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_c = param_2;
  local_8 = param_1;
  local_18 = (**(code **)(*param_2 + 0x14))();
  if (-1 < local_18 + -1) {
    local_10 = 0;
    do {
      iVar1 = *local_c;
      (**(code **)(iVar1 + 0xc))(local_c,local_10,&local_14);
      uVar4 = FUN_0040559c(local_14);
      uVar2 = uVar4;
      if (0xff < (int)uVar4) {
        uVar2 = CONCAT31((int3)((uint)iVar1 >> 8),0xff);
      }
      while (0 < (int)uVar4) {
        uVar4 = uVar4 - (uVar2 & 0xff);
        FUN_0060ee4c(local_8,uVar2);
        uVar5 = FUN_0040579c(local_14);
        (**(code **)(*local_8 + 0x10))(local_8,uVar5,uVar2 & 0xff);
        FUN_0040583c(&local_14,1,uVar2 & 0xff);
        if ((int)uVar4 < (int)(uVar2 & 0xff)) {
          uVar2 = uVar4;
        }
      }
      local_10 = local_10 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  FUN_0060ee4c(local_8,0);
  puVar3 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0060efb8;
  puStack_2c = (undefined1 *)0x60efb0;
  FUN_004052dc(&local_14,uStack_30,puVar3);
  return;
}

