// rea decompile_all
// name: FUN_00431400
// address: 0x431400
// body: available
// range: 0x431400-0x43147d inclusive
// range: 0x43149a-0x431714 inclusive
// range: 0x431776-0x43177f inclusive
// range: 0x4317a1-0x4317db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431430 (push 0x4317dc followed by fs-segment stack chaining); handler 0x4317dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4315f7 (push 0x431780 followed by fs-segment stack chaining); handler 0x431780 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x431667 (push 0x43176f followed by fs-segment stack chaining); handler 0x43176f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43169b (push 0x431715 followed by fs-segment stack chaining); handler 0x431715 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431400(undefined4 param_1,undefined2 *param_2)

{
  longlong lVar1;
  double dVar2;
  undefined1 *puVar3;
  char cVar4;
  ushort uVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_17c;
  undefined1 *puStack_178;
  undefined1 *puStack_174;
  undefined4 uStack_170;
  undefined1 *puStack_16c;
  undefined1 *puStack_168;
  undefined4 uStack_164;
  undefined1 *puStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined1 *puStack_154;
  undefined1 *puStack_150;
  undefined1 local_140 [256];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  int *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 *local_14;
  undefined4 local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_150 = local_140 + 0x13c;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_20 = (int *)0x0;
  puStack_154 = &LAB_004317dc;
  uStack_158 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_158;
  uStack_15c._0_2_ = 0x143a;
  uStack_15c._2_2_ = 0x43;
  local_8 = param_1;
  cVar4 = FUN_00421e54(param_2);
  if (cVar4 != '\0') {
    uStack_15c._0_2_ = 0x1450;
    uStack_15c._2_2_ = 0x43;
    FUN_0041259c(PTR_DAT_00425da8,1,PTR_PTR_00786e4c);
    uStack_15c._0_2_ = 0x1455;
    uStack_15c._2_2_ = 0x43;
    FUN_00404c50();
  }
  uStack_15c._0_2_ = 0x145c;
  uStack_15c._2_2_ = 0x43;
  uVar5 = FUN_00421980(param_2);
  uVar6 = (uint)(uVar5 & 0xfff);
  if (uVar6 < 8) {
    if (uVar6 == 7) {
      uStack_15c._0_2_ = 0x158f;
      uStack_15c._2_2_ = 0x43;
      FUN_0041dad4(param_2);
      dVar2 = (double)in_ST0;
      puStack_160 = SUB84(dVar2,0);
      uStack_15c._0_2_ = (undefined2)((ulonglong)dVar2 >> 0x20);
      uStack_15c._2_2_ = (undefined2)((ulonglong)dVar2 >> 0x30);
      uStack_164 = 0x43159e;
      FUN_00430000(local_8);
      goto LAB_004317a1;
    }
    switch(uVar6) {
    case 0:
      uStack_15c._0_2_ = 0x14d9;
      uStack_15c._2_2_ = 0x43;
      FUN_00431a48(local_8,0xd);
      break;
    case 1:
      uStack_15c._0_2_ = 0x14e8;
      uStack_15c._2_2_ = 0x43;
      FUN_00431a48(local_8,0);
      break;
    case 2:
    case 3:
switchD_00431477_caseD_2:
      uStack_15c._0_2_ = 0x1528;
      uStack_15c._2_2_ = 0x43;
      uVar7 = FUN_0041c184(param_2);
      uStack_15c._0_2_ = 0x1532;
      uStack_15c._2_2_ = 0x43;
      FUN_004300e8(local_8,uVar7);
      break;
    case 4:
      uStack_15c._0_2_ = 0x153e;
      uStack_15c._2_2_ = 0x43;
      FUN_0041dad4(param_2);
      uStack_15c = (undefined1 *)(float)in_ST0;
      puStack_160 = (undefined1 *)0x43154d;
      FUN_0042ffb8(local_8);
      break;
    case 5:
      uStack_15c._0_2_ = 0x1559;
      uStack_15c._2_2_ = 0x43;
      FUN_0041dad4(param_2);
      uStack_164 = SUB104(in_ST0,0);
      puStack_160 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
      uStack_15c._0_2_ = (undefined2)((unkuint10)in_ST0 >> 0x40);
      puStack_168 = (undefined1 *)0x431568;
      FUN_0042ff94(local_8);
      break;
    case 6:
      uStack_15c._0_2_ = 0x1574;
      uStack_15c._2_2_ = 0x43;
      FUN_0041e430(param_2);
      lVar1 = (longlong)ROUND(in_ST0);
      puStack_160 = (undefined1 *)lVar1;
      uStack_15c._0_2_ = (undefined2)((ulonglong)lVar1 >> 0x20);
      uStack_15c._2_2_ = (undefined2)((ulonglong)lVar1 >> 0x30);
      uStack_164 = 0x431583;
      FUN_0042ffdc(local_8);
      break;
    default:
      goto switchD_00431477_default;
    }
  }
  else {
    if (uVar6 < 0x10) {
      if (uVar6 == 8) {
        uStack_15c._0_2_ = 0x14f7;
        uStack_15c._2_2_ = 0x43;
        FUN_0041f204(&local_30,param_2);
        uStack_15c._0_2_ = 0x1502;
        uStack_15c._2_2_ = 0x43;
        FUN_00431994(local_8,local_30);
        goto LAB_004317a1;
      }
      if (uVar6 == 0xb) {
        uStack_15c._0_2_ = 0x15aa;
        uStack_15c._2_2_ = 0x43;
        cVar4 = FUN_0041d58c(param_2);
        if (cVar4 == '\0') {
          uStack_15c._0_2_ = 0x15c7;
          uStack_15c._2_2_ = 0x43;
          FUN_00431a48(local_8,8);
        }
        else {
          uStack_15c._0_2_ = 0x15b8;
          uStack_15c._2_2_ = 0x43;
          FUN_00431a48(local_8,9);
        }
        goto LAB_004317a1;
      }
    }
    else {
      if (uVar6 - 0x10 < 3) goto switchD_00431477_caseD_2;
      if (uVar6 - 0x13 < 2) {
        uStack_15c._0_2_ = 0x15d3;
        uStack_15c._2_2_ = 0x43;
        puStack_160 = (undefined1 *)FUN_0041cc48(param_2);
        uStack_15c._0_2_ = (undefined2)extraout_EDX;
        uStack_15c._2_2_ = (undefined2)((uint)extraout_EDX >> 0x10);
        uStack_164 = 0x4315e7;
        local_2c = puStack_160;
        FUN_0043015c(local_8);
        goto LAB_004317a1;
      }
      if (uVar6 == 0x100) {
        uStack_15c._0_2_ = 0x1511;
        uStack_15c._2_2_ = 0x43;
        FUN_0041eae4(&local_34,param_2);
        uStack_15c._0_2_ = 0x151c;
        uStack_15c._2_2_ = 0x43;
        FUN_00431940(local_8,local_34);
        goto LAB_004317a1;
      }
    }
switchD_00431477_default:
    puStack_160 = &LAB_00431780;
    uStack_164 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_164;
    puStack_168 = (undefined1 *)0x431605;
    uStack_15c = local_140 + 0x13c;
    cVar4 = FUN_0042368c(*param_2,&local_c);
    if (cVar4 != '\0') {
      puStack_168 = (undefined1 *)0x431611;
      puStack_168 = (undefined1 *)FUN_00407300(&local_20);
      puStack_16c = (undefined1 *)0x43161c;
      FUN_0041f7d0(&local_38,param_2);
      puVar3 = puStack_168;
      puStack_168 = (undefined1 *)0x43162a;
      cVar4 = FUN_00414350(local_38,&DAT_004317ec,puVar3);
      if (cVar4 != '\0') {
        local_14 = (undefined4 *)0x0;
        puStack_168 = (undefined1 *)0x431659;
        local_10 = FUN_0040437c(PTR_PTR_00426a34,1);
        puStack_16c = &LAB_0043176f;
        uStack_170 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_170;
        puStack_174 = (undefined1 *)0x431676;
        puStack_168 = local_140 + 0x13c;
        local_14 = (undefined4 *)FUN_0040437c(PTR_PTR_00426a34,1);
        puStack_174 = (undefined1 *)0x400;
        puStack_178 = (undefined1 *)0x43168d;
        local_18 = FUN_0042c764(PTR_PTR_00426e9c,1,local_10);
        puStack_178 = &LAB_00431715;
        uStack_17c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_17c;
        puStack_174 = local_140 + 0x13c;
        (**(code **)(*local_20 + 0x10))(local_20,param_2,local_14);
        local_1c = (**(code **)*local_14)();
        FUN_004042fc(*local_c,local_140);
        FUN_00405540(&local_40,local_140);
        FUN_00431940(local_18,local_40);
        FUN_0042f7d8(local_18,&local_1c,4);
        FUN_0042f7d8(local_18,local_14[1],local_1c);
        puVar3 = puStack_174;
        *in_FS_OFFSET = uStack_17c;
        puStack_174 = &LAB_0043171c;
        puStack_178 = (undefined1 *)0x431714;
        FUN_004043ac(local_18,uStack_17c,puVar3);
        return;
      }
    }
    puStack_168 = (undefined1 *)0x431638;
    FUN_0041eae4(&local_3c,param_2);
    puStack_168 = (undefined1 *)0x431643;
    FUN_00431940(local_8,local_3c);
    *in_FS_OFFSET = uStack_164;
  }
LAB_004317a1:
  puVar3 = puStack_150;
  *in_FS_OFFSET = uStack_158;
  puStack_150 = &LAB_004317e3;
  puStack_154 = (undefined1 *)0x4317bb;
  FUN_00405300(&local_40,2,puVar3);
  puStack_154 = (undefined1 *)0x4317c3;
  FUN_00407300(&local_38);
  puStack_154 = (undefined1 *)0x4317cb;
  FUN_004052dc(&local_34);
  puStack_154 = (undefined1 *)0x4317d3;
  FUN_004059e8(&local_30);
  puStack_154 = (undefined1 *)0x4317db;
  FUN_00407300(&local_20);
  return;
}

