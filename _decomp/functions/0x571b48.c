// rea decompile_all
// name: FUN_00571b48
// address: 0x571b48
// body: available
// range: 0x571b48-0x571c33 inclusive
// range: 0x571c5c-0x571fcd inclusive
// range: 0x571fd5-0x571fdd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x571b91 (push 0x571fce followed by fs-segment stack chaining); handler 0x571fce lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00571b48(undefined4 param_1,int *param_2,undefined1 param_3,byte param_4,undefined4 param_5
                 ,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined4 uVar12;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined1 local_30 [16];
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_20 = *param_2;
  local_1c = param_2[1];
  local_18 = param_2[2];
  local_14 = param_2[3];
  puStack_40 = (undefined1 *)0x571b6a;
  local_9 = param_3;
  local_8 = param_1;
  iVar1 = FUN_004358a0(param_6);
  puStack_40 = (undefined1 *)0x571b74;
  iVar2 = FUN_004358a0(param_5);
  puStack_40 = (undefined1 *)0x571b83;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_44 = &LAB_00571fce;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  uVar8 = local_18 - local_20 >> 0x1f;
  uVar8 = (local_18 - local_20 ^ uVar8) - uVar8;
  uVar9 = local_14 - local_1c >> 0x1f;
  uVar9 = (local_14 - local_1c ^ uVar9) - uVar9;
  if ((uVar8 == 0) || (uVar9 == 0)) {
    puStack_40 = local_30 + 0x2c;
    FUN_00404cfc();
    return;
  }
  puStack_40 = local_30 + 0x2c;
  (**(code **)(*local_10 + 0x40))(local_10,uVar8);
  (**(code **)(*local_10 + 0x34))(local_10,uVar9);
  iVar3 = FUN_0043b8dc(local_10);
  FUN_00436358(*(undefined4 *)(iVar3 + 0x10),1);
  iVar3 = FUN_0043b8dc(local_10);
  FUN_00436328(*(undefined4 *)(iVar3 + 0x10),5);
  iVar3 = FUN_0043b8dc(local_10);
  FUN_0043630c(*(undefined4 *)(iVar3 + 0x10),4);
  iVar3 = FUN_0043b8dc(local_10);
  FUN_00436648(*(undefined4 *)(iVar3 + 0x14),0);
  switch(local_9) {
  case 0:
    if (iVar1 == iVar2) {
      iVar2 = FUN_0043b8dc(local_10);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),iVar1);
      uVar7 = FUN_0043b8dc(local_10);
      FUN_00436a80(uVar7,0,0,uVar9,uVar8);
    }
    else {
      uVar4 = (uint)param_4;
      FUN_0043b8dc(local_10);
      uVar7 = FUN_00436ed0();
      FUN_005724f4(uVar7,uVar8,uVar9,uVar4,iVar2,iVar1);
    }
    break;
  case 1:
    if (iVar1 == iVar2) {
      iVar2 = FUN_0043b8dc(local_10);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),iVar1);
      uVar7 = FUN_0043b8dc(local_10);
      FUN_00436a80(uVar7,0,0,uVar9,uVar8);
    }
    else {
      uVar4 = (uint)param_4;
      FUN_0043b8dc(local_10);
      uVar7 = FUN_00436ed0();
      FUN_005724f4(uVar7,-uVar8,uVar9,uVar4,iVar2,iVar1);
    }
    break;
  case 2:
    uVar5 = (uint)param_4;
    uVar4 = uVar9;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_00572010(uVar7,0,0xffffffff,uVar5,iVar2,iVar1,uVar4);
    uVar12 = 8;
    uVar10 = 0xcc0020;
    uVar4 = uVar9;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_005719ec(uVar7,0,0,uVar10,uVar9,uVar12,uVar4,uVar8);
    break;
  case 3:
    uVar5 = (uint)param_4;
    uVar4 = uVar9;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    iVar3 = (int)uVar9 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar9 & 1) != 0);
    }
    FUN_00572010(uVar7,0,iVar3,uVar5,iVar2,iVar1,uVar4);
    uVar12 = 8;
    uVar10 = 0xcc0020;
    uVar4 = uVar9;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_005719ec(uVar7,0,0,uVar10,uVar9,uVar12,uVar4,uVar8);
    break;
  case 4:
    iVar3 = FUN_0043b8dc(local_10);
    FUN_0043652c(*(undefined4 *)(iVar3 + 0x14),iVar1);
    FUN_0042742c(0,0,uVar8,local_30,uVar9);
    puVar11 = local_30;
    uVar7 = FUN_0043b8dc(local_10);
    FUN_00436904(uVar7,puVar11);
    uVar4 = uVar8 >> 2;
    uVar10 = 0;
    uVar5 = (uint)param_4;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_0057228c(uVar7,uVar8,uVar9,uVar5,iVar2,iVar1,uVar10,uVar4);
    uVar10 = 0xcc0020;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_00571ab4(uVar7,0,0,uVar10,uVar9,uVar8);
    break;
  case 5:
    uVar5 = (uint)param_4;
    uVar4 = uVar8;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_00572010(uVar7,0xffffffff,0,uVar5,iVar2,iVar1,uVar4);
    uVar12 = 8;
    uVar10 = 0xcc0020;
    uVar4 = uVar8;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_005719ec(uVar7,0,0,uVar10,uVar12,uVar8,uVar9,uVar4);
    break;
  case 6:
    uVar5 = (uint)param_4;
    uVar4 = uVar8;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    iVar3 = (int)uVar8 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar8 & 1) != 0);
    }
    FUN_00572010(uVar7,iVar3,0,uVar5,iVar2,iVar1,uVar4);
    uVar12 = 8;
    uVar10 = 0xcc0020;
    uVar4 = uVar8;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_005719ec(uVar7,0,0,uVar10,uVar12,uVar8,uVar9,uVar4);
    break;
  case 7:
    uVar10 = 0;
    uVar4 = uVar9 >> 2;
    uVar5 = (uint)param_4;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_0057228c(uVar7,uVar8,uVar9,uVar5,iVar2,iVar1,uVar4,uVar10);
    uVar10 = 0xcc0020;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_00571ab4(uVar7,0,0,uVar10,uVar9,uVar8);
    break;
  case 8:
    iVar3 = FUN_0043b8dc(local_10);
    FUN_0043652c(*(undefined4 *)(iVar3 + 0x14),iVar1);
    FUN_0042742c(0,0,uVar8,local_30,uVar9);
    puVar11 = local_30;
    uVar7 = FUN_0043b8dc(local_10);
    FUN_00436904(uVar7,puVar11);
    uVar12 = 0;
    uVar10 = 0;
    uVar4 = (uint)param_4;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_0057228c(uVar7,uVar8,uVar9,uVar4,iVar2,iVar1,uVar10,uVar12);
    uVar10 = 0xcc0020;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_00571ab4(uVar7,0,0,uVar10,uVar9,uVar8);
    break;
  case 9:
    uVar4 = uVar8 >> 2;
    uVar5 = uVar9 >> 2;
    uVar6 = (uint)param_4;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_0057228c(uVar7,uVar8,uVar9,uVar6,iVar2,iVar1,uVar5,uVar4);
    uVar10 = 0xcc0020;
    FUN_0043b8dc(local_10);
    uVar7 = FUN_00436ed0();
    FUN_00571ab4(uVar7,0,0,uVar10,uVar9,uVar8);
  }
  FUN_00436824(local_8,local_20,local_1c,local_10);
  puVar11 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = (undefined1 *)0x571fd5;
  puStack_44 = (undefined1 *)0x571fcd;
  FUN_004043ac(local_10,uStack_48,puVar11);
  return;
}

