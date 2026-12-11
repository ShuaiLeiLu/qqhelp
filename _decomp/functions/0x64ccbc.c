// rea decompile_all
// name: FUN_0064ccbc
// address: 0x64ccbc
// body: available
// range: 0x64ccbc-0x64d0a4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64cce7 (push 0x64d0a5 followed by fs-segment stack chaining); handler 0x64d0a5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064ccbc(int ****param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *****pppppiVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  uint unaff_EDI;
  uint *in_FS_OFFSET;
  bool bVar6;
  undefined1 uVar7;
  undefined1 local_80 [16];
  int ****local_70;
  int ****local_6c;
  int *local_68;
  int ****local_64;
  int ****local_60;
  int *local_5c;
  int ****local_58;
  int *piStack_54;
  int ****ppppiStack_50;
  int *****pppppiStack_4c;
  int ****local_48;
  int *****local_44;
  int ****local_40;
  int ***local_3c;
  int ****local_38;
  undefined1 *local_34;
  int ****local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  uint uVar8;
  uint uVar9;
  int *local_10;
  byte local_9;
  undefined4 local_8;
  
  local_10 = (int *)0xf;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  local_20 = (undefined1 *)0x64ccdc;
  local_8 = param_1;
  FUN_00407374(param_1);
  local_24 = &LAB_0064d0a5;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_28;
  local_2c = local_80 + 100;
  local_30 = local_8;
  local_34 = (undefined1 *)0x64ccf7;
  local_20 = local_80 + 0x7c;
  (*(code *)(*local_8)[0xc])();
  local_34 = (undefined1 *)0x64ccfc;
  FUN_00407410();
  local_34 = (undefined1 *)0x64cd10;
  local_9 = FUN_0064756c(unaff_EDI,
                         CONCAT31((int3)((uint)*(int *)(param_4 + -4) >> 8),
                                  *(undefined1 *)(*(int *)(param_4 + -4) + 0x1ed)));
  if (local_9 != 0) {
    uVar9 = 0;
    uVar8 = 0;
    local_34 = (undefined1 *)0x64cd2e;
    piVar2 = (int *)FUN_0063525c(param_2);
    local_34 = (undefined1 *)0x64cd37;
    iVar3 = FUN_00429bc8(param_2);
    piVar2[6] = iVar3;
    puVar5 = (undefined1 *)0x0;
    local_34 = (undefined1 *)0x64cd44;
    local_34 = (undefined1 *)FUN_004059e8(&local_20);
    local_38 = local_8;
    local_3c = (int ***)0x64cd4e;
    (*(code *)(*local_8)[0xb])();
    local_3c = (int ***)0x64cd53;
    FUN_00407410();
    local_3c = (int ***)0x64cd5e;
    FUN_00405564(&local_10,local_20);
LAB_0064cdde:
    if (local_10 != (int *)0x0) {
      local_3c = (int ***)0x64cdf2;
      iVar3 = FUN_00634a1c(param_2,local_10);
      if (iVar3 < 0) goto code_r0x0064cdfa;
    }
    puVar5 = puVar5 + 1;
    local_3c = (int ***)0x64cd69;
    local_3c = (int ***)FUN_004059e8(&local_24);
    local_40 = local_8;
    local_44 = (int *****)0x64cd73;
    (*(code *)(*local_8)[0xb])();
    local_3c = (int ***)0x64cd78;
    FUN_00407410();
    bVar6 = true;
    local_3c = (int ***)0x64cd82;
    FUN_00405cb0(local_24);
    if (bVar6) {
      local_3c = (int ***)&local_10;
      local_28 = (undefined1 *)((uint)local_28 & 0xffffff00);
      local_40 = (int ****)0x64cd9e;
      local_2c = puVar5;
      FUN_0040e878(s_COLUMN_d_0064d0bc,&local_2c,0);
    }
    else {
      local_3c = (int ***)&local_10;
      local_40 = (int ****)0x64cdac;
      local_40 = (int ****)FUN_004059e8(&local_40);
      local_44 = (int *****)local_8;
      local_48 = (int ****)0x64cdb6;
      (*(code *)(*local_8)[0xb])();
      local_40 = (int ****)0x64cdbb;
      FUN_00407410();
      local_3c = (int ***)local_40;
      local_38 = (int ****)CONCAT31(local_38._1_3_,0xf);
      local_30 = (int ****)((uint)local_30 & 0xffffff00);
      local_40 = (int ****)0x64cdde;
      local_34 = puVar5;
      FUN_0040e878(s__s__d_0064d0d0,&local_3c,1);
    }
    goto LAB_0064cdde;
  }
  goto LAB_0064d04a;
