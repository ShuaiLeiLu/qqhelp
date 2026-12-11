// rea decompile_all
// name: FUN_004b2b84
// address: 0x4b2b84
// body: available
// range: 0x4b2b84-0x4b2dd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b2ba1 (push 0x4b2dd4 followed by fs-segment stack chaining); handler 0x4b2dd4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b2b84(int *param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined1 uStack00000000;
  int iStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_38 = &LAB_004b2dd4;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  FUN_00405928(&local_8,4);
  uVar6 = 1;
  (**(code **)(**(int **)(*param_1 + 0x10) + 0x14))(*(int **)(*param_1 + 0x10),0,0);
  uVar2 = thunk_FUN_004057a8(&local_8);
  (**(code **)(**(int **)(*param_1 + 0x10) + 0xc))(*(int **)(*param_1 + 0x10),uVar2,4);
  FUN_004056e8(local_8,&DAT_004b2dec);
  if (!(bool)uVar6) {
    FUN_004b2e4c(*param_1);
    FUN_00414340(param_1);
    FUN_004124e0(PTR_DAT_0040ba38,1,s_Loaded_data_is_not_a_packed_Alph_004b2dfc);
    FUN_00404c50();
  }
  (**(code **)(**(int **)(*param_1 + 0x10) + 0xc))(*(int **)(*param_1 + 0x10),&local_14,4);
  *(int *)(*param_1 + 4) = local_14 + -1;
  uVar6 = local_14 == 0;
  iVar5 = local_14;
  if (0 < local_14) {
    do {
      (**(code **)(**(int **)(*param_1 + 0x10) + 0xc))(*(int **)(*param_1 + 0x10),&local_10,4);
      FUN_00405928(&local_8,local_10);
      uVar2 = thunk_FUN_004057a8(&local_8);
      (**(code **)(**(int **)(*param_1 + 0x10) + 0xc))(*(int **)(*param_1 + 0x10),uVar2,local_10);
      (**(code **)(**(int **)(*param_1 + 0x10) + 0xc))(*(int **)(*param_1 + 0x10),&local_10,4);
      puStack_38 = (undefined1 *)0x4b2c88;
      local_c = FUN_004af6cc(PTR_PTR_004af448,1,*(undefined4 *)(*param_1 + 0x10));
      puStack_38 = (undefined1 *)0x4b2c96;
      FUN_0040c810(local_8,&local_18);
      puStack_38 = (undefined1 *)local_18;
      iStack_3c = 0x4b2ca7;
      FUN_0040c810(s_Options_dat_004b2e30,&local_1c);
      puVar1 = puStack_38;
      puStack_38 = (undefined1 *)0x4b2cb0;
      FUN_004056e8(puVar1,local_1c);
      if ((bool)uVar6) {
        puStack_38 = (undefined1 *)0x4b2cbe;
        uVar2 = FUN_0040437c(PTR_PTR_00426a34,1);
        *(undefined4 *)(*param_1 + 0xc) = uVar2;
        puStack_38 = (undefined1 *)(local_10 >> 0x1f);
        iStack_3c = local_10;
        FUN_0042bd64(uVar2,local_c);
      }
      else {
        puStack_38 = (undefined1 *)0x4b2ce4;
        iVar3 = FUN_00406858(*(undefined4 *)(*param_1 + 8));
        puStack_38 = (undefined1 *)(iVar3 + 1);
        iStack_3c = 0x4b2cfb;
        FUN_00406a34(*param_1 + 8,PTR_DAT_004b2a3c,1);
        uVar6 = &uStack00000000 == (undefined1 *)0x34;
        puStack_38 = (undefined1 *)0x4b2d08;
        iVar3 = FUN_00406858(*(undefined4 *)(*param_1 + 8));
        puStack_38 = (undefined1 *)0x4b2d1c;
        FUN_00405330(*(int *)(*param_1 + 8) + -0xc + iVar3 * 0xc,local_8);
        puStack_38 = (undefined1 *)0x4b2d27;
        FUN_0040db88(local_8,&local_24);
        puStack_38 = (undefined1 *)0x4b2d32;
        FUN_0040c810(local_24,&local_20);
        puStack_38 = (undefined1 *)0x4b2d3f;
        uVar2 = FUN_004056e8(local_20,&DAT_004b2e44);
        puStack_38 = (undefined1 *)CONCAT31((int3)((uint)uVar2 >> 8),uVar6);
        iStack_3c = 0x4b2d4d;
        iVar4 = FUN_00406858(*(undefined4 *)(*param_1 + 8));
        iVar3 = *(int *)(*param_1 + 8);
        *(char *)(iVar3 + -8 + iVar4 * 0xc) = (char)puStack_38;
        puStack_38 = (undefined1 *)0x4b2d66;
        uVar2 = FUN_0040437c(PTR_PTR_00426a34,CONCAT31((int3)((uint)iVar3 >> 8),1));
        puStack_38 = (undefined1 *)0x4b2d72;
        iVar3 = FUN_00406858(*(undefined4 *)(*param_1 + 8));
        *(undefined4 *)(*(int *)(*param_1 + 8) + -4 + iVar3 * 0xc) = uVar2;
        puStack_38 = (undefined1 *)(local_10 >> 0x1f);
        iStack_3c = local_10;
        iVar3 = FUN_00406858(*(undefined4 *)(*param_1 + 8));
        FUN_0042bd64(*(undefined4 *)(*(int *)(*param_1 + 8) + -4 + iVar3 * 0xc),local_c);
      }
      FUN_00414340(&local_c);
      iVar5 = iVar5 + -1;
      uVar6 = iVar5 == 0;
    } while (!(bool)uVar6);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = iStack_3c;
  puStack_34 = &LAB_004b2ddb;
  puStack_38 = (undefined1 *)0x4b2dcb;
  FUN_00405300(&local_24,4,puVar1);
  puStack_38 = (undefined1 *)0x4b2dd3;
  FUN_004052dc(&local_8);
  return;
}

