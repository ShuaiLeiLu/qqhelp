// rea decompile_all
// name: FUN_006f2690
// address: 0x6f2690
// body: available
// range: 0x6f2690-0x6f2aca inclusive
// range: 0x6f2aea-0x6f2b4c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f26bb (push 0x6f2bde followed by fs-segment stack chaining); handler 0x6f2bde lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f26c9 (push 0x6f2b5e followed by fs-segment stack chaining); handler 0x6f2b5e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f26d7 (push 0x6f2b4d followed by fs-segment stack chaining); handler 0x6f2b4d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f2736 (push 0x6f2acb followed by fs-segment stack chaining); handler 0x6f2acb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x6f2abc to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f2690(int *param_1,int *param_2)

{
  uint uVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int extraout_EDX;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 fVar8;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined1 *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined4 local_54;
  int *local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 *local_44;
  int *local_40;
  undefined1 *local_3c;
  int *local_38;
  undefined1 *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined4 local_1c;
  int *piVar14;
  
  iVar7 = 10;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_1c = (int *)0x6f26b0;
  FUN_00407374(param_2);
  local_20 = &DAT_006f2bde;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = (int *)&LAB_006f2b5e;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_38 = &DAT_006f2b4d;
  local_3c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_40 = (int *)0x6f26ed;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (int *)((int)register0x00000010 + -4);
  FUN_00406b60(param_1 + 0x30,PTR_DAT_006eb544);
  local_40 = (int *)0x6f26f8;
  iVar7 = (**(code **)(*param_2 + 0x90))();
  piVar14 = *(int **)(iVar7 + 8);
  local_44 = (undefined1 *)0x6f2714;
  local_40 = piVar14;
  FUN_00406a34(param_1 + 0x30,PTR_DAT_006eb544,1);
  if (-1 < (int)piVar14 + -1) {
    iVar7 = 0;
    do {
      local_44 = &LAB_006f2acb;
      local_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_48;
      *(undefined4 *)(param_1[0x30] + 0x30 + iVar7 * 0x40) = 0xffffffff;
      local_4c._0_2_ = 0x275b;
      local_4c._2_2_ = 0x6f;
      local_40 = (int *)((int)register0x00000010 + -4);
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x2766;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,(int)register0x00000010 + -0x18);
      local_4c._0_2_ = 0x2773;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,&DAT_006f2bf0);
      *(undefined4 *)(param_1[0x30] + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x278a;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x2795;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_1c);
      local_4c._0_2_ = 0x27a2;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_1c + 0x34))(local_1c,&DAT_006f2bf8);
      *(undefined4 *)(param_1[0x30] + 8 + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x27ba;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x27c5;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_20);
      local_4c._0_2_ = 0x27d2;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_20 + 0x34))(local_20,&PTR_DAT_006f2c00);
      *(undefined4 *)(param_1[0x30] + 4 + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x27ea;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x27f5;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_24);
      local_4c._0_2_ = 0x2802;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_24 + 0x34))(local_24,&PTR_DAT_006f2c00);
      local_4c._0_2_ = 0x2810;
      local_4c._2_2_ = 0x6f;
      uVar3 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar3);
      *(undefined4 *)(param_1[0x30] + 0xc + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x2828;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x2833;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_28);
      local_4c._0_2_ = 0x2840;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_28 + 0x34))(local_28,&DAT_006f2c0c);
      *(undefined4 *)(param_1[0x30] + 0x10 + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x2858;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x2863;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_2c);
      local_4c._0_2_ = 0x2870;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_2c + 0x34))(local_2c,&DAT_006f2c14);
      *(undefined4 *)(param_1[0x30] + 0x1c + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x2888;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x2893;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_30);
      local_4c._0_2_ = 0x28a0;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_30 + 0x34))(local_30,&DAT_006f2c20);
      *(undefined4 *)(param_1[0x30] + 0x14 + iVar7 * 0x40) = uVar3;
      local_4c._0_2_ = 0x28b8;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x28c3;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_38);
      local_4c._0_2_ = 0x28d3;
      local_4c._2_2_ = 0x6f;
      (**(code **)(*local_38 + 0x4c))(local_38,&DAT_006f2c28,&local_34);
      local_4c._0_2_ = 0x28e8;
      local_4c._2_2_ = 0x6f;
      FUN_00405564(param_1[0x30] + 0x18 + iVar7 * 0x40,local_34);
      local_4c._0_2_ = (undefined2)*(undefined4 *)(DAT_0078dc08 + 0x24);
      local_4c._2_2_ = (undefined2)((uint)*(undefined4 *)(DAT_0078dc08 + 0x24) >> 0x10);
      local_50 = *(int **)(DAT_0078dc08 + 0x20);
      local_54 = 0x6f28fb;
      FUN_0040d194(&local_3c);
      local_4c._0_2_ = 0x2910;
      local_4c._2_2_ = 0x6f;
      iVar4 = FUN_004058e0(local_3c,*(undefined4 *)(param_1[0x30] + 0x18 + iVar7 * 0x40));
      if (iVar4 < 1) {
        *(undefined1 *)(param_1[0x30] + 0x20 + iVar7 * 0x40) = 0;
      }
      else {
        *(undefined1 *)(param_1[0x30] + 0x20 + iVar7 * 0x40) = 1;
      }
      if (*(int *)(param_1[0x30] + 0x10 + iVar7 * 0x40) < 1) {
LAB_006f298e:
        *(undefined1 *)(param_1[0x30] + 0x21 + iVar7 * 0x40) = 0;
        fVar8 = in_ST1;
        in_ST1 = in_ST3;
        in_ST3 = in_ST5;
        in_ST5 = in_ST7;
      }
      else {
        fVar8 = _DAT_006f2c2c * (float10)*(int *)(param_1[0x30] + 0x10 + iVar7 * 0x40);
        local_54 = SUB104(fVar8,0);
        local_50 = (int *)((unkuint10)fVar8 >> 0x20);
        local_4c._0_2_ = (undefined2)((unkuint10)fVar8 >> 0x40);
        in_ST6 = in_ST5;
        in_ST7 = in_ST5;
        iVar4 = FUN_0043d9a8();
        if (iVar4 < *(int *)(param_1[0x30] + 0x14 + iVar7 * 0x40)) goto LAB_006f298e;
        *(undefined1 *)(param_1[0x30] + 0x21 + iVar7 * 0x40) = 1;
        fVar8 = in_ST1;
        in_ST1 = in_ST3;
        in_ST3 = in_ST5;
        in_ST5 = in_ST7;
      }
      if (*(int *)(param_1[0x30] + 0xc + iVar7 * 0x40) == 0) {
        local_4c._0_2_ = 0x2a16;
        local_4c._2_2_ = 0x6f;
        uVar3 = (**(code **)(*param_2 + 0x90))();
        local_4c._0_2_ = 0x2a21;
        local_4c._2_2_ = 0x6f;
        FUN_005ecadc(uVar3,iVar7,&local_50);
        local_4c._0_2_ = 0x2a31;
        local_4c._2_2_ = 0x6f;
        (**(code **)(*local_50 + 0x4c))(local_50,&PTR_DAT_006f2c00,&local_4c);
        uVar3 = CONCAT22(local_4c._2_2_,(undefined2)local_4c);
        local_4c._0_2_ = 0x2a41;
        local_4c._2_2_ = 0x6f;
        FUN_00405c00(&local_48,&DAT_006f2c44,uVar3);
        local_4c._0_2_ = 0x2a4c;
        local_4c._2_2_ = 0x6f;
        FUN_00405564(&local_44,local_48);
        local_4c._0_2_ = 0x2a5b;
        local_4c._2_2_ = 0x6f;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0);
        local_4c._0_2_ = 0x40;
        local_4c._2_2_ = 4;
        local_50 = (int *)&DAT_006f2c60;
        local_54 = *(undefined4 *)PTR_DAT_0078762c;
        puVar13 = &DAT_006f2c6c;
        puVar12 = &DAT_006f2c78;
        uVar3 = *(undefined4 *)PTR_DAT_00787200;
        puVar11 = &DAT_006f2c6c;
        puVar10 = &DAT_006f2c88;
        iVar7 = param_1[6];
        puVar9 = &LAB_006f2c98;
        FUN_0040565c(&local_54,9);
        uVar6 = FUN_0040579c(local_54);
        FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,uVar6,&DAT_006f2cc8,puVar9,iVar7,puVar10,
                     puVar11,uVar3,puVar12,puVar13);
                    /* WARNING: Subroutine does not return */
        ExitProcess(0);
      }
      local_4c._0_2_ = 0x29b7;
      local_4c._2_2_ = 0x6f;
      uVar3 = (**(code **)(*param_2 + 0x90))();
      local_4c._0_2_ = 0x29c2;
      local_4c._2_2_ = 0x6f;
      FUN_005ecadc(uVar3,iVar7,&local_40);
      local_4c._0_2_ = 0x29cf;
      local_4c._2_2_ = 0x6f;
      uVar5 = (**(code **)(*local_40 + 0x34))(local_40,&DAT_006f2c3c);
      uVar1 = *(uint *)(*(int *)(param_1[0x30] + 0xc + iVar7 * 0x40) + 0x14);
      local_50 = (int *)(uVar1 + uVar5);
      local_4c = ((int)uVar1 >> 0x1f) + extraout_EDX + (uint)CARRY4(uVar1,uVar5);
      local_54 = 0x6f29f8;
      FUN_006cdb5c(PTR_DAT_006cc700);
      piVar2 = local_40;
      *(double *)(param_1[0x30] + 0x28 + iVar7 * 0x40) = (double)in_ST0;
      *in_FS_OFFSET = local_48;
      local_40 = (int *)0x6f2af4;
      in_ST0 = in_ST2;
      in_ST2 = in_ST4;
      in_ST4 = in_ST6;
      in_ST6 = in_ST5;
      FUN_006cee98(PTR_DAT_006cc754,local_48,piVar2);
      *(double *)(param_1[0x30] + 0x38 + iVar7 * 0x40) = (double)fVar8;
      iVar7 = iVar7 + 1;
      piVar14 = (int *)((int)piVar14 + -1);
      in_ST7 = in_ST6;
    } while (piVar14 != (int *)0x0);
  }
  puVar9 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_006f2b54;
  local_38 = (int *)0x6f2b29;
  FUN_006f4574(param_1,local_3c,puVar9);
  local_38 = (int *)0x6f2b31;
  FUN_006f2cd0(param_1);
  local_3c = &LAB_006f411c;
  local_40 = (int *)0x0;
  local_44 = (undefined1 *)0x0;
  local_48 = 0x6f2b4c;
  local_38 = param_1;
  FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,1);
  return;
}