code_r0x0064cdfa:
  local_3c = (int ***)0x64ce04;
  (**(code **)(*piVar2 + 0x18))(piVar2,local_10);
  local_3c = (int ***)(local_80 + 100);
  local_40 = local_8;
  local_44 = (int *****)0x64ce11;
  (*(code *)(*local_8)[0xc])();
  local_44 = (int *****)0x64ce16;
  FUN_00407410();
  if (unaff_EDI == 0x83) {
    local_44 = (int *****)&local_44;
    local_48 = local_8;
    pppppiStack_4c = (int *****)0x64ce2c;
    (*(code *)(*local_8)[0x10])();
    local_44 = (int *****)0x64ce31;
    FUN_00407410();
    if ((char)local_44 == '\0') {
      local_44 = &local_48;
      local_48 = local_8;
      pppppiStack_4c = (int *****)0x64ce44;
      (*(code *)(*local_8)[0xf])();
      local_44 = (int *****)0x64ce49;
      FUN_00407410();
      if ((byte)local_48 < 10) {
        local_9 = 3;
      }
    }
  }
  uVar4 = (uint)local_9;
  if (local_9 < 0xc) {
    if (uVar4 == 1) {
LAB_0064ce91:
      local_44 = (int *****)(local_80 + 100);
      local_48 = local_8;
      pppppiStack_4c = (int *****)0x64ce9e;
      (*(code *)(*local_8)[10])();
      local_44 = (int *****)0x64cea3;
      FUN_00407410();
      uVar9 = unaff_EDI;
    }
    else if (uVar4 == 3) {
      uVar7 = *(char *)(param_4 + -5) == '\0';
      if (!(bool)uVar7) {
        local_44 = (int *****)0x64cf0c;
        local_44 = (int *****)FUN_0041b448(&local_58);
        local_48 = (int ****)0x64cf15;
        local_48 = (int ****)FUN_00407300(&local_5c);
        pppppiStack_4c = (int *****)0x64cf24;
        FUN_0041fc18(&local_6c,DAT_00785d4c);
        pppppiStack_4c = (int *****)local_60;
        ppppiStack_50 = local_64;
        piStack_54 = local_68;
        local_58 = local_6c;
        local_5c = (int *)0x64cf38;
        local_5c = (int *)FUN_00407300(&local_70);
        local_60 = local_8;
        local_64 = (int ****)0x64cf42;
        (*(code *)(*local_8)[7])();
        local_64 = (int ****)0x64cf47;
        FUN_00407410();
        local_64 = local_70;
        local_68 = (int *)0x64cf50;
        (*(code *)(*local_70)[10])();
        local_68 = (int *)0x64cf55;
        FUN_00407410();
        local_68 = local_5c;
        local_6c = (int ****)0x64cf5e;
        (**(code **)(*local_5c + 0x1c))();
        local_44 = (int *****)0x64cf63;
        FUN_00407410();
        local_44 = &local_58;
        local_48 = (int ****)0x64cf71;
        FUN_0041fb38(local_80,1);
        pppppiVar1 = local_44;
        local_44 = (int *****)0x64cf7a;
        FUN_00423848(pppppiVar1,local_80);
        if ((bool)uVar7) {
          local_9 = 0xe;
        }
      }
    }
    else if (uVar4 == 8) {
      local_44 = (int *****)&local_44;
      local_48 = local_8;
      pppppiStack_4c = (int *****)0x64cebb;
      (*(code *)(*local_8)[0xf])();
      pppppiStack_4c = (int *****)0x64cec0;
      FUN_00407410();
      uVar8 = (uint)local_44 & 0xff;
      pppppiStack_4c = (int *****)&local_44;
      ppppiStack_50 = local_8;
      piStack_54 = (int *)0x64ced5;
      (*(code *)(*local_8)[0x10])();
      local_44 = (int *****)0x64ceda;
      FUN_00407410();
      uVar9 = (int)(char)local_44;
      if ((char)local_44 < 0) {
        uVar9 = 4;
      }
    }
  }
  else {
    if ((uVar4 - 0xc < 2) || (uVar4 - 0x17 < 2)) goto LAB_0064ce91;
    if (uVar4 == 0x23) {
      uVar9 = 0x26;
    }
  }
  local_44 = (int *****)(local_80 + 100);
  local_48 = local_8;
  pppppiStack_4c = (int *****)0x64cf96;
  (*(code *)(*local_8)[9])();
  pppppiStack_4c = (int *****)0x64cf9b;
  FUN_00407410();
  if ((unaff_EDI & 0x100) != 0) {
    pppppiStack_4c = (int *****)0x64cfb1;
    FUN_00634b50(piVar2,DAT_0064d0d8 | *(byte *)((int)piVar2 + 0x22));
  }
  pppppiStack_4c = (int *****)(local_80 + 100);
  ppppiStack_50 = local_8;
  piStack_54 = (int *)0x64cfbe;
  (*(code *)(*local_8)[9])();
  piStack_54 = (int *)0x64cfc3;
  FUN_00407410();
  if ((unaff_EDI & 0x10) != 0) {
    piStack_54 = (int *)0x64cfd9;
    FUN_00634b50(piVar2,DAT_0064d0dc | *(byte *)((int)piVar2 + 0x22));
  }
  piStack_54 = (int *)(local_80 + 100);
  local_58 = local_8;
  local_5c = (int *)0x64cfe6;
  (*(code *)(*local_8)[9])();
  local_34 = (undefined1 *)0x64cfeb;
  FUN_00407410();
  if (((unaff_EDI & 0xc) == 0) || (local_9 == 0xe)) {
    local_34 = (undefined1 *)0x64d007;
    FUN_00634b50(piVar2,DAT_0064d0e0 | *(byte *)((int)piVar2 + 0x22));
  }
  local_34 = (undefined1 *)0x64d011;
  FUN_00634b64(piVar2,local_9);
  local_34 = (undefined1 *)0x64d01b;
  FUN_00634be8(piVar2,uVar9);
  local_34 = (undefined1 *)0x64d025;
  FUN_00634b84(piVar2,uVar8);
  if (*(char *)((int)piVar2 + 0x21) == '\x1d') {
    local_34 = (undefined1 *)0x64d039;
    iVar3 = FUN_00635b54(*(undefined4 *)(*(int *)(param_4 + -4) + 0x30));
    if (iVar3 == 0) {
      local_34 = (undefined1 *)0x64d04a;
      FUN_0063f4d0(*(undefined4 *)(param_4 + -4),1);
    }
  }
LAB_0064d04a:
  puVar5 = local_28;
  *in_FS_OFFSET = (uint)local_30;
  local_28 = &LAB_0064d0ac;
  local_2c = (undefined1 *)0x64d05f;
  FUN_0041b448(local_80,local_30,puVar5);
  local_2c = (undefined1 *)0x64d067;
  FUN_00407300(&local_70);
  local_2c = (undefined1 *)0x64d06f;
  FUN_0041b448(&local_6c);
  local_2c = (undefined1 *)0x64d077;
  FUN_00407300(&local_5c);
  local_2c = (undefined1 *)0x64d07f;
  FUN_0041b448(&local_58);
  local_2c = (undefined1 *)0x64d087;
  FUN_004059e8(&local_40);
  local_2c = (undefined1 *)0x64d094;
  FUN_00405a00(&local_24,2);
  local_2c = (undefined1 *)0x64d09c;
  FUN_004052dc(&local_10);
  local_2c = (undefined1 *)0x64d0a4;
  FUN_00407300(&local_8);
  return;
}

