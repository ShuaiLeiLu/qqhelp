// rea decompile_all
// name: FUN_006f7c00
// address: 0x6f7c00
// body: available
// range: 0x6f7c00-0x6f801d inclusive
// range: 0x6f8031-0x6f804e inclusive
// range: 0x6f806a-0x6f80aa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f7c3a (push 0x6f80ab followed by fs-segment stack chaining); handler 0x6f80ab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f7c48 (push 0x6f8060 followed by fs-segment stack chaining); handler 0x6f8060 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f7c56 (push 0x6f804f followed by fs-segment stack chaining); handler 0x6f804f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f7cb1 (push 0x6f801e followed by fs-segment stack chaining); handler 0x6f801e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x6f7fef to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f7c00(int param_1,int *param_2)

{
  uint uVar1;
  undefined1 *puVar2;
  int *piVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  undefined *puVar11;
  undefined4 uVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined4 uVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined1 *puVar19;
  undefined4 uVar20;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined1 auStack_e [10];
  
  puVar19 = auStack_e + 10;
  iVar8 = 7;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  LOCK();
  UNLOCK();
  local_20 = (int *)0x6f7c27;
  FUN_00407374(param_2);
  local_20 = (int *)0x6f7c2f;
  FUN_00407374(0);
  local_24 = &DAT_006f80ab;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = (int *)&LAB_006f8060;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_3c = &LAB_006f804f;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_38 = auStack_e + 10;
  local_2c = (int *)(auStack_e + 10);
  local_20 = (int *)(auStack_e + 10);
  if (param_1 == DAT_0078dc08) {
    puStack_44 = (undefined1 *)0x6f7c6e;
    local_38 = auStack_e + 10;
    local_2c = (int *)(auStack_e + 10);
    local_20 = (int *)(auStack_e + 10);
    cVar4 = FUN_00724158(DAT_0078dc08);
    if (cVar4 != '\0') {
      puStack_44 = (undefined1 *)0x6f7c8f;
      iVar8 = (**(code **)(iRam00000000 + 0x90))();
      puVar2 = local_38;
      if (*(int *)(iVar8 + 8) + -1 < 0) {
        *in_FS_OFFSET = local_40;
        local_38 = &DAT_006f8056;
        local_3c = (undefined1 *)0x6f8046;
        FUN_006f81d8(param_1,local_40,puVar2);
        local_3c = (undefined1 *)0x6f804e;
        FUN_006ee700(param_1);
        return;
      }
      puStack_48 = &LAB_006f801e;
      uStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_4c;
      puStack_44 = auStack_e + 10;
      iVar8 = (**(code **)(*param_2 + 0x90))();
      iVar8 = *(int *)(iVar8 + 8);
      *(undefined4 *)(*(int *)(param_1 + 0xa0) + iVar8 * 0x68) = *(undefined4 *)PTR_DAT_00787210;
      uVar5 = (**(code **)(iRam00000000 + 0x90))();
      FUN_005ecadc(uVar5,0,&local_20);
      uVar5 = (**(code **)(*local_20 + 0x34))(local_20,u_bitmap_006f80c0);
      *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x14 + iVar8 * 0x68) = uVar5;
      *(undefined1 *)(*(int *)(param_1 + 0xa0) + 0x18 + iVar8 * 0x68) = 1;
      uVar5 = (**(code **)(iRam00000000 + 0x90))();
      FUN_005ecadc(uVar5,0,&local_24);
      uVar5 = (**(code **)(*local_24 + 0x34))(local_24,u_level_006f80d4);
      *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x28 + iVar8 * 0x68) = uVar5;
      uVar5 = (**(code **)(iRam00000000 + 0x90))();
      FUN_005ecadc(uVar5,0,&local_28);
      uVar5 = (**(code **)(*local_28 + 0x34))(local_28,u_cropId_006f80e4);
      *(undefined4 *)(*(int *)(param_1 + 0xa0) + 4 + iVar8 * 0x68) = uVar5;
      uVar5 = (**(code **)(iRam00000000 + 0x90))();
      FUN_005ecadc(uVar5,0,&local_2c);
      uVar5 = (**(code **)(*local_2c + 0x34))(local_2c,u_cropStatus_006f80f8);
      *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x2c + iVar8 * 0x68) = uVar5;
      uVar5 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                           *(undefined4 *)(*(int *)(param_1 + 0xa0) + 4 + iVar8 * 0x68));
      *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0xc + iVar8 * 0x68) = uVar5;
      FUN_006f7b28();
      if (*(int *)(*(int *)(param_1 + 0xa0) + 0xc + iVar8 * 0x68) == 0) {
        if (0 < *(int *)(*(int *)(param_1 + 0xa0) + 4 + iVar8 * 0x68)) {
          FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0xa0) + 4 + iVar8 * 0x68),&local_3c,
                       puVar19);
          FUN_004055e8(&local_38,&DAT_006f8150,local_3c);
          FUN_006d28f8(PTR_DAT_006cc754,local_38,0);
          uVar20 = 0x40040;
          puVar18 = &DAT_006f8168;
          uVar5 = *(undefined4 *)PTR_DAT_0078762c;
          puVar17 = &DAT_006f8174;
          puVar16 = &DAT_006f8180;
          uVar15 = *(undefined4 *)PTR_DAT_00787200;
          puVar14 = &DAT_006f8174;
          puVar13 = &DAT_006f8190;
          uVar12 = *(undefined4 *)(param_1 + 0x18);
          puVar11 = &DAT_006f81a0;
          FUN_0040565c(&local_40,9);
          uVar7 = FUN_0040579c(local_40);
          FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,uVar7,&DAT_006f81d0,puVar11,uVar12,puVar13,
                       puVar14,uVar15,puVar16,puVar17,uVar5,puVar18,uVar20);
                    /* WARNING: Subroutine does not return */
          ExitProcess(0);
        }
      }
      else {
        uVar5 = (**(code **)(iRam00000000 + 0x90))();
        FUN_005ecadc(uVar5,0,&local_30);
        iVar6 = (**(code **)(*local_30 + 0x34))(local_30,u_harvestTimes_006f8114);
        *(int *)(*(int *)(param_1 + 0xa0) + 0x10 + iVar8 * 0x68) = iVar6 + 1;
        uVar5 = (**(code **)(iRam00000000 + 0x90))();
        FUN_005ecadc(uVar5,0,&local_34);
        uVar5 = (**(code **)(*local_34 + 0x34))(local_34,u_plantTime_006f8134);
        iVar6 = *(int *)(param_1 + 0xa0);
        *(undefined4 *)(iVar6 + 0x58 + iVar8 * 0x68) = uVar5;
        uVar1 = *(uint *)(*(int *)(*(int *)(param_1 + 0xa0) + 0xc + iVar8 * 0x68) + 0x6c);
        if (*(int *)(*(int *)(param_1 + 0xa0) + 0x28 + iVar8 * 0x68) < 2) {
          uVar10 = *(uint *)(*(int *)(param_1 + 0xa0) + 0x58 + iVar8 * 0x68);
          iVar9 = ((int)uVar1 >> 0x1f) + (uint)CARRY4(uVar1,uVar10);
          FUN_006cdb5c(PTR_DAT_006cc700,iVar9,iVar6,uVar1 + uVar10,iVar9);
          *(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar8 * 0x68) = (double)in_ST0;
          in_ST0 = in_ST1;
        }
        else {
          iVar6 = (int)(uVar1 << 2) / 3000;
          uVar10 = iVar6 * 600;
          uVar1 = *(uint *)(*(int *)(param_1 + 0xa0) + 0x58 + iVar8 * 0x68);
          iVar9 = ((int)uVar10 >> 0x1f) + (uint)CARRY4(uVar10,uVar1);
          FUN_006cdb5c(PTR_DAT_006cc700,iVar9,iVar6,uVar10 + uVar1,iVar9);
          *(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar8 * 0x68) = (double)in_ST0;
          in_ST0 = in_ST1;
        }
      }
      puVar19 = puStack_44;
      *in_FS_OFFSET = uStack_4c;
      puStack_44 = &DAT_006f8025;
      puStack_48 = (undefined1 *)0x6f800b;
      FUN_006cee98(PTR_DAT_006cc754,uStack_4c,puVar19);
      *(double *)(*(int *)(param_1 + 0xa0) + 0x60 + iVar8 * 0x68) = (double)in_ST0;
      return;
    }
  }
  puStack_44 = (undefined1 *)0x6f7c77;
  FUN_00404cfc();
  piVar3 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006f80b2;
  local_24 = (int *)0x6f8084;
  FUN_00405300(&local_40,3,piVar3);
  local_24 = (int *)0x6f8097;
  FUN_00405f54(&local_34,PTR_DAT_005e53f8,6);
  local_24 = (int *)0x6f80aa;
  FUN_00405f54(auStack_e + -6,PTR_DAT_005e53f8,2);
  return;
}

