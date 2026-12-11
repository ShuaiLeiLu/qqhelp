// rea decompile_all
// name: FUN_0064fe70
// address: 0x64fe70
// body: available
// range: 0x64fe70-0x6501fd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64fe9a (push 0x6504b0 followed by fs-segment stack chaining); handler 0x6504b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64feef (push 0x650400 followed by fs-segment stack chaining); handler 0x650400 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64fefd (push 0x65021b followed by fs-segment stack chaining); handler 0x65021b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6500c0 (push 0x6501fe followed by fs-segment stack chaining); handler 0x6501fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064fe70(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,byte param_5
                 )

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  char *pcVar10;
  int iVar11;
  int *in_FS_OFFSET;
  undefined1 uVar12;
  int local_90;
  char *local_8c;
  undefined1 *local_88;
  int *local_84;
  char *local_80;
  int *piStack_7c;
  char **ppcStack_78;
  int *piStack_74;
  int local_70;
  char *local_6c;
  undefined1 *local_68;
  int *local_64;
  int *local_60;
  undefined1 *local_5c;
  undefined1 *local_58;
  int *local_54;
  undefined1 *local_50;
  int *local_4c;
  int *local_48;
  undefined1 *local_44;
  int local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  int local_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 uStack_20;
  
  uStack_20 = (int)register0x00000010 + -4;
  iVar8 = 0x19;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_006504b0;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_2c = (undefined1 *)0x64fea5;
  FUN_0064259c(param_1);
  local_2c = (undefined1 *)0x64fead;
  FUN_006418cc(param_1);
  local_2c = (undefined1 *)0x64feb5;
  FUN_006418e4(param_1);
  local_2c = (undefined1 *)0x64febd;
  iVar8 = FUN_00641878(param_1);
  uStack_20 = CONCAT13((param_5 & 2) != 0,(undefined3)uStack_20);
  local_2c = (undefined1 *)0x64fed6;
  iVar4 = FUN_0040437c(PTR_PTR_004260e0,1);
  local_2c = (undefined1 *)0x64fee4;
  (**(code **)(*param_1 + 0xfc))();
  puStack_30 = &LAB_00650400;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_3c = &LAB_0065021b;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x64ff0e;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00642660(param_1,iVar4,param_2);
  if (param_1[0x60] == 0) {
    local_44 = (undefined1 *)0x64ff22;
    local_44 = (undefined1 *)FUN_00407300(&local_34);
    local_48 = (int *)0x1;
    local_4c = (int *)param_1[0x5e];
    local_50 = (undefined1 *)0x64ff37;
    (**(code **)(*local_4c + 0x13c))();
    local_44 = (undefined1 *)0x64ff3c;
    FUN_00407410();
    local_44 = (undefined1 *)0x64ff4c;
    FUN_00407318(param_1 + 0x60,local_34);
  }
  local_44 = (undefined1 *)0x64ff54;
  cVar3 = FUN_00651d44(param_1);
  if (cVar3 == '\x01') {
    iVar11 = *(int *)(iVar4 + 8);
    if (-1 < iVar11 + -1) {
      iVar9 = 0;
      do {
        local_44 = (undefined1 *)0x64ff78;
        iVar5 = FUN_00428d5c(iVar4,iVar9);
        local_44 = (undefined1 *)0x64ff87;
        iVar6 = FUN_004058e0(&DAT_006504d0,*(undefined4 *)(iVar5 + 0x38));
        if (iVar6 < 1) {
          local_44._1_3_ = (undefined3)((uint)&local_4c >> 8);
          local_44 = (undefined1 *)CONCAT31(local_44._1_3_,0xb);
          local_40 = *(int *)(iVar5 + 0x38);
          local_3c = (undefined1 *)CONCAT31(local_3c._1_3_,0xb);
          local_48 = (int *)0x64ffec;
          FUN_0040e878(s__s_s__006504ec,&local_48,1);
          local_44 = (undefined1 *)0x64fff7;
          FUN_00405374(&local_24,local_4c);
        }
        else {
          local_44._1_3_ = (undefined3)((uint)&local_38 >> 8);
          local_44 = (undefined1 *)CONCAT31(local_44._1_3_,0xb);
          local_40 = *(int *)(iVar5 + 0x38);
          local_3c = (undefined1 *)CONCAT31(local_3c._1_3_,0xb);
          local_48 = (int *)0x64ffb5;
          FUN_0040e878(s__s__s___006504dc,&local_48,1);
          local_44 = (undefined1 *)0x64ffc0;
          FUN_00405374(&local_24,local_38);
        }
        iVar9 = iVar9 + 1;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
    local_44 = (undefined1 *)0x650007;
    iVar11 = FUN_0040559c(local_24);
    uVar12 = iVar11 == 1;
    local_44 = (undefined1 *)0x650012;
    FUN_00405928(&local_24);
    local_44 = (undefined1 *)0x65001a;
    local_44 = (undefined1 *)FUN_004059e8(&local_50);
    local_48 = (int *)param_1[0x60];
    local_4c = (int *)0x65002d;
    (**(code **)(*local_48 + 0xd0))();
    local_44 = (undefined1 *)0x650032;
    FUN_00407410();
    local_44 = local_50;
    local_48 = (int *)0x650041;
    FUN_00405b74(&local_54,local_24);
    puVar2 = local_44;
    local_44 = (undefined1 *)0x65004a;
    FUN_00405cb0(puVar2,local_54);
    if (!(bool)uVar12) {
      local_44 = (undefined1 *)0x650057;
      FUN_00405b74(&local_58,local_24);
      local_44 = local_58;
      local_48 = (int *)param_1[0x60];
      local_4c = (int *)0x65006d;
      (**(code **)(*local_48 + 0xd4))();
      local_44 = (undefined1 *)0x650072;
      FUN_00407410();
    }
  }
  local_44 = (undefined1 *)0x65007c;
  FUN_0041fca8(&local_68,0);
  local_44 = local_5c;
  local_48 = local_60;
  local_4c = local_64;
  local_50 = local_68;
  local_54 = (int *)param_1[0x60];
  local_58 = (undefined1 *)0x65009a;
  (**(code **)(*local_54 + 0xc0))();
  local_58 = (undefined1 *)0x65009f;
  FUN_00407410();
  param_1[0x69] = iVar8;
  local_58 = (undefined1 *)0x6500b5;
  FUN_0063f4f4(param_1,6);
  local_5c = &LAB_006501fe;
  local_60 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_60;
  local_64 = (int *)0x6500d1;
  local_58 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*param_1 + 0x158))(param_1,iVar8);
  iVar8 = *(int *)(iVar4 + 8);
  if (iVar8 == 1) {
    local_64 = *(int **)(PTR_DAT_0078679c + 0xc);
    local_68 = *(undefined1 **)(PTR_DAT_0078679c + 8);
    local_6c = *(char **)(PTR_DAT_0078679c + 4);
    local_70 = *(int *)PTR_DAT_0078679c;
    piStack_74 = (int *)0x1;
    ppcStack_78 = (char **)0x0;
    piStack_7c = &local_70;
    local_80 = (char *)0x6500ff;
    uVar7 = FUN_00640668(param_1,param_2);
    local_80 = (char *)0x65010a;
    FUN_006479d0(uVar7,0,uStack_20 >> 0x18);
    local_80 = (char *)0x650115;
    FUN_00405b74(&local_6c,local_70);
    local_80 = local_6c;
    local_84 = (int *)param_1[0x60];
    local_88 = (undefined1 *)0x65012b;
    (**(code **)(*local_84 + 0x10c))();
    local_88 = (undefined1 *)0x650130;
    FUN_00407410();
  }
  else {
    if (-1 < iVar8 + -1) {
      pcVar10 = (char *)0x0;
      iVar11 = iVar8;
      do {
        local_64 = &local_28;
        local_68 = (undefined1 *)0x65014d;
        local_68 = (undefined1 *)FUN_00428d5c(iVar4,pcVar10);
        local_70 = 1;
        piStack_74 = (int *)0x0;
        ppcStack_78 = &local_80;
        piStack_7c = (int *)0x65015e;
        local_6c = pcVar10;
        FUN_00421ee0();
        puVar2 = local_68;
        if ((uStack_20._3_1_ == '\0') || (pcVar10 != (char *)(iVar8 + -1))) {
          uVar7 = 0;
        }
        else {
          uVar7 = 1;
        }
        local_68 = (undefined1 *)0x65017d;
        FUN_006479d0(puVar2,&local_80,uVar7);
        if (local_2c == (undefined1 *)0x0) {
          local_68 = (undefined1 *)0x6501a8;
          FUN_00405374(&local_2c,local_28);
        }
        else {
          local_68 = local_2c;
          local_6c = s_AND_006504fc;
          local_70 = local_28;
          piStack_74 = (int *)0x65019b;
          FUN_0040565c(&local_2c,3);
        }
        pcVar10 = pcVar10 + 1;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
    local_64 = (int *)0x6501ba;
    FUN_0041fca8(&local_90,local_2c);
    local_64 = local_84;
    local_68 = local_88;
    local_6c = local_8c;
    local_70 = local_90;
    piStack_74 = (int *)param_1[0x60];
    ppcStack_78 = (char **)0x6501e1;
    (**(code **)(*piStack_74 + 0xc0))();
    local_88 = (undefined1 *)0x6501e6;
    FUN_00407410();
  }
  piVar1 = piStack_7c;
  *in_FS_OFFSET = (int)local_84;
  piStack_7c = (int *)&LAB_00650205;
  local_80 = (char *)0x6501fd;
  FUN_0063f510(param_1,1,piVar1);
  return;
}

