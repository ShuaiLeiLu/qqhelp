// rea decompile_all
// name: FUN_004d68c0
// address: 0x4d68c0
// body: available
// range: 0x4d68c0-0x4d6d4e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d68f0 (push 0x4d6d4f followed by fs-segment stack chaining); handler 0x4d6d4f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d68c0(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  int *apiStackY_1878 [7];
  int aiStackY_185c [502];
  int *apiStackY_1084 [7];
  int aiStackY_1068 [995];
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  int *piVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined4 uStack_c4;
  undefined1 *puStack_c0;
  undefined1 *puStack_bc;
  undefined1 local_ac [16];
  int local_9c;
  int *apiStack_98 [6];
  int local_80;
  int local_7c [3];
  short local_70;
  short local_6e;
  short local_60;
  short local_5e;
  short local_5c;
  short local_5a;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined1 local_34;
  undefined1 local_33;
  undefined1 local_32;
  undefined4 local_30;
  undefined1 local_2c [4];
  int local_28;
  int local_24;
  undefined4 local_20;
  char local_c;
  undefined4 local_8;
  
  bVar8 = 0;
  puVar13 = local_2c + 0x28;
  puVar11 = local_2c + 0x28;
  puVar10 = local_2c + 0x28;
  puVar9 = local_2c + 0x28;
  puVar14 = local_2c + 0x28;
  puVar15 = local_2c + 0x28;
  puVar16 = local_2c + 0x28;
  puVar17 = local_2c + 0x28;
  puStack_bc = (undefined1 *)0x4d68e5;
  local_38 = param_2;
  local_8 = param_1;
  FUN_00405e38(apiStack_98 + 3,PTR_DAT_004b5dc4);
  puStack_c0 = &LAB_004d6d4f;
  uStack_c4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c4;
  puStack_bc = local_2c + 0x28;
  iVar2 = FUN_0056d940(local_8);
  if (((iVar2 != 0) && (*(char *)(param_3 + 4) == '\0')) && (-1 < *(int *)(local_8 + 0x30))) {
    uVar3 = FUN_0056d940(local_8);
    cVar1 = FUN_005606c0(uVar3,*(undefined4 *)(local_8 + 0x30));
    if (((cVar1 != '\0') && (*(int *)(local_8 + 0x4c) != 0)) &&
       ((1 < *(int *)(param_3 + 0x1c) && (1 < *(int *)(param_3 + 0x20))))) {
      FUN_0056cddc(*(undefined4 *)(param_3 + 0x54),local_2c);
      iVar2 = FUN_0056d940(local_8);
      FUN_0040616c(apiStack_98 + 3,*(int *)(iVar2 + 0x788c) + *(int *)(local_8 + 0x30) * 0x38,
                   PTR_DAT_004b5dc4);
      iVar2 = FUN_004b5f40(apiStack_98 + 3);
      local_48 = FUN_004b5f78(apiStack_98 + 3);
      if ((iVar2 != 0) && (local_48 != 0)) {
        local_40 = *(int *)(param_3 + 0x1c);
        local_44 = *(int *)(param_3 + 0x20);
        iVar6 = (int)local_60;
        local_4c = (int)local_5e;
        local_50 = (int)local_5c;
        local_54 = (int)local_5a;
        if ((local_70 == 0) && (apiStack_98[3] != (int *)0x0)) {
          local_6e = 1;
          local_70 = 3;
          uVar3 = (**(code **)(*apiStack_98[3] + 0x20))();
          piVar7 = &local_9c;
          uVar4 = (**(code **)(*apiStack_98[3] + 0x2c))();
          FUN_00407b64(0,0,uVar4,piVar7,uVar3);
          local_80 = local_9c;
          local_7c[(uint)bVar8 * -2] = (int)apiStack_98[(uint)bVar8 * -2];
          local_7c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
               (int)apiStack_98[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
          (local_7c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
               (int)(apiStack_98 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
        }
        if (local_c == '\0') {
          uVar3 = FUN_004358a0(local_20);
          local_30._0_1_ = (undefined1)uVar3;
          local_32 = (undefined1)local_30;
          local_30._1_1_ = (undefined1)((uint)uVar3 >> 8);
          local_33 = local_30._1_1_;
          local_30._2_1_ = (undefined1)((uint)uVar3 >> 0x10);
          local_34 = local_30._2_1_;
          local_30 = uVar3;
        }
        else {
          local_28 = local_28 + *(int *)(param_3 + 0x24);
          local_24 = local_24 + *(int *)(param_3 + 0x28);
        }
        if (local_70 <= local_38) {
          local_38 = local_70 + -1;
        }
        iVar5 = (int)((longlong)local_38 * (longlong)iVar2);
        iVar2 = FUN_004b5f40(apiStack_98 + 3,
                             (int)((ulonglong)((longlong)local_38 * (longlong)iVar2) >> 0x20));
        local_3c = (iVar2 - iVar6) - local_50;
        if (apiStack_98[3] == (int *)0x0) {
          iVar2 = FUN_0056d940(local_8);
          piVar7 = *(int **)(iVar2 + 0x7a80);
        }
        else {
          piVar7 = apiStack_98[3];
        }
        if (local_6e == 0) {
          FUN_00407b64(local_80 + iVar5,local_7c[0],local_80 + iVar5 + iVar6 + -1,&local_9c,
                       local_7c[0] + local_4c + -1);
          FUN_004d61d4(piVar7,0,0,&local_9c,puVar13);
          FUN_00407b64(local_80,local_7c[2] - local_54,local_80 + iVar6 + -1,&local_9c,
                       local_7c[2] + -1);
          FUN_004d61d4(piVar7,0,local_44 - local_54,&local_9c,puVar11);
          FUN_00407b64(local_80 + iVar5 + iVar6 + local_3c,local_7c[2] - local_54,
                       local_80 + iVar5 + iVar6 + local_3c + local_50 + -1,&local_9c,
                       local_7c[2] + -1);
          FUN_004d61d4(piVar7,local_40 - local_50,local_44 - local_54,&local_9c,puVar10);
          FUN_00407b64(local_80 + iVar5 + iVar6 + local_3c,local_7c[0],
                       local_80 + iVar5 + iVar6 + local_3c + local_50 + -1,&local_9c,
                       local_7c[0] + local_54 + -1);
          FUN_004d61d4(piVar7,local_40 - local_50,0,&local_9c,puVar9);
        }
        else {
          FUN_00407b64(local_80 + iVar5,local_7c[0],local_80 + iVar5 + iVar6,&local_9c,
                       local_7c[0] + local_4c);
          piVar12 = &local_9c;
          FUN_00407b64(0,0,iVar6 + 1,local_ac,local_4c + 1);
          FUN_004d6544(local_ac,piVar12,piVar7,puVar14);
          FUN_00407b64(local_80 + iVar5,(local_7c[0] + local_48) - local_54,local_80 + iVar5 + iVar6
                       ,&local_9c,local_7c[0] + local_48);
          piVar12 = &local_9c;
          FUN_00407b64(0,local_44 - local_54,iVar6,local_ac,local_44);
          FUN_004d6544(local_ac,piVar12,piVar7,puVar15);
          FUN_00407b64(local_80 + iVar5 + iVar6 + local_3c,(local_7c[0] + local_48) - local_54,
                       local_80 + iVar5 + iVar6 + local_3c + local_50,&local_9c,
                       local_7c[0] + local_48);
          piVar12 = &local_9c;
          FUN_00407b64(local_40 - local_50,local_44 - local_54,local_40,local_ac,local_44);
          FUN_004d6544(local_ac,piVar12,piVar7,puVar16);
          FUN_00407b64(local_80 + iVar5 + iVar6 + local_3c,local_7c[0],
                       local_80 + iVar5 + iVar6 + local_3c + local_50,&local_9c,
                       local_7c[0] + local_4c);
          piVar12 = &local_9c;
          FUN_00407b64(local_40 - local_50,0,local_40,local_ac,local_4c);
          FUN_004d6544(local_ac,piVar12,piVar7,puVar17);
        }
      }
    }
  }
  puVar9 = puStack_bc;
  *in_FS_OFFSET = uStack_c4;
  puStack_bc = &LAB_004d6d56;
  puStack_c0 = (undefined1 *)0x4d6d4e;
  FUN_00405f08(apiStack_98 + 3,PTR_DAT_004b5dc4,puVar9);
  return;
}

