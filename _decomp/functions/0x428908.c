// rea decompile_all
// name: FUN_00428908
// address: 0x428908
// body: available
// range: 0x428908-0x428ae0 inclusive
// range: 0x428ae8-0x428afd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x428949 (push 0x428afe followed by fs-segment stack chaining); handler 0x428afe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42898f (push 0x428ae1 followed by fs-segment stack chaining); handler 0x428ae1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_00428908(undefined4 *param_1,undefined4 *param_2,byte *param_3,int *param_4)

{
  undefined1 *puVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 uStack_c0;
  undefined1 *puStack_bc;
  undefined1 *puStack_b8;
  undefined4 uStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  byte local_9c [32];
  byte local_7c [32];
  undefined4 local_5c [8];
  undefined4 local_3c [8];
  undefined4 local_1c;
  char local_16;
  char local_15;
  byte *local_14;
  byte *local_10;
  int local_c;
  byte *local_8;
  
  bVar7 = 0;
  puStack_ac = (undefined1 *)(local_3c + 0xe);
  local_1c = 0;
  puVar5 = local_5c;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *param_2;
    param_2 = param_2 + 1;
    puVar5 = puVar5 + 1;
  }
  puVar5 = local_3c;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *param_1;
    param_1 = param_1 + 1;
    puVar5 = puVar5 + 1;
  }
  puStack_b0 = &LAB_00428afe;
  uStack_b4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b4;
  local_c = 0;
  local_8 = param_3;
  if (((param_3 == (byte *)0x0) || (*param_3 == 0)) || (param_4 == (int *)0x0)) {
    *in_FS_OFFSET = uStack_b4;
    puStack_ac = &LAB_00428b05;
    puStack_b0 = (undefined1 *)0x428afd;
    FUN_004052dc(&local_1c,uStack_b4,local_3c + 0xe);
    return;
  }
  local_16 = '\0';
  uVar4 = 0;
  puStack_b8 = (undefined1 *)0x428984;
  local_14 = param_3;
  FUN_0042a12c(param_4);
  puStack_bc = &LAB_00428ae1;
  uStack_c0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c0;
  puStack_b8 = (undefined1 *)(local_3c + 0xe);
  do {
    while( true ) {
      puVar5 = local_5c;
      pbVar6 = local_7c;
      for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
        *(undefined4 *)pbVar6 = *puVar5;
        puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
        pbVar6 = pbVar6 + ((uint)bVar7 * -2 + 1) * 4;
      }
      FUN_00403ddc(local_7c,&DAT_00428b14,0x20);
      if ((local_7c[(int)(uint)*local_14 >> 3] >> (*local_14 & 7) & 1) == 0) break;
      local_14 = (byte *)FUN_00413120(local_14);
    }
    local_10 = local_14;
LAB_004289dc:
    if (local_16 != '\0') {
      puVar5 = &DAT_00428b34;
      pbVar6 = local_7c;
      for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
        *(undefined4 *)pbVar6 = *puVar5;
        puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
        pbVar6 = pbVar6 + ((uint)bVar7 * -2 + 1) * 4;
      }
      local_7c[(int)uVar4 >> 3] = local_7c[(int)uVar4 >> 3] | '\x01' << (uVar4 & 7);
      if ((local_7c[(int)(uint)*local_14 >> 3] >> (*local_14 & 7) & 1) != 0) goto LAB_00428a0f;
LAB_004289d3:
      FUN_00413120(local_14);
      goto LAB_004289dc;
    }
LAB_00428a0f:
    puVar5 = local_3c;
    pbVar6 = local_9c;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *(undefined4 *)pbVar6 = *puVar5;
      puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
      pbVar6 = pbVar6 + ((uint)bVar7 * -2 + 1) * 4;
    }
    FUN_00403ddc(local_9c,&DAT_00428b54,0x20);
    if ((local_9c[(int)(uint)*local_14 >> 3] >> (*local_14 & 7) & 1) == 0) goto LAB_004289d3;
    if ((*local_14 == 0x22) || (*local_14 == 0x27)) {
      bVar3 = (byte)uVar4;
      if ((bVar3 == 0) || (bVar3 != *local_14)) {
        if (bVar3 == 0) {
          uVar4 = (uint)*local_14;
        }
      }
      else {
        uVar4 = 0;
      }
      local_16 = (char)uVar4 != '\0';
      local_14 = (byte *)FUN_00413120(local_14);
      goto LAB_004289dc;
    }
    local_15 = *local_14 == 0;
    if ((local_10 != local_14) && (*local_10 != 0)) {
      if (param_4 != (int *)0x0) {
        FUN_004053cc(&local_1c,local_10,(int)local_14 - (int)local_10);
        (**(code **)(*param_4 + 0x38))(param_4,local_1c);
      }
      local_c = local_c + 1;
    }
    local_14 = (byte *)FUN_00413120(local_14);
    puVar1 = puStack_b8;
    if (local_15 != '\0') {
      *in_FS_OFFSET = uStack_c0;
      puStack_b8 = (undefined1 *)0x428ae8;
      puStack_bc = (undefined1 *)0x428ae0;
      FUN_0042a1e8(param_4,uStack_c0,puVar1);
      return;
    }
  } while( true );
}

