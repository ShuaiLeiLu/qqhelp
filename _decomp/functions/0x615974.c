// rea decompile_all
// name: FUN_00615974
// address: 0x615974
// body: available
// range: 0x615974-0x615e6d inclusive
// range: 0x615ed5-0x615eea inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61598f (push 0x615eeb followed by fs-segment stack chaining); handler 0x615eeb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6159ac (push 0x615ebe followed by fs-segment stack chaining); handler 0x615ebe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x615a58 (push 0x615ead followed by fs-segment stack chaining); handler 0x615ead lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x615c2e (push 0x615e6e followed by fs-segment stack chaining); handler 0x615e6e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00615974(int param_1)

{
  longlong lVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  HBITMAP pHVar11;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar12;
  UINT nPlanes;
  undefined4 uVar13;
  UINT nBitCount;
  byte *lpBits;
  undefined1 *puVar14;
  undefined1 auStack_96 [14];
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_58;
  undefined1 local_54 [18];
  byte local_42;
  byte local_41;
  uint local_40;
  int local_3c;
  byte *local_38;
  byte *local_34;
  byte *local_30;
  char local_2c;
  char local_2b;
  char local_2a;
  byte local_29;
  int local_28;
  undefined2 local_23;
  byte local_21;
  uint local_20;
  undefined1 *local_1c;
  byte *local_18;
  undefined4 *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_68 = local_54 + 0x50;
  puVar14 = local_54 + 0x50;
  local_58 = 0;
  puStack_6c = &LAB_00615eeb;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  puStack_74 = (undefined1 *)0x61599e;
  local_8 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_78 = &LAB_00615ebe;
  uStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_7c;
  puStack_80 = (undefined1 *)0x6159bb;
  puStack_74 = local_54 + 0x50;
  uVar6 = FUN_006158e0(param_1,3);
  puStack_80 = (undefined1 *)0x6159ca;
  uVar7 = FUN_006158e0(param_1,4);
  if (500000 < (uVar6 & 0xffff) * (uVar7 & 0xffff)) {
    puStack_80 = (undefined1 *)0x6159e2;
    FUN_0060f090(local_8,1);
  }
  puStack_80 = (undefined1 *)0x6159e9;
  cVar2 = FUN_00615698(param_1);
  if (cVar2 != '\0') {
    puStack_80 = (undefined1 *)0x6159f9;
    uVar5 = FUN_006158e0(param_1,3);
    puStack_80 = (undefined1 *)0x615a04;
    (**(code **)(*local_8 + 0x40))(local_8,uVar5);
    puStack_80 = (undefined1 *)0x615a10;
    uVar5 = FUN_006158e0(param_1,4);
    puStack_80 = (undefined1 *)0x615a1b;
    (**(code **)(*local_8 + 0x34))(local_8,uVar5);
    puStack_80 = (undefined1 *)0x615a22;
    FUN_006156d4(param_1);
    puStack_80 = (undefined1 *)0x615a27;
    uVar8 = FUN_0043b09c();
    puStack_80 = (undefined1 *)0x615a31;
    (**(code **)(*local_8 + 0x38))(local_8,uVar8);
    puVar14 = puStack_68;
    *in_FS_OFFSET = uStack_7c;
    *in_FS_OFFSET = uStack_70;
    puStack_68 = &LAB_00615ef2;
    puStack_6c = (undefined1 *)0x615eea;
    FUN_004052dc(&local_58,uStack_70,puVar14);
    return;
  }
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = (undefined4 *)0x0;
  puStack_84 = &LAB_00615ead;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_80 = local_54 + 0x50;
  uVar8 = FUN_006156d4(param_1);
  local_c = FUN_0060fb04(PTR_PTR_0060f87c,1,uVar8);
  uVar5 = FUN_006158e0(param_1,3);
  local_10 = (int *)FUN_006100e0(PTR_PTR_0060fd38,1,uVar5);
  FUN_006158e0(param_1,3);
  FUN_006158e0(param_1,4);
  FUN_006156d4(param_1);
  local_14 = (undefined4 *)FUN_0060f280(PTR_PTR_0060f14c,1,local_8);
  iVar9 = FUN_0061647c(param_1);
  local_28 = *(int *)(iVar9 + 4);
  if ((*(char *)(param_1 + 0x10) == '\0') || (*(char *)(param_1 + 0x34) == '\0')) {
    local_2a = '\0';
  }
  else {
    local_2a = '\x01';
  }
  local_2b = '\0';
  *(undefined1 *)(param_1 + 0x10) = 0;
  local_29 = 0;
  local_2c = '\0';
  if ((*(int *)(param_1 + 0xc) == 0) && (local_2a != '\0')) {
    local_2a = '\x01';
    local_29 = FUN_00618b34(*(undefined4 *)(param_1 + 0x38));
    uVar5 = *(undefined2 *)(local_28 + (uint)local_29 * 3);
    local_21 = *(byte *)(local_28 + 2 + (uint)local_29 * 3);
    local_23._1_1_ = (byte)((ushort)uVar5 >> 8);
    uVar6 = (uint)local_23._1_1_;
    local_23 = uVar5;
    iVar9 = MulDiv(6,uVar6,0x33);
    bVar3 = local_21 / 0x33;
    iVar10 = MulDiv(0x24,(uint)(byte)local_23,0x33);
    local_2c = (char)iVar9 + bVar3 + (char)iVar10 + '\x01';
  }
  local_34 = (byte *)0x0;
  local_41 = 0;
  if (local_2a == '\0') {
    local_30 = (byte *)0x0;
    local_3c = 0;
    local_40 = 0;
    local_42 = 0;
  }
  else {
    uVar6 = FUN_006158e0(param_1,3);
    local_3c = ((uVar6 & 0xffff) + 0xf >> 4) * 2;
    uVar6 = FUN_006158e0(param_1,3);
    local_40 = (uVar6 & 0xffff) + 7 >> 3;
    bVar3 = FUN_006158e0(param_1,3);
    local_42 = '\x01' << (8 - (bVar3 & 7) & 7);
    uVar6 = FUN_006158e0(param_1,4);
    lVar1 = (longlong)(int)(uVar6 & 0xffff) * (longlong)local_3c;
    local_30 = (byte *)FUN_00402ee0((int)lVar1,(int)((ulonglong)lVar1 >> 0x20));
    uVar6 = FUN_006158e0(param_1,4);
    FUN_00403aac(local_30,(uVar6 & 0xffff) * local_3c,0);
  }
  uVar8 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_96 + -0xe;
  local_20 = 0;
  local_38 = local_30;
  local_18 = *(byte **)(param_1 + 0x18);
  while( true ) {
    uVar6 = FUN_006158e0(param_1,4);
    if ((int)(uVar6 & 0xffff) <= (int)local_20) break;
    if ((local_20 & 0x1f) == 0) {
      uVar6 = FUN_006158e0(param_1,4);
      iVar9 = MulDiv(local_20,100,uVar6 & 0xffff);
      uVar13 = 0;
      FUN_0042742c(0,0,0,local_54,0);
      puVar12 = local_54;
      FUN_004077e0(&PTR_DAT_0060ec00,&local_58);
      FUN_004045b4(*(undefined4 *)(param_1 + 4),param_1,1,local_58,puVar12,uVar13,iVar9);
    }
    local_1c = (undefined1 *)(**(code **)*local_14)(local_14,local_20);
    uVar13 = extraout_ECX;
    if (local_2a != '\0') {
      uVar5 = FUN_006158e0(param_1,3);
      FUN_00403aac(local_1c,uVar5,local_2c);
      uVar13 = extraout_ECX_00;
      if (local_10[1] == 1) {
        local_34 = local_38;
        local_41 = 0x80;
      }
      else {
        local_34 = local_38 + (local_40 - 1);
        local_41 = local_42;
      }
    }
    local_1c = (undefined1 *)((int)local_1c + local_10[2]);
    while ((local_10[2] < local_10[4] && (-1 < local_10[2]))) {
      iVar9 = (uint)*local_18 * 3;
      uVar5 = *(undefined2 *)(local_28 + iVar9);
      local_21 = *(byte *)(local_28 + 2 + iVar9);
      local_23 = uVar5;
      if ((local_2a == '\0') || (*local_18 != local_29)) {
        local_23._1_1_ = (byte)((ushort)uVar5 >> 8);
        uVar13 = CONCAT31((int3)(CONCAT22((short)((uint)uVar13 >> 0x10),uVar5) >> 8),local_23._1_1_)
        ;
        local_23._0_1_ = (byte)uVar5;
        uVar4 = (byte)local_23;
        uVar4 = (**(code **)(*local_10 + 4))
                          (local_10,uVar4,uVar13,&local_21,(int)&local_23 + 1,&local_23,
                           CONCAT31((int3)((uint)iVar9 >> 8),local_21));
        *local_1c = uVar4;
        uVar13 = extraout_ECX_02;
      }
      else {
        *local_34 = *local_34 | local_41;
        local_2b = '\x01';
        FUN_006100d8(local_10);
        uVar13 = extraout_ECX_01;
      }
      if (local_2a != '\0') {
        if (local_10[1] == 1) {
          local_41 = local_41 >> 1;
          if (local_41 == 0) {
            local_41 = 0x80;
            local_34 = local_34 + 1;
          }
        }
        else {
          local_41 = local_41 << 1;
          if (local_41 == 0) {
            local_41 = 1;
            local_34 = local_34 + -1;
          }
        }
      }
      local_18 = local_18 + local_10[1];
      local_1c = local_1c + local_10[1];
    }
    if (local_2a != '\0') {
      local_38 = local_38 + local_3c;
    }
    local_20 = local_20 + 1;
    uVar6 = FUN_006158e0(param_1,3);
    local_18 = local_18 + ((uVar6 & 0xffff) - local_10[1]);
    (**(code **)(*local_10 + 8))();
  }
  if ((local_2a != '\0') && (local_2b != '\0')) {
    nBitCount = 1;
    nPlanes = 1;
    lpBits = local_30;
    uVar6 = FUN_006158e0(param_1,4);
    uVar6 = uVar6 & 0xffff;
    uVar7 = FUN_006158e0(param_1,3);
    pHVar11 = CreateBitmap(uVar7 & 0xffff,uVar6,nPlanes,nBitCount,lpBits);
    *(HBITMAP *)(param_1 + 0xc) = pHVar11;
  }
  *in_FS_OFFSET = uVar8;
  if (local_30 != (byte *)0x0) {
    FUN_00402f10(local_30,uVar8,puVar14);
  }
  return;
}

