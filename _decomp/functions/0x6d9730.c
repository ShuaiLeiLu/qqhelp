// rea decompile_all
// name: FUN_006d9730
// address: 0x6d9730
// body: available
// range: 0x6d9730-0x6d98de inclusive
// range: 0x6d98f1-0x6d9912 inclusive
// range: 0x6d991d-0x6d9978 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9758 (push 0x6d9979 followed by fs-segment stack chaining); handler 0x6d9979 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9766 (push 0x6d9913 followed by fs-segment stack chaining); handler 0x6d9913 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9837 (push 0x6d98df followed by fs-segment stack chaining); handler 0x6d98df lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006d9730(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  int *local_3c;
  int *local_38;
  undefined1 *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  undefined4 local_24;
  undefined4 *local_20;
  undefined1 *local_1c;
  int iVar5;
  int iVar6;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 7;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_1c = (undefined1 *)0x6d974d;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = &DAT_006d9979;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = (int *)&LAB_006d9913;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x6d9774;
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_24,local_8);
  local_34 = (undefined1 *)0x6d977f;
  FUN_005e5b04(local_24,&local_c);
  if (*(int *)PTR_DAT_00787384 == 0) {
    local_34 = (undefined1 *)0x6d9795;
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_00787384 = uVar2;
  }
  if (local_c != (int *)0x0) {
    local_34 = (undefined1 *)0x6d97b0;
    iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_serials_006d998c);
    if (iVar4 != 0) {
      local_34 = (undefined1 *)0x6d97ce;
      iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_serials_006d998c);
      if (-1 < (int)(*(undefined1 **)(iVar4 + 8) + -1)) {
        iVar6 = 0;
        local_1c = *(undefined1 **)(iVar4 + 8);
        do {
          local_34 = (undefined1 *)0x6d97f2;
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_serials_006d998c);
          local_34 = (undefined1 *)0x6d97fd;
          FUN_005ecadc(uVar2,iVar6,&local_28);
          local_34 = (undefined1 *)0x6d9808;
          iVar4 = (**(code **)(*local_28 + 0x90))();
          if (-1 < (int)*(undefined4 **)(iVar4 + 8) + -1) {
            iVar5 = 0;
            local_20 = *(undefined4 **)(iVar4 + 8);
            do {
              local_34 = (undefined1 *)0x6d9829;
              puVar3 = (undefined4 *)FUN_0040c77c(0x14);
              local_38 = (int *)&LAB_006d98df;
              local_3c = (int *)*in_FS_OFFSET;
              *in_FS_OFFSET = &local_3c;
              local_34 = (undefined1 *)((int)register0x00000010 + -4);
              uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_serials_006d998c);
              FUN_005ecadc(uVar2,iVar6,&local_30);
              uVar2 = (**(code **)(*local_30 + 0x90))();
              FUN_005ecadc(uVar2,iVar5,&local_2c);
              uVar2 = (**(code **)(*local_2c + 0x34))(local_2c,&DAT_006d99ac);
              *puVar3 = uVar2;
              uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_serials_006d998c);
              FUN_005ecadc(uVar2,iVar6,&local_3c);
              uVar2 = (**(code **)(*local_3c + 0x90))();
              FUN_005ecadc(uVar2,iVar5,&local_38);
              (**(code **)(*local_38 + 0x4c))(local_38,u_name_006d99b8,&local_34);
              FUN_00405564(puVar3 + 1,local_34);
              FUN_00428b94(*(undefined4 *)PTR_DAT_00787384,puVar3);
              *in_FS_OFFSET = local_3c;
              iVar5 = iVar5 + 1;
              local_20 = (undefined4 *)((int)local_20 + -1);
            } while (local_20 != (undefined4 *)0x0);
          }
          iVar6 = iVar6 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != (undefined1 *)0x0);
      }
      piVar1 = local_28;
      *in_FS_OFFSET = local_30;
      local_28 = (int *)0x6d9925;
      FUN_00407300(&local_c,local_30,piVar1);
      goto LAB_006d9925;
    }
  }
  *in_FS_OFFSET = local_30;
LAB_006d9925:
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006d9980;
  local_20 = (undefined4 *)0x6d9945;
  FUN_00405f54(&local_3c,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6d994d;
  FUN_004059e8(&local_34);
  local_20 = (undefined4 *)0x6d9960;
  FUN_00405f54(&local_30,PTR_DAT_005e53f8,3);
  local_20 = (undefined4 *)0x6d9968;
  FUN_004059e8(&local_24);
  local_20 = (undefined4 *)0x6d9970;
  FUN_00407300(&local_c);
  local_20 = (undefined4 *)0x6d9978;
  FUN_004052dc(&local_8);
  return;
}

