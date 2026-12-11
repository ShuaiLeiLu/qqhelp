// rea decompile_all
// name: FUN_006a8ae4
// address: 0x6a8ae4
// body: available
// range: 0x6a8ae4-0x6a8dd1 inclusive
// range: 0x6a8ddc-0x6a9062 inclusive
// range: 0x6a906d-0x6a9085 inclusive
// range: 0x6a9090-0x6a90c0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a8b10 (push 0x6a90c1 followed by fs-segment stack chaining); handler 0x6a90c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a8b22 (push 0x6a9086 followed by fs-segment stack chaining); handler 0x6a9086 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a8bbd (push 0x6a8dd2 followed by fs-segment stack chaining); handler 0x6a8dd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a8e28 (push 0x6a9063 followed by fs-segment stack chaining); handler 0x6a9063 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a8ae4(int param_1,int *param_2)

{
  bool bVar1;
  int *piVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  char cVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int *extraout_EDX;
  int *extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar15;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *piVar16;
  int *local_c;
  int local_8;
  
  iVar14 = 0xb;
  do {
    iVar14 = iVar14 + -1;
  } while (iVar14 != 0);
  local_20 = (int *)0x6a8b05;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  local_24 = &DAT_006a90c1;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &DAT_006a9086;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (int *)0x6a8b35;
  local_2c = (int *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x24))(local_c,&DAT_006a90d8,&local_20);
  local_38 = (int *)0x6a8b40;
  iVar14 = (**(code **)(*local_20 + 0x90))();
  iVar14 = *(int *)(iVar14 + 8);
  local_38 = (int *)0x6a8b53;
  (**(code **)(*local_c + 0x24))(local_c,u_shed_006a90e4,&local_24);
  local_38 = (int *)0x6a8b5e;
  iVar10 = (**(code **)(*local_24 + 0x90))();
  local_38 = (int *)(iVar14 + *(int *)(iVar10 + 8));
  local_3c = (int *)0x6a8b78;
  FUN_00406a34(local_8 + 0x6c,PTR_DAT_00699ce0,1);
  iVar10 = 0;
  local_38 = (int *)0x6a8b90;
  (**(code **)(*local_c + 0x24))(local_c,&DAT_006a90d8,&local_28);
  local_38 = (int *)0x6a8b9b;
  iVar14 = (**(code **)(*local_28 + 0x90))();
  iVar14 = *(int *)(iVar14 + 8);
  if (-1 < iVar14 + -1) {
    piVar16 = (int *)0x0;
    fVar15 = in_ST0;
    fVar3 = in_ST1;
    fVar4 = in_ST2;
    fVar5 = in_ST3;
    fVar6 = in_ST4;
    fVar7 = in_ST5;
    fVar8 = in_ST6;
    do {
      in_ST6 = in_ST7;
      in_ST5 = fVar8;
      in_ST4 = fVar7;
      in_ST3 = fVar6;
      in_ST2 = fVar5;
      in_ST1 = fVar4;
      in_ST0 = fVar3;
      local_3c = (int *)&LAB_006a8dd2;
      local_40 = (int *)*in_FS_OFFSET;
      *in_FS_OFFSET = &local_40;
      local_44 = (int *)0x6a8bd0;
      local_38 = (int *)((int)register0x00000010 + -4);
      (**(code **)(*local_c + 0x24))(local_c,&DAT_006a90d8,&local_30);
      local_44 = (int *)0x6a8bdb;
      uVar11 = (**(code **)(*local_30 + 0x90))();
      local_44 = (int *)0x6a8be6;
      FUN_005ecadc(uVar11,piVar16,&local_2c);
      local_44 = (int *)0x6a8bf3;
      uVar11 = (**(code **)(*local_2c + 0x34))(local_2c,u_index_006a90f4);
      *(undefined4 *)(*(int *)(local_8 + 0x6c) + iVar10 * 0x20) = uVar11;
      local_44 = (int *)0x6a8c12;
      (**(code **)(*local_c + 0x24))(local_c,&DAT_006a90d8,&local_38);
      local_44 = (int *)0x6a8c1d;
      uVar11 = (**(code **)(*local_38 + 0x90))();
      local_44 = (int *)0x6a8c28;
      FUN_005ecadc(uVar11,piVar16,&local_34);
      local_44 = (int *)0x6a8c35;
      uVar11 = (**(code **)(*local_34 + 0x34))(local_34,u_animalid_006a9104);
      *(undefined4 *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20) = uVar11;
      local_44 = (int *)0x6a8c5b;
      uVar11 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,
                            *(undefined4 *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20));
      *(undefined4 *)(*(int *)(local_8 + 0x6c) + 8 + iVar10 * 0x20) = uVar11;
      local_44 = (int *)0x6a8c75;
      (**(code **)(*local_c + 0x24))(local_c,&DAT_006a90d8,&local_40);
      local_44 = (int *)0x6a8c80;
      uVar11 = (**(code **)(*local_40 + 0x90))();
      local_44 = (int *)0x6a8c8b;
      FUN_005ecadc(uVar11,piVar16,&local_3c);
      local_44 = (int *)0x6a8c98;
      local_48 = (int *)(**(code **)(*local_3c + 0x34))(local_3c,u_endtime_006a911c);
      local_4c = (int *)0x6a8ca4;
      local_44 = extraout_EDX;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(local_8 + 0x6c) + 0x10 + iVar10 * 0x20) = (double)fVar15;
      iVar12 = *(int *)(local_8 + 0x6c);
      *(undefined4 *)(iVar12 + 0x18 + iVar10 * 0x20) = *(undefined4 *)(local_8 + 0x98);
      *(undefined4 *)(iVar12 + 0x1c + iVar10 * 0x20) = *(undefined4 *)(local_8 + 0x9c);
      in_ST7 = in_ST6;
      if ((local_8 == DAT_0078d9f8) && (*(char *)(DAT_0078d9f8 + 0xf8) == '\0')) {
        if (((int)piVar16 < *(int *)(local_8 + 0xb4) + -8) &&
           (*(int *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20) != 0)) {
          local_44 = (int *)0x6a8d1b;
          fVar15 = in_ST6;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          bVar1 = (float10)*(double *)(*(int *)(local_8 + 0x6c) + 0x10 + iVar10 * 0x20) <= in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = fVar15;
          if (bVar1) {
            local_44 = (int *)0x1;
            local_4c = (int *)0x6a8d3c;
            local_48 = piVar16;
            FUN_006a91c8(local_8,0,0);
            *in_FS_OFFSET = local_48;
            *in_FS_OFFSET = local_3c;
            goto LAB_006a9098;
          }
        }
        in_ST7 = in_ST6;
        if (*(char *)(DAT_0078d9f8 + 0x108) == '\0') {
          local_44 = (int *)0x6a8d77;
          cVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoResearch_006a9130);
          if (((cVar9 != '\0') && ((int)piVar16 < *(int *)(local_8 + 0xb4) + -8)) &&
             (*(int *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20) == 0)) {
            local_44 = (int *)0x0;
            local_4c = (int *)0x6a8db9;
            local_48 = piVar16;
            uVar11 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoResearchID_006a914c);
            local_44 = (int *)0x6a8dc5;
            FUN_006a91c8(local_8,0,uVar11);
          }
        }
      }
      *in_FS_OFFSET = local_40;
      iVar10 = iVar10 + 1;
      piVar16 = (int *)((int)piVar16 + 1);
      iVar14 = iVar14 + -1;
      fVar15 = in_ST0;
      fVar3 = in_ST1;
      fVar4 = in_ST2;
      fVar5 = in_ST3;
      fVar6 = in_ST4;
      fVar7 = in_ST5;
      fVar8 = in_ST6;
    } while (iVar14 != 0);
  }
  local_38 = (int *)0x6a8dfb;
  (**(code **)(*local_c + 0x24))(local_c,u_shed_006a90e4,&local_44);
  local_38 = (int *)0x6a8e06;
  iVar14 = (**(code **)(*local_44 + 0x90))();
  iVar14 = *(int *)(iVar14 + 8);
  if (-1 < iVar14 + -1) {
    piVar16 = (int *)0x0;
    do {
      local_44 = (int *)&LAB_006a9063;
      local_48 = (int *)*in_FS_OFFSET;
      *in_FS_OFFSET = &local_48;
      local_4c = (int *)0x6a8e3b;
      local_40 = (int *)((int)register0x00000010 + -4);
      (**(code **)(*local_c + 0x24))(local_c,&DAT_006a90d8,&local_48);
      local_4c = (int *)0x6a8e46;
      iVar12 = (**(code **)(*local_48 + 0x90))();
      iVar12 = *(int *)(iVar12 + 8);
      local_4c = (int *)0x6a8e59;
      (**(code **)(*local_c + 0x24))(local_c,u_shed_006a90e4,&local_50);
      local_4c = (int *)0x6a8e64;
      uVar11 = (**(code **)(*local_50 + 0x90))();
      local_4c = (int *)0x6a8e6f;
      FUN_005ecadc(uVar11,piVar16,&local_4c);
      piVar2 = local_4c;
      iVar13 = *local_4c;
      local_4c = (int *)0x6a8e7c;
      iVar13 = (**(code **)(iVar13 + 0x34))(piVar2,u_index_006a90f4);
      *(int *)(*(int *)(local_8 + 0x6c) + iVar10 * 0x20) = iVar12 + iVar13;
      local_4c = (int *)0x6a8e9d;
      (**(code **)(*local_c + 0x24))(local_c,u_shed_006a90e4,&local_58);
      local_4c = (int *)0x6a8ea8;
      uVar11 = (**(code **)(*local_58 + 0x90))();
      local_4c = (int *)0x6a8eb3;
      FUN_005ecadc(uVar11,piVar16,&local_54);
      local_4c = (int *)0x6a8ec0;
      uVar11 = (**(code **)(*local_54 + 0x34))(local_54,u_animalid_006a9104);
      *(undefined4 *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20) = uVar11;
      local_4c = (int *)0x6a8ee6;
      uVar11 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,
                            *(undefined4 *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20));
      *(undefined4 *)(*(int *)(local_8 + 0x6c) + 8 + iVar10 * 0x20) = uVar11;
      local_4c = (int *)0x6a8f00;
      (**(code **)(*local_c + 0x24))(local_c,u_shed_006a90e4,&local_60);
      local_4c = (int *)0x6a8f0b;
      uVar11 = (**(code **)(*local_60 + 0x90))();
      local_4c = (int *)0x6a8f16;
      FUN_005ecadc(uVar11,piVar16,&local_5c);
      local_4c = (int *)0x6a8f23;
      local_50 = (int *)(**(code **)(*local_5c + 0x34))(local_5c,u_endtime_006a911c);
      local_54 = (int *)0x6a8f2f;
      local_4c = extraout_EDX_00;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(local_8 + 0x6c) + 0x10 + iVar10 * 0x20) = (double)in_ST0;
      iVar12 = *(int *)(local_8 + 0x6c);
      *(undefined4 *)(iVar12 + 0x18 + iVar10 * 0x20) = *(undefined4 *)(local_8 + 0x98);
      *(undefined4 *)(iVar12 + 0x1c + iVar10 * 0x20) = *(undefined4 *)(local_8 + 0x9c);
      fVar15 = in_ST7;
      if ((local_8 == DAT_0078d9f8) && (*(char *)(DAT_0078d9f8 + 0xf8) == '\0')) {
        if (((int)piVar16 < *(int *)(local_8 + 0xb8) + -8) &&
           (*(int *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20) != 0)) {
          local_4c = (int *)0x6a8fa6;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          bVar1 = (float10)*(double *)(*(int *)(local_8 + 0x6c) + 0x10 + iVar10 * 0x20) <= in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          in_ST7 = fVar15;
          if (bVar1) {
            local_4c = (int *)0x1;
            local_54 = (int *)0x6a8fca;
            local_50 = piVar16;
            FUN_006a91c8(local_8,1,0);
            *in_FS_OFFSET = local_50;
            *in_FS_OFFSET = local_44;
            goto LAB_006a9098;
          }
        }
        fVar15 = in_ST7;
        if (*(char *)(DAT_0078d9f8 + 0x108) == '\0') {
          local_4c = (int *)0x6a9005;
          cVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_PeResearch_006a916c);
          if (((cVar9 != '\0') && ((int)piVar16 < *(int *)(local_8 + 0xb8) + -8)) &&
             (*(int *)(*(int *)(local_8 + 0x6c) + 4 + iVar10 * 0x20) == 0)) {
            local_4c = (int *)0x0;
            local_54 = (int *)0x6a9047;
            local_50 = piVar16;
            uVar11 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_PeResearchID_006a9188);
            local_4c = (int *)0x6a9056;
            FUN_006a91c8(local_8,1,uVar11);
          }
        }
      }
      *in_FS_OFFSET = local_48;
      iVar10 = iVar10 + 1;
      piVar16 = (int *)((int)piVar16 + 1);
      iVar14 = iVar14 + -1;
      in_ST0 = in_ST1;
      in_ST1 = in_ST2;
      in_ST2 = in_ST3;
      in_ST3 = in_ST4;
      in_ST4 = in_ST5;
      in_ST5 = in_ST6;
      in_ST6 = in_ST7;
      in_ST7 = fVar15;
    } while (iVar14 != 0);
  }
  piVar16 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = (int *)0x6a9098;
  FUN_00407300(&local_c,local_3c,piVar16);
LAB_006a9098:
  *in_FS_OFFSET = local_30;
  local_28 = (int *)&LAB_006a90c8;
  local_2c = (int *)0x6a90b8;
  FUN_00405f54(&local_60,PTR_DAT_005e53f8,0x11);
  local_2c = (int *)0x6a90c0;
  FUN_00407300(&local_c);
  return;
}

