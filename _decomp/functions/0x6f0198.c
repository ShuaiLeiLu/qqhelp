// rea decompile_all
// name: FUN_006f0198
// address: 0x6f0198
// body: available
// range: 0x6f0198-0x6f0a25 inclusive
// range: 0x6f0a30-0x6f0a59 inclusive
// range: 0x6f0a6d-0x6f0aa5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f01d2 (push 0x6f0b35 followed by fs-segment stack chaining); handler 0x6f0b35 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f01e0 (push 0x6f0ab7 followed by fs-segment stack chaining); handler 0x6f0ab7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f024f (push 0x6f0aa6 followed by fs-segment stack chaining); handler 0x6f0aa6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f027f (push 0x6f0a5a followed by fs-segment stack chaining); handler 0x6f0a5a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f028d (push 0x6f0a26 followed by fs-segment stack chaining); handler 0x6f0a26 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x6f0a17 to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f0198(int *param_1,undefined4 param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int *extraout_EDX;
  uint uVar7;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar8;
  float10 in_ST1;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined4 local_70;
  undefined *local_6c;
  undefined *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  undefined1 *local_50;
  int *local_4c;
  undefined1 *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int local_28;
  int *local_24;
  int *local_20;
  
  iVar6 = 0xd;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  UNLOCK();
  local_24 = (int *)0x0;
  local_20 = (int *)0x6f01bf;
  FUN_00407374(param_2);
  local_20 = (int *)0x6f01c7;
  FUN_00407374(local_24);
  local_24 = &DAT_006f0b35;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30 = &DAT_006f0ab7;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_2c = (int *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  if (param_1 == DAT_0078dc08) {
    local_38 = (int *)0x6f01f8;
    local_2c = (int *)((int)register0x00000010 + -4);
    local_20 = (int *)((int)register0x00000010 + -4);
    cVar1 = FUN_00724158(DAT_0078dc08);
    if (cVar1 != '\0') {
      local_38 = (int *)0x6f0207;
      iVar6 = (**(code **)(*local_20 + 0x90))();
      iVar6 = *(int *)(iVar6 + 8);
      local_38 = (int *)0x6f0215;
      iVar3 = (**(code **)(*local_24 + 0x90))();
      local_38 = (int *)(iVar6 + *(int *)(iVar3 + 8));
      goto LAB_006f0228;
    }
  }
  local_38 = (int *)0x6f0225;
  iVar6 = (**(code **)(*local_20 + 0x90))();
  local_38 = *(int **)(iVar6 + 8);
LAB_006f0228:
  local_3c = (int *)0x6f0241;
  FUN_00406a34(param_1 + 0x28,PTR_DAT_006eb4f4,1);
  local_3c = (int *)&LAB_006f0aa6;
  local_40 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (int *)0x6f025d;
  local_38 = (int *)((int)register0x00000010 + -4);
  iVar6 = (**(code **)(*local_20 + 0x90))();
  iVar6 = *(int *)(iVar6 + 8);
  if (iVar6 + -1 < 0) {
    local_48 = &LAB_006f5320;
    local_4c = (int *)0x0;
    local_50 = (undefined1 *)0x0;
    local_54 = (int *)0x6f0a88;
    local_44 = param_1;
    FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,1);
    piVar5 = local_38;
    *in_FS_OFFSET = (int)local_40;
    local_38 = (int *)&LAB_006f0aad;
    local_3c = (int *)0x6f0a9d;
    FUN_006f1f20(param_1,local_40,piVar5);
    local_3c = (int *)0x6f0aa5;
    FUN_006ee700(param_1);
    return;
  }
  local_48 = &LAB_006f0a5a;
  local_4c = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_4c;
  local_54 = (int *)&LAB_006f0a26;
  local_58 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_58;
  *(undefined4 *)(param_1[0x28] + 8) = 0;
  *(undefined4 *)param_1[0x28] = 0;
  *(undefined1 *)(param_1[0x28] + 0x18) = 0;
  local_5c = (int *)0x6f02d3;
  local_50 = (undefined1 *)((int)register0x00000010 + -4);
  local_44 = (int *)((int)register0x00000010 + -4);
  local_28 = iVar6;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f02de;
  FUN_005ecadc(uVar4,0,&local_2c);
  local_5c = (int *)0x6f02eb;
  uVar4 = (**(code **)(*local_2c + 0x34))(local_2c,&DAT_006f0b48);
  *(undefined4 *)(param_1[0x28] + 4) = uVar4;
  local_5c = (int *)0x6f030c;
  uVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
  *(undefined4 *)(param_1[0x28] + 0xc) = uVar4;
  local_5c = (int *)0x6f0328;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f0333;
  FUN_005ecadc(uVar4,0,&local_30);
  local_5c = (int *)0x6f0340;
  uVar4 = (**(code **)(*local_30 + 0x34))(local_30,&DAT_006f0b50);
  *(undefined4 *)(param_1[0x28] + 0x2c) = uVar4;
  local_60 = (int *)0x6f035d;
  local_5c = (int *)((int)register0x00000010 + -4);
  FUN_006efdc8();
  piVar5 = local_5c;
  local_5c = (int *)0x6f0369;
  uVar4 = (**(code **)(*local_20 + 0x90))(local_20,*local_20,piVar5);
  local_5c = (int *)0x6f0374;
  FUN_005ecadc(uVar4,0,&local_34);
  local_5c = (int *)0x6f0381;
  uVar4 = (**(code **)(*local_34 + 0x34))(local_34,u_bitmap2_006f0b58);
  *(undefined4 *)(param_1[0x28] + 0x14) = uVar4;
  local_5c = (int *)0x6f039d;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f03a8;
  FUN_005ecadc(uVar4,0,&local_38);
  local_5c = (int *)0x6f03b5;
  (**(code **)(*local_38 + 0x34))(local_38,&DAT_006f0b6c);
  local_5c = (int *)0x6f03c3;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f03ce;
  FUN_005ecadc(uVar4,0,&local_3c);
  local_5c = (int *)0x6f03db;
  (**(code **)(*local_3c + 0x34))(local_3c,&DAT_006f0b74);
  local_5c = (int *)0x6f03e9;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f03f4;
  FUN_005ecadc(uVar4,0,&local_40);
  local_5c = (int *)0x6f0401;
  (**(code **)(*local_40 + 0x2c))(local_40,&DAT_006f0b7c);
  local_60 = (int *)0x6f040c;
  local_5c = (int *)((int)register0x00000010 + -4);
  FUN_006efea0();
  piVar5 = local_5c;
  local_5c = (int *)0x6f0418;
  uVar4 = (**(code **)(*local_20 + 0x90))(local_20,*local_20,piVar5);
  local_5c = (int *)0x6f0423;
  FUN_005ecadc(uVar4,0,&local_44);
  local_5c = (int *)0x6f0430;
  iVar6 = (**(code **)(*local_44 + 0x34))(local_44,&DAT_006f0b84);
  *(int *)(param_1[0x28] + 0x10) = iVar6 + 1;
  local_5c = (int *)0x6f044d;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f0458;
  FUN_005ecadc(uVar4,0,&local_4c);
  local_5c = (int *)0x6f0468;
  (**(code **)(*local_4c + 0x4c))(local_4c,&DAT_006f0b8c,&local_48);
  local_5c = (int *)0x6f0481;
  FUN_00405564(param_1[0x28] + 0x3c,local_48);
  local_5c = (int *)DAT_0078dc08[9];
  local_60 = (int *)DAT_0078dc08[8];
  local_64 = (int *)0x6f0494;
  FUN_0040d194(&local_50);
  local_5c = (int *)0x6f04ad;
  iVar6 = FUN_004058e0(local_50,*(undefined4 *)(param_1[0x28] + 0x3c));
  if (iVar6 < 1) {
    *(undefined1 *)(param_1[0x28] + 0x40) = 0;
  }
  else {
    *(undefined1 *)(param_1[0x28] + 0x40) = 1;
  }
  local_5c = (int *)0x6f04e2;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f04ed;
  FUN_005ecadc(uVar4,0,&local_54);
  local_5c = (int *)0x6f04fa;
  uVar4 = (**(code **)(*local_54 + 0x34))(local_54,&DAT_006f0b94);
  *(undefined4 *)(param_1[0x28] + 0x30) = uVar4;
  local_5c = (int *)0x6f0516;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f0521;
  FUN_005ecadc(uVar4,0,&local_58);
  local_5c = (int *)0x6f052e;
  uVar4 = (**(code **)(*local_58 + 0x34))(local_58,&DAT_006f0b9c);
  *(undefined4 *)(param_1[0x28] + 0x34) = uVar4;
  local_5c = (int *)0x6f054a;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f0555;
  FUN_005ecadc(uVar4,0,&local_5c);
  piVar5 = local_5c;
  iVar6 = *local_5c;
  local_5c = (int *)0x6f0562;
  uVar4 = (**(code **)(iVar6 + 0x34))(piVar5,&DAT_006f0ba4);
  *(undefined4 *)(param_1[0x28] + 0x38) = uVar4;
  if (*(char *)(param_1[0x28] + 0x19) == '\x02') {
    if ((*(int *)(param_1[0x28] + 0x34) < 1) ||
       (*(int *)(param_1[0x28] + 0x38) < *(int *)(param_1[0x28] + 0x34))) {
      *(undefined1 *)(param_1[0x28] + 0x41) = 0;
    }
    else {
      *(undefined1 *)(param_1[0x28] + 0x41) = 1;
    }
  }
  local_5c = (int *)0x6f05d4;
  uVar4 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f05df;
  FUN_005ecadc(uVar4,0,&local_60);
  local_5c = (int *)0x6f05ec;
  uVar4 = (**(code **)(*local_60 + 0x34))(local_60,&DAT_006f0bac);
  *(undefined4 *)(param_1[0x28] + 0x58) = uVar4;
  if (*(int *)(param_1[0x28] + 0xc) == 0) {
    if (0 < *(int *)(param_1[0x28] + 4)) {
      local_5c = (int *)0x6f0997;
      FUN_0040d0a8(*(undefined4 *)(param_1[0x28] + 4),&local_6c);
      local_5c = (int *)0x6f09a7;
      FUN_004055e8(&local_68,&DAT_006f0bc0,local_6c);
      local_5c = (int *)0x6f09b6;
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0);
      local_5c = (int *)0x40040;
      local_60 = (int *)&DAT_006f0bd8;
      local_64 = *(int **)PTR_DAT_0078762c;
      local_68 = &DAT_006f0be4;
      local_6c = &DAT_006f0bf0;
      local_70 = *(undefined4 *)PTR_DAT_00787200;
      puVar11 = &DAT_006f0be4;
      puVar10 = &DAT_006f0c00;
      iVar6 = param_1[6];
      puVar9 = &DAT_006f0c10;
      FUN_0040565c(&local_70,9);
      uVar4 = FUN_0040579c(local_70);
      FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,uVar4,&DAT_006f0c40,puVar9,iVar6,puVar10,puVar11)
      ;
                    /* WARNING: Subroutine does not return */
      ExitProcess(0);
    }
  }
  else {
    local_60 = (int *)0x6f061b;
    local_5c = (int *)((int)register0x00000010 + -4);
    uVar4 = FUN_006eff24();
    *(undefined4 *)(param_1[0x28] + 0x2c) = uVar4;
    fVar8 = in_ST0;
    if (*(int *)(param_1[0x28] + 0x2c) < 6) {
      local_5c = (int *)0x6f064c;
      uVar4 = (**(code **)(*local_20 + 0x90))();
      local_5c = (int *)0x6f0657;
      FUN_005ecadc(uVar4,0,&local_64);
      local_5c = (int *)0x6f0664;
      local_60 = (int *)(**(code **)(*local_64 + 0x34))(local_64,&DAT_006f0bb4);
      local_68 = (undefined *)0x6f066c;
      local_64 = (int *)((int)register0x00000010 + -4);
      local_5c = extraout_EDX;
      piVar5 = (int *)FUN_006eff24();
      if ((int *)((int)piVar5 >> 0x1f) == local_5c) {
        bVar2 = piVar5 <= local_60;
      }
      else {
        bVar2 = (int)piVar5 >> 0x1f <= (int)local_5c;
      }
      *(bool *)(param_1[0x28] + 0x42) = bVar2;
      fVar8 = in_ST0;
    }
    in_ST0 = in_ST1;
    local_5c = (int *)0x6f06ae;
    cVar1 = FUN_0074179c(DAT_0078dc08,*(undefined4 *)(param_1[0x28] + 4));
    if (cVar1 != '\0') {
      *(undefined1 *)(param_1[0x28] + 0x42) = 1;
    }
    uVar7 = *(uint *)(*(int *)(param_1[0x28] + 0xc) + 0x6c);
    if (((*(int *)(param_1[0x28] + 0x14) == 2) &&
        (*(int *)(*(int *)(param_1[0x28] + 0xc) + 0x18) < 2)) ||
       ((*(int *)(param_1[0x28] + 0x14) == 4 && (*(int *)(*(int *)(param_1[0x28] + 0xc) + 0x18) < 4)
        ))) {
      uVar7 = ((int)(uVar7 << 2) / 3000) * 600;
      local_60 = (int *)(uVar7 + *(uint *)(param_1[0x28] + 0x58));
      local_5c = (int *)(((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar7,*(uint *)(param_1[0x28] + 0x58)))
      ;
      local_64 = (int *)0x6f0775;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(param_1[0x28] + 0x50) = (double)fVar8;
    }
    else if ((*(int *)(param_1[0x28] + 0x14) == 8) &&
            (*(int *)(*(int *)(param_1[0x28] + 0xc) + 0x18) < 8)) {
      iVar6 = uVar7 * 3;
      if (iVar6 < 0) {
        iVar6 = iVar6 + 3;
      }
      uVar7 = (int)(CONCAT44(iVar6 >> 0x1f,iVar6 >> 2) / 600) * 600;
      local_60 = (int *)(uVar7 + *(uint *)(param_1[0x28] + 0x58));
      local_5c = (int *)(((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar7,*(uint *)(param_1[0x28] + 0x58)))
      ;
      local_64 = (int *)0x6f07fc;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(param_1[0x28] + 0x50) = (double)fVar8;
    }
    else if ((*(int *)(param_1[0x28] + 0x14) == 0x10) &&
            (*(int *)(*(int *)(param_1[0x28] + 0xc) + 0x18) < 0x10)) {
      uVar7 = ((int)(uVar7 * 0x12) / 15000) * 600;
      local_60 = (int *)(uVar7 + *(uint *)(param_1[0x28] + 0x58));
      local_5c = (int *)(((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar7,*(uint *)(param_1[0x28] + 0x58)))
      ;
      local_64 = (int *)0x6f0887;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(param_1[0x28] + 0x50) = (double)fVar8;
    }
    else if ((*(int *)(param_1[0x28] + 0x14) == 0x20) &&
            (*(int *)(*(int *)(param_1[0x28] + 0xc) + 0x18) < 0x20)) {
      uVar7 = ((int)(uVar7 * 0x12) / 15000) * 600;
      local_60 = (int *)(uVar7 + *(uint *)(param_1[0x28] + 0x58));
      local_5c = (int *)(((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar7,*(uint *)(param_1[0x28] + 0x58)))
      ;
      local_64 = (int *)0x6f0912;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(param_1[0x28] + 0x50) = (double)fVar8;
    }
    else {
      local_60 = (int *)(uVar7 + *(uint *)(param_1[0x28] + 0x58));
      local_5c = (int *)(((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar7,*(uint *)(param_1[0x28] + 0x58)))
      ;
      local_64 = (int *)0x6f0953;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(param_1[0x28] + 0x50) = (double)fVar8;
    }
  }
  piVar5 = local_44;
  *in_FS_OFFSET = (int)local_58;
  *in_FS_OFFSET = (int)local_4c;
  local_44 = (int *)&DAT_006f0a61;
  local_48 = (undefined1 *)0x6f0a47;
  FUN_006cee98(PTR_DAT_006cc754,local_4c,piVar5);
  *(double *)(param_1[0x28] + 0x60) = (double)in_ST0;
  return;
}

