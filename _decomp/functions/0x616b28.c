// rea decompile_all
// name: FUN_00616b28
// address: 0x616b28
// body: available
// range: 0x616b28-0x616c62 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x616b42 (push 0x616c63 followed by fs-segment stack chaining); handler 0x616c63 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00616b28(byte *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined1 local_20 [16];
  uint local_10;
  byte *local_c;
  undefined4 local_8;
  
  puStack_30 = local_20 + 0x1c;
  local_24 = 0;
  puStack_34 = &LAB_00616c63;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uVar1 = (**(code **)(**(int **)(*(int *)(param_4 + -4) + 8) + 0x24))();
  FUN_006126c4(*(undefined4 *)(*(int *)(param_4 + -4) + 0x20),uVar1);
  uVar2 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
  if (-1 < (int)((uVar2 & 0xffff) - 1)) {
    local_8 = 0;
    local_10 = uVar2 & 0xffff;
    do {
      if ((local_8 & 0x1f) == 0) {
        uVar2 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
        iVar3 = MulDiv(local_8,100,uVar2 & 0xffff);
        uVar1 = 0;
        FUN_0042742c(0,0,0,local_20,0);
        puVar5 = local_20;
        FUN_004077e0(&PTR_DAT_0060ebf8,&local_24);
        FUN_004045b4(*(undefined4 *)(*(int *)(param_4 + -4) + 4),*(undefined4 *)(param_4 + -4),1,
                     local_24,puVar5,uVar1,iVar3);
      }
      local_c = (byte *)(**(code **)**(undefined4 **)(param_4 + -8))
                                  (*(undefined4 **)(param_4 + -8),local_8);
      uVar2 = FUN_006158e0(*(undefined4 *)(param_4 + -4),3);
      uVar2 = uVar2 & 0xffff;
      if (-1 < (int)(uVar2 - 1)) {
        bVar4 = false;
        do {
          if (bVar4) {
            *param_1 = *local_c & 0xf;
            local_c = local_c + 1;
          }
          else {
            *param_1 = *local_c >> 4;
          }
          param_1 = param_1 + 1;
          bVar4 = (bool)(bVar4 ^ 1);
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
      }
      local_8 = local_8 + 1;
      local_10 = local_10 - 1;
    } while (local_10 != 0);
  }
  puVar5 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00616c6a;
  puStack_34 = (undefined1 *)0x616c62;
  FUN_004052dc(&local_24,uStack_38,puVar5);
  return;
}

