// rea decompile_all
// name: FUN_00480680
// address: 0x480680
// body: available
// range: 0x480680-0x4808e1 inclusive
// range: 0x4808f4-0x48097b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4806a9 (push 0x48097c followed by fs-segment stack chaining); handler 0x48097c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4806e6 (push 0x4808e2 followed by fs-segment stack chaining); handler 0x4808e2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00480680(undefined4 param_1)

{
  undefined4 **ppuVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  ushort extraout_var;
  ushort extraout_var_00;
  ushort uVar9;
  ushort extraout_var_01;
  ushort extraout_var_02;
  ushort uVar10;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar11;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 local_50;
  undefined4 **local_4c;
  undefined4 **local_48;
  undefined4 **local_44;
  undefined4 **local_40;
  undefined4 local_3c;
  undefined4 ****local_38;
  undefined4 **local_34;
  undefined1 *local_30;
  undefined8 local_2c;
  undefined1 *puStack_24;
  undefined4 **local_20;
  double dVar12;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar8 = 9;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_20 = (undefined4 **)0x48069e;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_24 = &LAB_0048097c;
  local_2c._4_4_ = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_2c + 4;
  local_2c._0_4_ = 0x4806b7;
  local_20 = (undefined4 **)((int)register0x00000010 + -4);
  FUN_0040ca88(local_8,&local_30);
  local_2c._0_4_ = 0x4806c2;
  FUN_00405374(&local_8,local_30);
  local_2c._0_4_ = 0x4806ca;
  iVar8 = FUN_0040559c(local_8);
  if (iVar8 == 0) goto LAB_0048094c;
  local_2c = (double)CONCAT44(local_2c._4_4_,(int)register0x00000010 + -4);
  local_30 = &LAB_004808e2;
  local_34 = (undefined4 **)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined4 ****)&local_34;
  local_3c = 0x4806ff;
  FUN_004057fc(local_8,1,3);
  local_38 = (undefined4 ****)0x480707;
  cVar2 = FUN_00480208(local_34);
  if (cVar2 != '\0') {
    local_38 = &local_38;
    local_3c = 0x48071e;
    FUN_004800fc(&local_8,&DAT_00480998,1);
    local_38 = (undefined4 ****)0x480729;
    FUN_0040cb28(local_8,&local_3c);
    local_38 = (undefined4 ****)0x480734;
    FUN_00405374(&local_8,local_3c);
  }
  local_38 = (undefined4 ****)0x480741;
  iVar8 = FUN_004058e0(&DAT_004809a4,local_8);
  if (iVar8 < 2) {
LAB_00480773:
    local_38 = (undefined4 ****)0x480780;
    FUN_00405374(&local_c,&DAT_00480998);
  }
  else {
    local_38 = (undefined4 ****)0x480751;
    iVar8 = FUN_004058e0(&DAT_004809a4,local_8);
    local_38 = (undefined4 ****)0x480760;
    iVar4 = FUN_004058e0(&DAT_00480998,local_8);
    if (iVar4 <= iVar8) goto LAB_00480773;
    local_38 = (undefined4 ****)0x480771;
    FUN_00405374(&local_c,&DAT_004809a4);
  }
  local_38 = (undefined4 ****)&local_40;
  local_3c = 0x480791;
  FUN_004800fc(&local_8,local_c,0);
  local_38 = (undefined4 ****)0x480799;
  cVar2 = FUN_004802f4(local_40);
  if (cVar2 == '\0') {
    local_3c = 0x4807b3;
    local_38 = (undefined4 ****)((int)register0x00000010 + -4);
    FUN_00480444();
    local_3c = 0x4807ba;
    local_38 = (undefined4 ****)((int)register0x00000010 + -4);
    FUN_004804c8();
  }
  else {
    local_3c = 0x4807a3;
    local_38 = (undefined4 ****)((int)register0x00000010 + -4);
    FUN_004804c8();
    local_3c = 0x4807aa;
    local_38 = (undefined4 ****)((int)register0x00000010 + -4);
    FUN_00480444();
  }
  local_38 = (undefined4 ****)&local_20;
  local_3c = 0x4807ce;
  FUN_004800fc(&local_8,&DAT_00480998,1);
  local_38 = (undefined4 ****)0x4807db;
  uVar3 = FUN_0040d250(local_20,0x76c);
  uVar9 = extraout_var;
  uVar10 = extraout_var_01;
  if (uVar3 == 0x76c) {
    local_38 = (undefined4 ****)0x4807f1;
    uVar3 = FUN_0040d250(local_8,0x76c);
    local_38 = (undefined4 ****)0x4807fe;
    FUN_00405374(&local_8,local_20);
    uVar9 = extraout_var_00;
    uVar10 = extraout_var_02;
  }
  if (uVar3 < 0x50) {
    uVar3 = uVar3 + 2000;
  }
  else if (uVar3 < 100) {
    uVar3 = uVar3 + 0x76c;
  }
  local_38 = (undefined4 ****)0x480825;
  FUN_0040fd98(uVar3,(uint)uVar10 << 0x10,(uint)uVar9 << 0x10);
  dVar12 = (double)in_ST0;
  local_38 = (undefined4 ****)0x480836;
  iVar8 = FUN_004058e0(&DAT_004809b0,local_8);
  fVar11 = in_ST1;
  if (0 < iVar8) {
    local_38 = (undefined4 ****)&local_20;
    local_3c = 0x480851;
    FUN_004800fc(&local_8,&DAT_00480998,1);
    local_38 = (undefined4 ****)&local_44;
    local_3c = 0x480864;
    FUN_004800fc(&local_20,&DAT_004809b0,1);
    local_38 = (undefined4 ****)0x48086e;
    uVar5 = FUN_0040d250(local_44,0);
    local_38 = (undefined4 ****)&local_48;
    local_3c = 0x480883;
    FUN_004800fc(&local_20,&DAT_004809b0,1);
    local_38 = (undefined4 ****)0x48088d;
    uVar6 = FUN_0040d250(local_48,0);
    local_38 = (undefined4 ****)&local_4c;
    local_3c = 0x4808a2;
    FUN_004800fc(&local_20,&DAT_00480998,1);
    local_38 = (undefined4 ****)0x4808ac;
    uVar7 = FUN_0040d250(local_4c,0);
    local_38 = (undefined4 ****)0x0;
    local_3c = 0x4808bb;
    fVar11 = in_ST2;
    FUN_0040fbf0(uVar5,uVar6,uVar7);
    dVar12 = (double)(in_ST1 + (float10)dVar12);
  }
  local_38 = (undefined4 ****)0x4808cd;
  FUN_0040cb28(local_8,&local_50);
  local_38 = (undefined4 ****)0x4808d8;
  FUN_00405374(&local_8,local_50);
  uVar5 = (undefined4)local_2c;
  *in_FS_OFFSET = local_34;
  local_2c._0_4_ = 0x4808fc;
  iVar8 = FUN_0040559c(local_8,local_34,uVar5);
  if (iVar8 < 5) {
    local_2c = 0.0;
  }
  else {
    local_2c = (double)CONCAT44(local_2c._4_4_,0x480913);
    FUN_0048054c(local_8);
    local_2c = (double)fVar11;
  }
  if ((double)_DAT_004809b4 <= local_2c) {
    dVar12 = dVar12 - local_2c;
  }
  else {
    dVar12 = ABS(local_2c) + dVar12;
  }
  local_30 = SUB84(dVar12,0);
  local_34 = (undefined4 **)0x480948;
  local_2c._0_4_ = (int)((ulonglong)dVar12 >> 0x20);
  FUN_004800e0();
LAB_0048094c:
  ppuVar1 = local_20;
  *in_FS_OFFSET = local_2c._4_4_;
  local_20 = (undefined4 **)&LAB_00480983;
  puStack_24 = (undefined1 *)0x480966;
  FUN_00405300(&local_50,9,ppuVar1);
  puStack_24 = (undefined1 *)0x48096e;
  FUN_004052dc(&local_20);
  puStack_24 = (undefined1 *)0x48097b;
  FUN_00405300(&local_c,2);
  return;
}

