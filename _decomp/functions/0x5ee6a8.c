// rea decompile_all
// name: FUN_005ee6a8
// address: 0x5ee6a8
// body: available
// range: 0x5ee6a8-0x5ee9af inclusive
// range: 0x5eea1c-0x5eea22 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ee707 (push 0x5eea15 followed by fs-segment stack chaining); handler 0x5eea15 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ee715 (push 0x5ee9de followed by fs-segment stack chaining); handler 0x5ee9de lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ee82f (push 0x5ee9cd followed by fs-segment stack chaining); handler 0x5ee9cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ee919 (push 0x5ee9b0 followed by fs-segment stack chaining); handler 0x5ee9b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ee6a8(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined **ppuVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 uStack_2f8;
  undefined1 *puStack_2f4;
  undefined1 *puStack_2f0;
  undefined1 *puStack_2ec;
  undefined1 *puStack_2e8;
  undefined4 uStack_2e4;
  undefined4 uStack_2e0;
  undefined4 uStack_2dc;
  undefined1 *puStack_2d8;
  undefined1 *puStack_2d4;
  undefined4 uStack_2d0;
  undefined1 *puStack_2cc;
  undefined1 *puStack_2c8;
  undefined4 uStack_2c4;
  undefined1 *puStack_2c0;
  undefined1 *puStack_2bc;
  undefined1 local_2ac [16];
  undefined4 local_29c [33];
  undefined1 *local_218 [5];
  int local_204;
  undefined4 *local_1e4 [2];
  undefined1 **local_1dc;
  undefined4 local_1c8;
  uint local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  uint local_108;
  int *local_14;
  int local_10;
  uint local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  puStack_2bc = (undefined1 *)0x5ee6c9;
  local_8 = param_1;
  FUN_00403aac(local_29c,0x288,0);
  ppuVar5 = &PTR_FUN_00782998;
  puVar6 = local_29c;
  for (iVar3 = 0x21; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = *ppuVar5;
    ppuVar5 = ppuVar5 + (uint)bVar7 * -2 + 1;
    puVar6 = puVar6 + (uint)bVar7 * -2 + 1;
  }
  local_1e4[0] = local_29c;
  puStack_2bc = (undefined1 *)0x5ee6fc;
  FUN_005fb9e8(local_1e4,0x3e,0x174);
  puStack_2c0 = &LAB_005eea15;
  uStack_2c4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c4;
  puStack_2cc = &LAB_005ee9de;
  uStack_2d0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2d0;
  local_218[0] = &LAB_005ee2f0;
  local_204 = local_8;
  local_1dc = local_218;
  puStack_2c8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2bc = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(*(int *)(local_8 + 0x28) + 8) != 0) {
    puStack_2d4 = (undefined1 *)0x5ee74b;
    puStack_2c8 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_2bc = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005ef13c(local_8);
  }
  puStack_2d4 = (undefined1 *)0x5ee757;
  uVar2 = FUN_0040437c(PTR_PTR_00426a34,1);
  *(undefined4 *)(*(int *)(local_8 + 0x28) + 8) = uVar2;
  puStack_2d4 = (undefined1 *)0x0;
  puStack_2d8 = (undefined1 *)0x0;
  uStack_2dc = 0x5ee76d;
  FUN_0042bae8(uVar2);
  puStack_2d4 = (undefined1 *)0x5ee781;
  FUN_005fadbc(local_1e4,*(undefined4 *)(*(int *)(local_8 + 0x28) + 8));
  if (*(int **)(local_8 + 0x2c) != (int *)0x0) {
    puStack_2d4 = (undefined1 *)0x5ee792;
    iVar3 = (**(code **)(**(int **)(local_8 + 0x2c) + 0x2c))();
    if (iVar3 != 0) {
      puStack_2d4 = (undefined1 *)0x5ee7a1;
      iVar3 = (**(code **)(**(int **)(local_8 + 0x2c) + 0x20))();
      if (iVar3 != 0) {
        puStack_2d4 = (undefined1 *)0x5ee7c2;
        local_1c8 = (**(code **)(**(int **)(local_8 + 0x2c) + 0x2c))();
        puStack_2d4 = (undefined1 *)0x5ee7d3;
        uVar2 = (**(code **)(**(int **)(local_8 + 0x2c) + 0x2c))();
        *(undefined4 *)(*(int *)(local_8 + 0x28) + 0x10) = uVar2;
        puStack_2d4 = (undefined1 *)0x5ee7e7;
        local_1c4 = (**(code **)(**(int **)(local_8 + 0x2c) + 0x20))();
        puStack_2d4 = (undefined1 *)0x5ee7f8;
        uVar2 = (**(code **)(**(int **)(local_8 + 0x2c) + 0x20))();
        iVar3 = *(int *)(local_8 + 0x28);
        *(undefined4 *)(iVar3 + 0xc) = uVar2;
        local_1c0 = 3;
        local_1bc = 2;
        puStack_2d4 = (undefined1 *)0x5ee821;
        local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,CONCAT31((int3)((uint)iVar3 >> 8),1));
        puStack_2d8 = &LAB_005ee9cd;
        uStack_2dc = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_2dc;
        uStack_2e0 = 0x5ee840;
        puStack_2d4 = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*local_14 + 8))(local_14,*(undefined4 *)(local_8 + 0x2c));
        uStack_2e0 = 0x5ee84a;
        FUN_0043c8ec(local_14,6);
        uStack_2e0 = 0x5ee855;
        FUN_005fb014(local_1e4);
        uStack_2e0 = 0x5ee86b;
        FUN_005faf18(local_1e4,*(undefined1 *)(local_8 + 0x3f),0xffffffff);
        if (*(char *)(local_8 + 0x3d) != '\0') {
          *(undefined1 *)(*(int *)(local_8 + 0x28) + 0x14) = 1;
          uStack_2e0 = 0x5ee88e;
          FUN_005fb188(local_1e4,1);
        }
        if (*(char *)(local_8 + 0x41) != '\0') {
          uStack_2e0 = 0x5ee8a2;
          FUN_005fb5f0(local_1e4);
        }
        uStack_2e0 = 0x5ee8ac;
        local_10 = FUN_0043ba4c(local_14,0);
        uStack_2e0 = 0x5ee8bc;
        iVar3 = FUN_0043ba4c(local_14,1);
        uVar4 = iVar3 - local_10;
        if (((int)uVar4 < 1) || ((uVar4 & 3) != 0)) {
          local_c = 1;
        }
        else {
          local_c = local_1c4;
        }
        uStack_2e0 = 0;
        uStack_2e4 = 0;
        puStack_2e8 = (undefined1 *)0x0;
        puStack_2ec = local_2ac;
        puStack_2f0 = (undefined1 *)0x5ee8f4;
        FUN_0042742c(0,0,0);
        puStack_2e8 = local_2ac;
        puStack_2ec = (undefined1 *)0x0;
        puStack_2f0 = (undefined1 *)0x5ee90e;
        FUN_004045b4(local_8,local_8,0);
        puStack_2f4 = &LAB_005ee9b0;
        uStack_2f8 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_2f8;
        puStack_2f0 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005fb808(local_1e4,0xffffffff);
        while (local_108 < local_1c4) {
          iVar3 = FUN_005fb87c(local_1e4,&local_10,local_c);
          local_10 = local_10 + uVar4 * iVar3;
        }
        FUN_005fbb08(local_1e4);
        puVar1 = puStack_2f0;
        *in_FS_OFFSET = uStack_2f8;
        puStack_2f0 = &LAB_005ee9b7;
        puStack_2f4 = (undefined1 *)0x5ee971;
        iVar3 = FUN_00402fe8(0,uStack_2f8,puVar1);
        if (iVar3 == 0) {
          puStack_2f4 = (undefined1 *)0x64;
        }
        else {
          puStack_2f4 = (undefined1 *)0x0;
        }
        uStack_2f8 = 0;
        FUN_0042742c(0,0,0,local_2ac,0);
        FUN_004045b4(local_8,local_8,2,0,local_2ac);
        return;
      }
    }
  }
  puVar1 = puStack_2c8;
  *in_FS_OFFSET = uStack_2d0;
  puStack_2c8 = (undefined1 *)0x5ee7b2;
  FUN_00404cfc(0,uStack_2d0,puVar1);
  return;
}

