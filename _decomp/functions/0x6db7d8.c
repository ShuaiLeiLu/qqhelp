// rea decompile_all
// name: FUN_006db7d8
// address: 0x6db7d8
// body: available
// range: 0x6db7d8-0x6dba68 inclusive
// range: 0x6dba7b-0x6dba90 inclusive
// range: 0x6dba9b-0x6dbaeb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db800 (push 0x6dbaec followed by fs-segment stack chaining); handler 0x6dbaec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db80e (push 0x6dba91 followed by fs-segment stack chaining); handler 0x6dba91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db894 (push 0x6dba69 followed by fs-segment stack chaining); handler 0x6dba69 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006db7d8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  undefined4 local_24;
  int *local_20;
  undefined1 *local_1c;
  int iVar8;
  int *local_c;
  undefined4 local_8;
  
  iVar6 = 8;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_1c = (undefined1 *)0x6db7f5;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = &DAT_006dbaec;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &DAT_006dba91;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (int *)0x6db81c;
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_1c,local_8);
  local_34 = (int *)0x6db827;
  FUN_005e5b04(local_1c,&local_c);
  if (*(int *)PTR_DAT_00787290 == 0) {
    local_34 = (int *)0x6db83d;
    uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_00787290 = uVar3;
  }
  if (local_c == (int *)0x0) {
    *in_FS_OFFSET = local_30;
  }
  else {
    local_34 = (int *)0x6db865;
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
    iVar6 = *(int *)(iVar6 + 8);
    if (-1 < iVar6 + -1) {
      iVar8 = 0;
      do {
        local_34 = (int *)0x6db886;
        puVar4 = (undefined4 *)FUN_0040c77c(0x10);
        local_38 = (int *)&LAB_006dba69;
        local_3c = (int *)*in_FS_OFFSET;
        *in_FS_OFFSET = &local_3c;
        local_40 = (int *)0x6db8a4;
        local_34 = (int *)((int)register0x00000010 + -4);
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
        local_40 = (int *)0x6db8af;
        FUN_005ecadc(uVar3,iVar8,&local_20);
        local_40 = (int *)0x6db8bc;
        uVar3 = (**(code **)(*local_20 + 0x34))(local_20,u_level_006dbb24);
        *puVar4 = uVar3;
        local_40 = (int *)0x6db8ce;
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
        local_40 = (int *)0x6db8d9;
        FUN_005ecadc(uVar3,iVar8,&local_28);
        local_40 = (int *)0x6db8e9;
        (**(code **)(*local_28 + 0x4c))(local_28,u_poolName_006dbb34,&local_24);
        local_40 = (int *)0x6db8f7;
        FUN_00405564(puVar4 + 1,local_24);
        local_40 = (int *)0x6db904;
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
        local_40 = (int *)0x6db90f;
        FUN_005ecadc(uVar3,iVar8,&local_2c);
        local_40 = (int *)0x6db91c;
        uVar3 = (**(code **)(*local_2c + 0x34))(local_2c,u_maxSize_006dbb4c);
        puVar4[3] = uVar3;
        local_40 = (int *)0x6db92f;
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
        local_40 = (int *)0x6db93a;
        FUN_005ecadc(uVar3,iVar8,&local_30);
        local_40 = (int *)0x6db947;
        iVar5 = (**(code **)(*local_30 + 0x5c))(local_30,u_levelup_006dbb60);
        local_40 = *(int **)(iVar5 + 8);
        local_44 = (int *)0x6db961;
        FUN_00406a34(puVar4 + 2,PTR_DAT_006eb7bc,1);
        local_40 = (int *)0x6db971;
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
        local_40 = (int *)0x6db97c;
        FUN_005ecadc(uVar3,iVar8,&local_34);
        local_40 = (int *)0x6db989;
        iVar5 = (**(code **)(*local_34 + 0x5c))(local_34,u_levelup_006dbb60);
        iVar5 = *(int *)(iVar5 + 8);
        if (-1 < iVar5 + -1) {
          iVar7 = 0;
          do {
            local_40 = (int *)0x6db9a2;
            uVar3 = FUN_0040c77c(0xc);
            *(undefined4 *)(puVar4[2] + iVar7 * 4) = uVar3;
            local_40 = (int *)0x6db9b8;
            uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
            local_40 = (int *)0x6db9c3;
            FUN_005ecadc(uVar3,iVar8,&local_3c);
            local_40 = (int *)0x6db9d0;
            uVar3 = (**(code **)(*local_3c + 0x5c))(local_3c,u_levelup_006dbb60);
            local_40 = (int *)0x6db9da;
            FUN_005ecadc(uVar3,iVar7,&local_38);
            local_40 = (int *)0x6db9e7;
            uVar3 = (**(code **)(*local_38 + 0x34))(local_38,u_itemid_006dbb74);
            local_40 = (int *)0x6db9f5;
            uVar3 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar3);
            **(undefined4 **)(puVar4[2] + iVar7 * 4) = uVar3;
            local_40 = (int *)0x6dba0d;
            uVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_006dbb00);
            local_40 = (int *)0x6dba18;
            FUN_005ecadc(uVar3,iVar8,&local_44);
            local_40 = (int *)0x6dba25;
            uVar3 = (**(code **)(*local_44 + 0x5c))(local_44,u_levelup_006dbb60);
            local_40 = (int *)0x6dba2f;
            FUN_005ecadc(uVar3,iVar7,&local_40);
            piVar2 = local_40;
            iVar1 = *local_40;
            local_40 = (int *)0x6dba3c;
            uVar3 = (**(code **)(iVar1 + 0x34))(piVar2,u_itemnum_006dbb88);
            *(undefined4 *)(*(int *)(puVar4[2] + iVar7 * 4) + 8) = uVar3;
            iVar7 = iVar7 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        local_40 = (int *)0x6dba5f;
        FUN_00428b94(*(undefined4 *)PTR_DAT_00787290,puVar4);
        *in_FS_OFFSET = local_3c;
        iVar8 = iVar8 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    piVar2 = local_28;
    *in_FS_OFFSET = local_30;
    local_28 = (int *)0x6dbaa3;
    FUN_00407300(&local_c,local_30,piVar2);
  }
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006dbaf3;
  local_20 = (int *)0x6dbac3;
  FUN_00405f54(&local_44,PTR_DAT_005e53f8,8);
  local_20 = (int *)0x6dbacb;
  FUN_004059e8(&local_24);
  local_20 = (int *)0x6dbad3;
  FUN_00407300(&local_20);
  local_20 = (int *)0x6dbadb;
  FUN_004059e8(&local_1c);
  local_20 = (int *)0x6dbae3;
  FUN_00407300(&local_c);
  local_20 = (int *)0x6dbaeb;
  FUN_004052dc(&local_8);
  return;
}

