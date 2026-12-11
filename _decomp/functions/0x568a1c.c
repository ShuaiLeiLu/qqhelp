// rea decompile_all
// name: FUN_00568a1c
// address: 0x568a1c
// body: available
// range: 0x568a1c-0x568b52 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x568a35 (push 0x568b53 followed by fs-segment stack chaining); handler 0x568b53 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00568a1c(int param_1,undefined4 param_2)

{
  byte bVar1;
  bool bVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined2 extraout_var;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_00568b53;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  if (_DAT_00568b64 <= (float10)*(double *)(*(int *)(param_1 + 0x7888) + 0x10)) {
    puVar3 = (undefined1 *)((int)register0x00000010 + -4);
    if (_DAT_00568ca8 < (float10)*(double *)(*(int *)(param_1 + 0x7888) + 0x10)) {
      bVar1 = *(byte *)(param_1 + 0x75);
      uVar5 = ~CONCAT31((int3)((uint)param_2 >> 8),DAT_00568cb4);
      FUN_005685f4(param_1,CONCAT31((int3)(uVar5 >> 8),(byte)uVar5 & *(byte *)(param_1 + 0x75)));
      FUN_004535d0(s_This_version_of_the_skin_have_no_00568cc4,0,CONCAT22(extraout_var,DAT_00568cb8)
                   ,0);
      puVar3 = puStack_24;
      if ((bVar1 & 2) != 0) {
        FUN_005685f4(param_1,DAT_00568cb4 | *(byte *)(param_1 + 0x75));
        puVar3 = puStack_24;
      }
    }
  }
  else {
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      bVar2 = false;
      puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
      iVar4 = FUN_0040332c();
      if (0 < iVar4) {
        iVar4 = FUN_0040332c();
        uVar6 = iVar4 == 0;
        if (0 < iVar4) {
          local_8 = 1;
          do {
            FUN_00403394(local_8,&local_10);
            FUN_0040c860(local_10,&local_c);
            FUN_004056e8(local_c,s__actest_00568b78);
            if ((bool)uVar6) {
              bVar2 = true;
              break;
            }
            local_8 = local_8 + 1;
            iVar4 = iVar4 + -1;
            uVar6 = iVar4 == 0;
          } while (!(bool)uVar6);
        }
      }
      puVar3 = puStack_24;
      if (!bVar2) goto LAB_00568b38;
    }
    FUN_0040565c(&local_14,7);
    FUN_004536c8(local_14);
    puVar3 = puStack_24;
  }
LAB_00568b38:
  puStack_24 = puVar3;
  puVar3 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00568b5a;
  puStack_28 = (undefined1 *)0x568b52;
  FUN_00405300(&local_14,3,puVar3);
  return;
}

