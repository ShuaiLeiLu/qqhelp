// rea decompile_all
// name: FUN_00699600
// address: 0x699600
// body: available
// range: 0x699600-0x699851 inclusive
// range: 0x69985c-0x699891 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x699633 (push 0x699892 followed by fs-segment stack chaining); handler 0x699892 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x699641 (push 0x699852 followed by fs-segment stack chaining); handler 0x699852 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00699600(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c;
  int *local_18;
  int *local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_14 = (int *)0x0;
  local_18 = (int *)0x0;
  puStack_3c = (undefined1 *)0x699628;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  puStack_40 = &LAB_00699892;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_4c = &LAB_00699852;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = (**(code **)(*local_c + 0x90))();
  FUN_00406a34(local_8 + 4,PTR_DAT_00697b50,1,*(undefined4 *)(iVar2 + 8));
  iVar2 = (**(code **)(*local_c + 0x90))();
  if (-1 < *(int *)(iVar2 + 8) + -1) {
    local_10 = 0;
    local_1c = *(int *)(iVar2 + 8);
    do {
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,local_10,&local_14);
      iVar2 = FUN_0040437c(PTR_DAT_00697aa8,1);
      *(int *)(*(int *)(local_8 + 4) + local_10 * 4) = iVar2;
      (**(code **)(*local_14 + 0x4c))(local_14,u_cub_name_006998a4,&local_24);
      FUN_00405564(iVar2 + 4,local_24);
      uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_fer_coin_sale_006998bc);
      *(undefined4 *)(iVar2 + 8) = uVar3;
      (**(code **)(*local_14 + 0x4c))(local_14,u_fer_name_006998dc,&local_28);
      FUN_00405564(iVar2 + 0xc,local_28);
      uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_fer_sale_006998f4);
      *(undefined4 *)(iVar2 + 0x10) = uVar3;
      uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_growing_0069990c);
      *(undefined4 *)(iVar2 + 0x14) = uVar3;
      uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_cd_times_00699920);
      *(undefined4 *)(iVar2 + 0x18) = uVar3;
      uVar3 = (**(code **)(*local_14 + 0x34))(local_14,&DAT_00699938);
      *(undefined4 *)(iVar2 + 0x1c) = uVar3;
      (**(code **)(*local_14 + 0x4c))(local_14,u_name_00699944,&local_2c);
      FUN_00405564(iVar2 + 0x20,local_2c);
      uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_sale_00699954);
      *(undefined4 *)(iVar2 + 0x24) = uVar3;
      iVar4 = (**(code **)(*local_14 + 0x5c))(local_14,u_star_00699964);
      FUN_00406a34(iVar2 + 0x28,PTR_DAT_00697a80,1,*(undefined4 *)(iVar4 + 8));
      iVar4 = (**(code **)(*local_14 + 0x5c))(local_14,u_star_00699964);
      if (-1 < *(int *)(iVar4 + 8) + -1) {
        iVar5 = 0;
        local_20 = *(int *)(iVar4 + 8);
        do {
          uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,u_star_00699964);
          FUN_005ecadc(uVar3,iVar5,&local_18);
          uVar3 = (**(code **)(*local_18 + 0x34))(local_18,&DAT_00699974);
          *(undefined4 *)(*(int *)(iVar2 + 0x28) + iVar5 * 0x14) = uVar3;
          uVar3 = (**(code **)(*local_18 + 0x34))(local_18,u_time_00699980);
          *(undefined4 *)(*(int *)(iVar2 + 0x28) + 4 + iVar5 * 0x14) = uVar3;
          uVar3 = (**(code **)(*local_18 + 0x34))(local_18,u_uplevel_00699990);
          *(undefined4 *)(*(int *)(iVar2 + 0x28) + 8 + iVar5 * 0x14) = uVar3;
          uVar3 = (**(code **)(*local_18 + 0x34))(local_18,u_xinyun_006999a4);
          *(undefined4 *)(*(int *)(iVar2 + 0x28) + 0xc + iVar5 * 0x14) = uVar3;
          uVar3 = (**(code **)(*local_18 + 0x34))(local_18,u_xinyun3_006999b8);
          *(undefined4 *)(*(int *)(iVar2 + 0x28) + 0x10 + iVar5 * 0x14) = uVar3;
          iVar5 = iVar5 + 1;
          local_20 = local_20 + -1;
        } while (local_20 != 0);
      }
      local_10 = local_10 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_50;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_00699899;
  puStack_40 = (undefined1 *)0x699876;
  FUN_00405a00(&local_2c,3,puVar1);
  puStack_40 = (undefined1 *)0x699889;
  FUN_00405f54(&local_18,PTR_DAT_005e53f8,2);
  puStack_40 = (undefined1 *)0x699891;
  FUN_00407300(&local_c);
  return;
}

