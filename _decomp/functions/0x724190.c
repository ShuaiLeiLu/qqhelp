// rea decompile_all
// name: FUN_00724190
// address: 0x724190
// body: available
// range: 0x724190-0x72433f inclusive
// range: 0x72434a-0x72437b inclusive
// range: 0x724386-0x7244e3 inclusive
// range: 0x7244ee-0x72451f inclusive
// range: 0x72452a-0x72462a inclusive
// range: 0x724635-0x7246dc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7241bf (push 0x7246dd followed by fs-segment stack chaining); handler 0x7246dd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7241d1 (push 0x72462b followed by fs-segment stack chaining); handler 0x72462b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x724211 (push 0x72437c followed by fs-segment stack chaining); handler 0x72437c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72427f (push 0x724340 followed by fs-segment stack chaining); handler 0x724340 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x724391 (push 0x724520 followed by fs-segment stack chaining); handler 0x724520 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72440b (push 0x7244e4 followed by fs-segment stack chaining); handler 0x7244e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00724190(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  int iVar6;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  undefined1 *local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  int *local_b0;
  undefined4 local_ac;
  int *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  int *local_8c;
  undefined4 local_88;
  int *local_84;
  int local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined *local_70;
  undefined4 local_6c;
  undefined *puStack_68;
  undefined4 local_64;
  undefined *local_60;
  int local_5c;
  undefined1 *local_58;
  undefined1 *puStack_54;
  undefined4 *puStack_50;
  undefined4 *local_4c;
  int *local_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int iStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  int iStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_10 = 0x17;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  uStack_20 = 0x7241b4;
  local_8 = param_1;
  FUN_00405e38(&local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_007246dd;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  local_9 = 0;
  puStack_30 = &LAB_0072462b;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_64 = 0;
  local_60 = (undefined *)0x0;
  local_5c = 0;
  local_58 = (undefined1 *)0x0;
  iStack_38 = 0x724206;
  iStack_2c = (int)register0x00000010 + -4;
  uStack_20 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NewVIP_00724738,
               s_http___nc_qzone_qq_com_cgi_bin_e_007246fc);
  uVar7 = 1;
  puStack_3c = &LAB_0072437c;
  puStack_40 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_40;
  puStack_44 = (undefined1 *)0x1;
  local_48 = &local_10;
  local_4c = (undefined4 *)0x724237;
  iStack_38 = (int)register0x00000010 + -4;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x1d),&local_6c);
  local_4c = (undefined4 *)0x724242;
  FUN_00405b74(&local_70,local_10);
  local_4c = (undefined4 *)0x72424d;
  FUN_005e5b04(local_70,(int)register0x00000010 + -0x18);
  local_4c = (undefined4 *)0x72425d;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_00724744,&local_74);
  local_4c = (undefined4 *)0x72426a;
  FUN_00405cb0(local_74,&DAT_00724754);
  if ((bool)uVar7) {
    local_9 = 1;
    puStack_50 = (undefined4 *)&LAB_00724340;
    puStack_54 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&puStack_54;
    local_58 = (undefined1 *)0x72428f;
    local_4c = (undefined4 *)((int)register0x00000010 + -4);
    iVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0072475c);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        local_58 = (undefined1 *)0x7242a9;
        FUN_00405b74(&local_7c,unaff_EBX);
        local_58 = (undefined1 *)local_7c;
        local_5c = 0x7242b9;
        uVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0072475c);
        local_5c = 0x7242c3;
        FUN_005ecadc(uVar4,iVar6,&local_84);
        local_5c = 0x7242d3;
        (**(code **)(*local_84 + 0x4c))(local_84,u_name_00724768,&local_80);
        local_5c = local_80;
        local_60 = &DAT_00724778;
        local_64 = 0x7242e8;
        uVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0072475c);
        local_64 = 0x7242f5;
        FUN_005ecadc(uVar4,iVar6,&local_8c);
        local_64 = 0x72430b;
        (**(code **)(*local_8c + 0x4c))(local_8c,&DAT_00724780,&local_88);
        local_64 = local_88;
        puStack_68 = &DAT_0072478c;
        local_6c = 0x724323;
        FUN_00405c68(&local_78,5);
        local_58 = (undefined1 *)0x72432e;
        FUN_00405564((int)register0x00000010 + -0x14,local_78);
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    *in_FS_OFFSET = (int)puStack_54;
    local_4c = (undefined4 *)0x72435d;
    FUN_004055e8(&local_90,&DAT_00724798,unaff_EBX);
    local_4c = (undefined4 *)0x724372;
    FUN_006d28f8(PTR_DAT_006cc754,local_90,0xff);
  }
  *in_FS_OFFSET = (int)local_48;
  uVar7 = 1;
  puStack_44 = &LAB_00724520;
  *in_FS_OFFSET = (int)&local_48;
  local_48 = (int *)0x0;
  local_4c = (undefined4 *)0x1;
  puStack_50 = &local_10;
  puStack_54 = (undefined1 *)0x7243b7;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_006ebda4(local_8,0x1d,&local_6c);
  puStack_54 = (undefined1 *)0x7243c5;
  FUN_00405b74(&local_94,local_10);
  puStack_54 = (undefined1 *)0x7243d3;
  FUN_005e5b04(local_94,(int)register0x00000010 + -0x18);
  puStack_54 = (undefined1 *)0x7243e6;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_00724744,&local_98);
  puStack_54 = (undefined1 *)0x7243f6;
  FUN_00405cb0(local_98,&DAT_00724754);
  if ((bool)uVar7) {
    local_9 = 1;
    local_58 = &LAB_007244e4;
    local_5c = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_5c;
    local_60 = (undefined *)0x72441b;
    puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
    iVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0072475c);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        local_60 = (undefined *)0x724438;
        FUN_00405b74(&local_a0,unaff_EBX);
        local_60 = (undefined *)local_a0;
        local_64 = 0x72444b;
        uVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0072475c);
        local_64 = 0x724458;
        FUN_005ecadc(uVar4,iVar6,&local_a8);
        local_64 = 0x72446e;
        (**(code **)(*local_a8 + 0x4c))(local_a8,u_name_00724768,&local_a4);
        local_64 = local_a4;
        puStack_68 = &DAT_00724778;
        local_6c = 0x724486;
        uVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0072475c);
        local_6c = 0x724493;
        FUN_005ecadc(uVar4,iVar6,&local_b0);
        local_6c = 0x7244a9;
        (**(code **)(*local_b0 + 0x4c))(local_b0,&DAT_00724780,&local_ac);
        local_6c = local_ac;
        local_70 = &DAT_0072478c;
        local_74 = 0x7244c4;
        FUN_00405c68(&local_9c,5);
        local_60 = (undefined *)0x7244d2;
        FUN_00405564((int)register0x00000010 + -0x14,local_9c);
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    *in_FS_OFFSET = local_5c;
    puStack_54 = (undefined1 *)0x724501;
    FUN_004055e8(&local_b4,&DAT_00724798,unaff_EBX);
    puStack_54 = (undefined1 *)0x724516;
    FUN_006d28f8(PTR_DAT_006cc754,local_b4,0xff);
  }
  piVar1 = local_48;
  *in_FS_OFFSET = (int)puStack_50;
  local_48 = (int *)0x724532;
  FUN_004052dc((int)register0x00000010 + -0x14,puStack_50,piVar1);
  iVar3 = *(int *)(local_8 + 0x158);
  uVar7 = iVar3 == 0;
  if (0 < iVar3) {
    do {
      local_48 = (int *)0x72454c;
      FUN_004055a4((int)register0x00000010 + -0x14,&DAT_007247b8);
      iVar3 = iVar3 + -1;
      uVar7 = iVar3 == 0;
    } while (!(bool)uVar7);
  }
  local_48 = (int *)0x724563;
  FUN_0040d0a8(*(undefined4 *)(local_8 + 0x15c),&local_b8);
  local_48 = (int *)0x724571;
  FUN_004056e8(local_b8,unaff_EBX);
  if ((bool)uVar7) {
    *in_FS_OFFSET = (int)puStack_44;
  }
  else {
    local_48 = (int *)0x724596;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NewVIP_00724738,
                 s_http___nc_qzone_qq_com_cgi_bin_c_007247c4);
    iVar3 = *(int *)(local_8 + 0x158);
    if (0 < iVar3) {
      iVar6 = 1;
      do {
        local_48 = (int *)0x1;
        local_4c = &local_10;
        puStack_50 = (undefined4 *)0x7245c6;
        FUN_006ebda4(local_8,CONCAT22((short)(iVar6 >> 0x1f),0x1d),&local_6c);
        puStack_50 = (undefined4 *)0x7245d3;
        iVar5 = FUN_004058e0(&DAT_00724800,local_10);
        if (iVar5 == 0) {
          local_9 = 1;
          puStack_50 = (undefined4 *)&DAT_00724814;
          puStack_54 = (undefined1 *)0x7245ed;
          FUN_0040d0a8(iVar6,&local_c0);
          puStack_54 = local_c0;
          local_58 = &LAB_00724824;
          local_5c = 0x724608;
          FUN_0040565c(&local_bc,3);
          local_48 = (int *)0x72461d;
          FUN_006d28f8(PTR_DAT_006cc754,local_bc,0xff);
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    *in_FS_OFFSET = (int)puStack_44;
  }
  puVar2 = puStack_30;
  *in_FS_OFFSET = iStack_38;
  puStack_30 = &LAB_007246e7;
  iStack_34 = 0x724652;
  FUN_00405300(&local_c0,4,puVar2);
  iStack_34 = 0x72465d;
  FUN_00407300(&local_b0);
  iStack_34 = 0x724668;
  FUN_004059e8(&local_ac);
  iStack_34 = 0x724673;
  FUN_00407300(&local_a8);
  iStack_34 = 0x724683;
  FUN_00405a00(&local_a4,5);
  iStack_34 = 0x72468e;
  FUN_004052dc(&local_90);
  iStack_34 = 0x724699;
  FUN_00407300(&local_8c);
  iStack_34 = 0x7246a4;
  FUN_004059e8(&local_88);
  iStack_34 = 0x7246ac;
  FUN_00407300(&local_84);
  iStack_34 = 0x7246b9;
  FUN_00405a00(&local_80,5);
  iStack_34 = 0x7246c7;
  FUN_00405f08(&local_6c,PTR_DAT_006cc4e0);
  iStack_34 = 0x7246cf;
  FUN_00407300((int)register0x00000010 + -0x18);
  iStack_34 = 0x7246dc;
  FUN_00405300((int)register0x00000010 + -0x14,2);
  return;
}

