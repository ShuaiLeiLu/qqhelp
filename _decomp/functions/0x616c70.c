// rea decompile_all
// name: FUN_00616c70
// address: 0x616c70
// body: available
// range: 0x616c70-0x616db4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x616c8b (push 0x616db5 followed by fs-segment stack chaining); handler 0x616db5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00616c70(undefined1 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_28;
  undefined1 local_24 [16];
  uint local_14;
  byte *local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_34 = local_24 + 0x20;
  local_28 = 0;
  puStack_38 = &LAB_00616db5;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = param_1;
  uVar1 = (**(code **)(**(int **)(*(int *)(param_4 + -4) + 8) + 0x24))();
  FUN_006126c4(*(undefined4 *)(*(int *)(param_4 + -4) + 0x20),uVar1);
  uVar2 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
  if (-1 < (int)((uVar2 & 0xffff) - 1)) {
    local_c = 0;
    local_14 = uVar2 & 0xffff;
    do {
      if ((local_c & 0x1f) == 0) {
        uVar2 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
        iVar3 = MulDiv(local_c,100,uVar2 & 0xffff);
        uVar1 = 0;
        FUN_0042742c(0,0,0,local_24,0);
        puVar5 = local_24;
        FUN_004077e0(&PTR_DAT_0060ebf8,&local_28);
        FUN_004045b4(*(undefined4 *)(*(int *)(param_4 + -4) + 4),*(undefined4 *)(param_4 + -4),1,
                     local_28,puVar5,uVar1,iVar3);
      }
      local_10 = (byte *)(**(code **)**(undefined4 **)(param_4 + -8))
                                   (*(undefined4 **)(param_4 + -8),local_c);
      uVar4 = FUN_006158e0(*(undefined4 *)(param_4 + -4),3);
      uVar4 = uVar4 & 0xffff;
      iVar3 = 0;
      uVar2 = 0;
      if (uVar4 != 0) {
        do {
          if (iVar3 == 0) {
            iVar3 = 8;
            uVar2 = (uint)*local_10;
            local_10 = local_10 + 1;
          }
          *local_8 = (char)((uVar2 & 0x80) >> 7);
          uVar2 = uVar2 * 2;
          local_8 = local_8 + 1;
          iVar3 = iVar3 + -1;
          uVar4 = uVar4 - 1;
        } while (0 < (int)uVar4);
      }
      local_c = local_c + 1;
      local_14 = local_14 - 1;
    } while (local_14 != 0);
  }
  puVar5 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00616dbc;
  puStack_38 = (undefined1 *)0x616db4;
  FUN_004052dc(&local_28,uStack_3c,puVar5);
  return;
}

