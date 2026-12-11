// rea decompile_all
// name: FUN_0058f5ec
// address: 0x58f5ec
// body: available
// range: 0x58f5ec-0x58fa49 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58f60d (push 0x58fa4a followed by fs-segment stack chaining); handler 0x58fa4a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058f5ec(int *param_1,int param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  int *piVar3;
  char cVar4;
  byte bVar5;
  undefined1 uVar6;
  int *piVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  int iVar10;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined *local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58 [2];
  undefined *local_50;
  undefined1 local_4c;
  undefined4 *local_48;
  undefined1 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined4 uStack_30;
  undefined **local_2c;
  int *local_28;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  local_1c = local_58 + 0x15;
  iVar10 = 0xe;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_20 = &LAB_0058fa4a;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  *(undefined1 *)(param_1 + 0x10) = 0;
  if (*(char *)((int)param_1 + 0x61) == '\0') {
    param_1[0x20] = 0;
    local_1c = local_58 + 0x15;
  }
  else {
    local_28 = (int *)0x58f626;
    iVar10 = FUN_0040437c(PTR_PTR_00426744,1);
    param_1[0x20] = iVar10;
    local_28 = (int *)0x58f637;
    FUN_0042b9f4(iVar10,1);
  }
  local_28 = (int *)0x58f648;
  FUN_00590b0c(param_2);
  param_1[0x14] = *(int *)(param_2 + 8);
  param_1[0x15] = *(int *)(param_2 + 0xc);
  *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x10);
  while( true ) {
    local_28 = (int *)0x58f668;
    FUN_005909fc(param_2,0x3c,local_58 + 0x11);
    local_28 = (int *)0x58f66f;
    cVar4 = FUN_0058f020(param_1);
    if (cVar4 == '\0') {
      local_28 = (int *)0x58f681;
      FUN_00591fd4(unaff_ESI,(int)local_58 + 0x43,&local_38);
      local_28 = (int *)0x58f68c;
      FUN_00405374(local_58 + 0x11,local_38);
    }
    local_28 = (int *)0x58f694;
    iVar10 = FUN_0040559c(unaff_ESI);
    if (0 < iVar10) {
      local_28 = (int *)0x58f6a6;
      piVar7 = (int *)FUN_0058920c(PTR_PTR_00586458,1,param_1);
      local_28 = (int *)0x58f6b5;
      (**(code **)(*piVar7 + 0x1bc))(piVar7,unaff_ESI);
      local_28 = (int *)0x58f6bf;
      FUN_0043de24(param_1[0xe],piVar7);
      local_28 = (int *)0x58f6c8;
      FUN_0058ef90(param_1,piVar7);
      local_28 = (int *)0x58f6d1;
      FUN_0058ef70(param_1,piVar7);
    }
    if (*(char *)(param_2 + 0x50) != '\0') break;
    local_28 = (int *)0x58f6e2;
    FUN_00590830(param_2);
    local_28 = (int *)0x58f6e9;
    cVar4 = FUN_00590834(param_2);
    if (cVar4 == '<') {
      local_28 = (int *)0x58f6fb;
      bVar5 = FUN_00590d98(param_2);
      if (bVar5 == 0x11) {
        local_28 = &local_3c;
        local_2c = (undefined **)0x58f715;
        FUN_004077e0(&PTR_DAT_00588ff4,&local_40);
        local_2c = (undefined **)local_40;
        local_50 = (undefined *)CONCAT31(local_50._1_3_,0x3c);
        local_4c = 2;
        uStack_30 = 0x58f727;
        local_58[0] = FUN_00590770(param_2);
        ppuVar2 = local_2c;
        local_48 = local_58;
        local_44 = 0x10;
        local_2c = (undefined **)0x58f745;
        FUN_0040e878(ppuVar2,&local_50,1);
        local_28 = (int *)local_3c;
        local_2c = (undefined **)0x58f754;
        (**(code **)(*param_1 + 0x30))(param_1,param_1,2);
        goto LAB_0058f9ed;
      }
      puVar1 = (&PTR_LAB_0077f1a0)[bVar5];
      if (puVar1 == (undefined *)0x0) {
        local_28 = &local_5c;
        local_50 = (&PTR_s_Element_0077f354)[bVar5];
        local_4c = 0xb;
        local_2c = (undefined **)0x58f787;
        local_58[0] = FUN_00590770(param_2);
        local_48 = local_58;
        local_44 = 0x10;
        local_2c = &local_50;
        uStack_30 = 0x58f7a8;
        FUN_004077e0(&PTR_DAT_00588ffc,&local_60);
        ppuVar2 = local_2c;
        local_2c = (undefined **)0x58f7b6;
        FUN_0040e878(local_60,ppuVar2,1);
        local_28 = (int *)local_5c;
        local_2c = (undefined **)0x58f7c5;
        (**(code **)(*param_1 + 0x30))(param_1,param_1,2);
        goto LAB_0058f9ed;
      }
      local_28 = (int *)0x58f7d4;
      piVar7 = (int *)(**(code **)(puVar1 + 0x60))(puVar1,1,param_1);
      local_28 = (int *)0x58f7e2;
      FUN_0043de24(param_1[0xe],piVar7);
      if (bVar5 != 0) {
        local_28 = (int *)0x58f7f2;
        FUN_0058ef90(param_1,piVar7);
      }
      local_28 = (int *)0x58f7fc;
      (**(code **)(*piVar7 + 0x74))(piVar7,param_2);
      local_28 = (int *)0x58f806;
      FUN_0058ef70(param_1,piVar7);
      local_28 = (int *)0x58f80e;
      cVar4 = (**(code **)(*piVar7 + 0x7c))();
      if (cVar4 == '\x06') {
        local_28 = (int *)0x58f81f;
        FUN_0058d858(piVar7,&local_1c);
        local_28 = (int *)0x58f827;
        uVar6 = FUN_005923d8(local_1c);
        *(undefined1 *)(param_2 + 0x24) = uVar6;
        local_28 = (int *)0x58f837;
        uVar8 = FUN_0059236c(local_1c,0xfde9);
        local_28 = (int *)0x58f840;
        FUN_00590a68(param_2,uVar8);
        local_28 = &local_64;
        local_2c = (undefined **)0x58f84e;
        FUN_0058d858(piVar7,&local_68);
        local_50 = local_68;
        local_4c = 0xb;
        local_48 = *(undefined4 **)(param_2 + 0x28);
        local_44 = 0;
        local_2c = (undefined **)0x58f874;
        FUN_0040e878(s_declaration_with_encoding___s__a_0058fa60,&local_50,1);
        local_28 = (int *)local_64;
        local_2c = (undefined **)0x58f883;
        (**(code **)(*param_1 + 0x30))(param_1,param_1,0);
      }
      local_28 = (int *)0x58f88b;
      cVar4 = (**(code **)(*piVar7 + 0x7c))();
      if ((cVar4 == '\x03') && ((char)param_1[0x12] != '\0')) {
        local_28 = (int *)s_option_DropCommentsOnParse_is_tr_0058fa98;
        local_2c = (undefined **)0x58f8a5;
        (**(code **)(*param_1 + 0x30))(param_1,param_1,0);
        local_28 = (int *)0x58f8b0;
        FUN_0043df10(param_1[0xe],piVar7);
      }
    }
    if (((char)param_1[0x10] != '\0') || (*(char *)(param_2 + 0x50) != '\0')) break;
  }
  if (*(char *)((int)param_1 + 0x61) != '\0') {
    local_28 = (int *)0x58f8d2;
    for (piVar7 = (int *)FUN_0058ec28(param_1[0xe]); piVar7 != (int *)0x0;
        piVar7 = (int *)FUN_0058ec3c(param_1[0xe],piVar7)) {
      local_28 = (int *)0x58f8ea;
      (**(code **)(*piVar7 + 0x14))(piVar7,&local_6c);
      local_28 = (int *)0x58f8fe;
      cVar4 = (**(code **)(*(int *)param_1[0x20] + 0x8c))((int *)param_1[0x20],local_6c,&local_24);
      if (cVar4 != '\0') {
        local_28 = (int *)0x58f91f;
        local_24 = (**(code **)(*(int *)piVar7[2] + 0xb0))((int *)piVar7[2],piVar7);
        uStack_30 = uStack_30 & 0xffffff;
        puVar9 = (undefined1 *)(*(int *)(piVar7[6] + 8) + -1);
        iVar10 = piVar7[3] - (int)puVar9;
        if (iVar10 == 0 || piVar7[3] < (int)puVar9) {
          local_34 = iVar10 + -1;
          local_20 = puVar9;
          do {
            local_28 = (int *)0x58f946;
            local_2c = (undefined **)FUN_0058ec08(piVar7[6],local_20);
            local_28 = (int *)0x58f956;
            (**(code **)(*piVar7 + 0xa4))(piVar7,local_2c);
            piVar3 = local_28;
            iVar10 = *local_28;
            local_28 = (int *)0x58f968;
            (**(code **)(iVar10 + 0xb4))(piVar3,local_24 + 1,local_2c);
            uStack_30 = CONCAT13(1,(undefined3)uStack_30);
            local_20 = local_20 + -1;
            local_34 = local_34 + 1;
          } while (local_34 != 0);
        }
        if (uStack_30._3_1_ != '\0') {
          local_28 = &local_70;
          local_2c = (undefined **)0x58f988;
          (**(code **)(*piVar7 + 0x14))(piVar7,&local_74);
          local_50 = local_74;
          local_4c = 0xb;
          local_2c = (undefined **)0x58f999;
          local_58[0] = FUN_0058b95c(piVar7);
          local_48 = local_58;
          local_44 = 0x10;
          local_2c = (undefined **)0x58f9bb;
          FUN_0040e878(s_correctly_closed_node___s__at_po_0058fad8,&local_50,1);
          local_28 = (int *)local_70;
          local_2c = (undefined **)0x58f9ca;
          (**(code **)(*param_1 + 0x30))(param_1,param_1,0);
        }
      }
      local_28 = (int *)0x58f9d5;
    }
    local_28 = (int *)0x58f9ed;
    FUN_00414340(param_1 + 0x20);
  }
LAB_0058f9ed:
  puVar9 = (undefined1 *)local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = (undefined4 *)&LAB_0058fa51;
  local_20 = (undefined1 *)0x58fa02;
  FUN_004052dc(&local_74,local_24,puVar9);
  local_20 = (undefined1 *)0x58fa0a;
  FUN_004052dc(&local_70);
  local_20 = (undefined1 *)0x58fa17;
  FUN_00405300(&local_6c,2);
  local_20 = (undefined1 *)0x58fa24;
  FUN_00405300(&local_64,3);
  local_20 = (undefined1 *)0x58fa31;
  FUN_00405300(&local_40,2);
  local_20 = (undefined1 *)0x58fa39;
  FUN_004052dc(&local_38);
  local_20 = (undefined1 *)0x58fa41;
  FUN_004052dc(&local_1c);
  local_20 = (undefined1 *)0x58fa49;
  FUN_004052dc(local_58 + 0x11);
  return;
}

