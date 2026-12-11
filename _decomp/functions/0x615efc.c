// rea decompile_all
// name: FUN_00615efc
// address: 0x615efc
// body: available
// range: 0x615efc-0x61626f inclusive
// range: 0x6162b5-0x6162ca inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x615f17 (push 0x6162cb followed by fs-segment stack chaining); handler 0x6162cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x615f34 (push 0x61629e followed by fs-segment stack chaining); handler 0x61629e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61600d (push 0x61628d followed by fs-segment stack chaining); handler 0x61628d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6160c2 (push 0x616270 followed by fs-segment stack chaining); handler 0x616270 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00615efc(int param_1)

{
  longlong lVar1;
  char cVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  HBITMAP pHVar8;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar9;
  UINT nPlanes;
  UINT nBitCount;
  byte *lpBits;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 uStack_80;
  uint uStack_7c;
  uint uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined1 local_48 [16];
  uint local_38;
  byte local_31;
  int local_2c;
  byte *local_28;
  byte *local_24;
  byte *local_20;
  char local_1b;
  char local_1a;
  char local_19;
  char *local_18;
  undefined4 local_14;
  undefined4 *local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_5c = local_48 + 0x44;
  local_4c = 0;
  puStack_60 = &LAB_006162cb;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puStack_68 = (undefined1 *)0x615f26;
  local_8 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_6c = &LAB_0061629e;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  uStack_74 = 0x615f43;
  puStack_68 = local_48 + 0x44;
  uVar4 = FUN_006158e0(param_1,3);
  uStack_74 = 0x615f52;
  uVar5 = FUN_006158e0(param_1,4);
  if (500000 < (uVar4 & 0xffff) * (uVar5 & 0xffff)) {
    uStack_74 = 0x615f6a;
    FUN_0060f090(local_8,1);
  }
  uStack_74 = 0x615f71;
  cVar2 = FUN_00615698(param_1);
  if (cVar2 != '\0') {
    uStack_74 = 0x615f81;
    uVar3 = FUN_006158e0(param_1,3);
    uStack_74 = 0x615f8c;
    (**(code **)(*local_8 + 0x40))(local_8,uVar3);
    uStack_74 = 0x615f98;
    uVar3 = FUN_006158e0(param_1,4);
    uStack_74 = 0x615fa3;
    (**(code **)(*local_8 + 0x34))(local_8,uVar3);
    uStack_74 = 0x615faa;
    FUN_006156d4(param_1);
    uStack_74 = 0x615faf;
    uVar6 = FUN_0043b09c();
    uStack_74 = 0x615fb9;
    (**(code **)(*local_8 + 0x38))(local_8,uVar6);
    puVar9 = puStack_5c;
    *in_FS_OFFSET = uStack_70;
    *in_FS_OFFSET = uStack_64;
    puStack_5c = &LAB_006162d2;
    puStack_60 = (undefined1 *)0x6162ca;
    FUN_004052dc(&local_4c,uStack_64,puVar9);
    return;
  }
  uStack_74 = 3;
  uStack_78 = 0x615fd4;
  uStack_78 = FUN_006158e0(param_1,3);
  uStack_78 = uStack_78 & 0xffff;
  uStack_7c = 0x615fe4;
  uStack_7c = FUN_006158e0(param_1,4);
  uStack_7c = uStack_7c & 0xffff;
  uStack_80 = 0x615fef;
  uStack_80 = FUN_006156d4(param_1);
  puStack_84 = (undefined1 *)0x615fff;
  local_10 = (undefined4 *)FUN_0060f280(PTR_PTR_0060f14c,1,local_8);
  puStack_88 = &LAB_0061628d;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  if ((*(char *)(param_1 + 0x10) == '\0') || (*(char *)(param_1 + 0x34) == '\0')) {
    local_1a = '\0';
  }
  else {
    local_1a = '\x01';
  }
  local_1b = '\0';
  *(undefined1 *)(param_1 + 0x10) = 0;
  local_19 = '\0';
  puStack_84 = local_48 + 0x44;
  if ((*(int *)(param_1 + 0xc) == 0) && (puStack_84 = local_48 + 0x44, local_1a != '\0')) {
    local_1a = '\x01';
    puStack_90 = (undefined1 *)0x616049;
    puStack_84 = local_48 + 0x44;
    local_19 = FUN_00618b34(*(undefined4 *)(param_1 + 0x38));
  }
  if (local_1a == '\0') {
    local_20 = (byte *)0x0;
    local_2c = 0;
  }
  else {
    puStack_90 = (undefined1 *)0x61605e;
    uVar4 = FUN_006158e0(param_1,3);
    local_2c = ((uVar4 & 0xffff) + 0xf >> 4) * 2;
    puStack_90 = (undefined1 *)0x616078;
    uVar4 = FUN_006158e0(param_1,4);
    lVar1 = (longlong)(int)(uVar4 & 0xffff) * (longlong)local_2c;
    puStack_90 = (undefined1 *)0x616083;
    local_20 = (byte *)FUN_00402ee0((int)lVar1,(int)((ulonglong)lVar1 >> 0x20));
    puStack_90 = (undefined1 *)0x616092;
    uVar4 = FUN_006158e0(param_1,4);
    puStack_90 = (undefined1 *)0x6160a3;
    FUN_00403aac(local_20,(uVar4 & 0xffff) * local_2c,0);
    local_1a = local_20 != (byte *)0x0;
  }
  puStack_94 = &LAB_00616270;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  local_c = 0;
  local_18 = *(char **)(param_1 + 0x18);
  local_28 = local_20;
  puStack_90 = local_48 + 0x44;
  while( true ) {
    uVar4 = FUN_006158e0(param_1,4);
    if ((int)(uVar4 & 0xffff) <= (int)local_c) break;
    local_14 = (**(code **)*local_10)(local_10,local_c);
    if ((local_c & 0x1f) == 0) {
      uVar4 = FUN_006158e0(param_1,4);
      iVar7 = MulDiv(local_c,100,uVar4 & 0xffff);
      uVar6 = 0;
      FUN_0042742c(0,0,0,local_48,0);
      puVar9 = local_48;
      FUN_004077e0(&PTR_DAT_0060ec00,&local_4c);
      FUN_004045b4(*(undefined4 *)(param_1 + 4),param_1,1,local_4c,puVar9,uVar6,iVar7);
    }
    uVar3 = FUN_006158e0(param_1,3);
    FUN_00403188(local_18,local_14,uVar3);
    local_c = local_c + 1;
    if (local_1a == '\0') {
      uVar4 = FUN_006158e0(param_1,3);
      local_18 = local_18 + (uVar4 & 0xffff);
    }
    else {
      uVar5 = 0x80;
      local_24 = local_28;
      local_31 = 0;
      uVar4 = FUN_006158e0(param_1,3);
      if (-1 < (int)((uVar4 & 0xffff) - 1)) {
        local_38 = uVar4 & 0xffff;
        do {
          if (*local_18 == local_19) {
            local_31 = local_31 | (byte)uVar5;
          }
          uVar5 = uVar5 >> 1;
          if ((char)uVar5 == '\0') {
            uVar5 = 0x80;
            if ((local_1b == '\0') && (local_31 == 0)) {
              local_1b = '\0';
            }
            else {
              local_1b = '\x01';
            }
            *local_24 = local_31;
            local_24 = local_24 + 1;
            local_31 = 0;
          }
          local_18 = local_18 + 1;
          local_38 = local_38 - 1;
        } while (local_38 != 0);
      }
      if (local_31 != 0) {
        local_1b = '\x01';
        *local_24 = local_31;
      }
      local_28 = local_28 + local_2c;
    }
  }
  if ((local_1a != '\0') && (local_1b != '\0')) {
    nBitCount = 1;
    nPlanes = 1;
    lpBits = local_20;
    uVar4 = FUN_006158e0(param_1,4);
    uVar4 = uVar4 & 0xffff;
    uVar5 = FUN_006158e0(param_1,3);
    pHVar8 = CreateBitmap(uVar5 & 0xffff,uVar4,nPlanes,nBitCount,lpBits);
    *(HBITMAP *)(param_1 + 0xc) = pHVar8;
  }
  puVar9 = puStack_90;
  *in_FS_OFFSET = uStack_98;
  puStack_90 = &LAB_00616277;
  if (local_20 != (byte *)0x0) {
    puStack_94 = (undefined1 *)0x61626f;
    FUN_00402f10(local_20,uStack_98,puVar9);
  }
  return;
}

