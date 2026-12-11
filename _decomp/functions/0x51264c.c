// rea decompile_all
// name: FUN_0051264c
// address: 0x51264c
// body: available
// range: 0x51264c-0x5128fa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051264c(undefined4 param_1,int *param_2,int param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  int iVar9;
  int iVar10;
  HDC pHVar11;
  undefined4 uVar12;
  int iVar13;
  int y;
  undefined4 uVar14;
  undefined4 *puVar15;
  DWORD DVar16;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  int local_20;
  double local_1c;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  local_38 = *param_2;
  local_34 = param_2[1];
  local_30 = param_2[2];
  local_2c = param_2[3];
  local_8 = param_1;
  local_c = (int *)FUN_00515d88(local_30 - local_38,local_2c - local_34);
  uVar2 = (**(code **)(*local_c + 0x20))();
  uVar3 = (**(code **)(*local_c + 0x2c))();
  local_10 = (int *)FUN_00515d88(uVar3,uVar2);
  uVar4 = (**(code **)(*local_10 + 0x20))();
  iVar5 = (int)uVar4 >> 1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
  }
  uVar4 = (**(code **)(*local_10 + 0x2c))();
  iVar6 = (int)uVar4 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar4 & 1) != 0);
  }
  uVar2 = FUN_0055a948(iVar6,iVar5);
  iVar5 = FUN_0055a948(uVar2,param_5);
  uVar4 = (**(code **)(*local_10 + 0x20))();
  iVar6 = (int)uVar4 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar4 & 1) != 0);
  }
  uVar4 = (**(code **)(*local_10 + 0x2c))();
  iVar7 = (int)uVar4 >> 1;
  if (iVar7 < 0) {
    iVar7 = iVar7 + (uint)((uVar4 & 1) != 0);
  }
  uVar2 = FUN_0055a948(iVar7,iVar6);
  uVar2 = FUN_0055a948(uVar2,param_4);
  local_20 = (param_3 * 0xff) / 100;
  DVar16 = 0xcc0020;
  iVar6 = local_38;
  iVar7 = local_34;
  FUN_0043b8dc(local_8,(param_3 * 0xff) % 100);
  pHVar8 = (HDC)FUN_00436ed0();
  iVar9 = (**(code **)(*local_c + 0x20))();
  iVar10 = (**(code **)(*local_c + 0x2c))();
  y = 0;
  iVar13 = 0;
  FUN_0043b8dc(local_c);
  pHVar11 = (HDC)FUN_00436ed0();
  BitBlt(pHVar11,iVar13,y,iVar10,iVar9,pHVar8,iVar6,iVar7,DVar16);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_00436328(*(undefined4 *)(iVar6 + 0x10),5);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_00436648(*(undefined4 *)(iVar6 + 0x14),0);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_0043652c(*(undefined4 *)(iVar6 + 0x14),0xffffff);
  local_1c = (double)(0xff - local_20) / (double)(iVar5 + 1);
  local_24 = 0xffffff;
  if (-1 < iVar5) {
    local_28 = iVar5 + 1;
    iVar6 = 0;
    do {
      iVar7 = FUN_0043b8dc(local_10);
      FUN_0043652c(*(undefined4 *)(iVar7 + 0x14),local_24);
      iVar7 = (**(code **)(*local_10 + 0x2c))();
      iVar7 = iVar7 - iVar6;
      iVar9 = (**(code **)(*local_10 + 0x20))();
      iVar9 = iVar9 - iVar6;
      uVar3 = uVar2;
      uVar14 = uVar2;
      uVar12 = FUN_0043b8dc(local_10);
      FUN_00436ae4(uVar12,iVar6,iVar6,uVar3,uVar14,iVar9,iVar7);
      cVar1 = FUN_00403500();
      uVar3 = local_24;
      cVar1 = cVar1 + (char)local_20;
      local_24._3_1_ = SUB41(uVar3,3);
      local_24._0_3_ = CONCAT12(cVar1,CONCAT11(cVar1,cVar1));
      iVar6 = iVar6 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  iVar6 = (**(code **)(*local_10 + 0x20))();
  iVar6 = iVar6 - iVar5;
  puVar15 = &local_48;
  iVar7 = (**(code **)(*local_10 + 0x2c))();
  FUN_00407b64(iVar5,iVar5,iVar7 - iVar5,puVar15,iVar6);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_00436328(*(undefined4 *)(iVar6 + 0x10),5);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_00436648(*(undefined4 *)(iVar6 + 0x14),0);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_0043652c(*(undefined4 *)(iVar6 + 0x14),local_24);
  iVar6 = iVar5;
  uVar2 = FUN_0043b8dc(local_10);
  FUN_00436ae4(uVar2,local_48,local_44,iVar5,iVar6,local_3c,local_40);
  FUN_00512c40(local_c,local_10,param_6);
  DVar16 = 0xcc0020;
  iVar13 = 0;
  iVar10 = 0;
  FUN_0043b8dc(local_c);
  pHVar8 = (HDC)FUN_00436ed0();
  iVar7 = (**(code **)(*local_c + 0x20))();
  iVar9 = (**(code **)(*local_c + 0x2c))();
  iVar5 = local_38;
  iVar6 = local_34;
  FUN_0043b8dc(local_8);
  pHVar11 = (HDC)FUN_00436ed0();
  BitBlt(pHVar11,iVar5,iVar6,iVar9,iVar7,pHVar8,iVar10,iVar13,DVar16);
  FUN_00414340(&local_c);
  FUN_00414340(&local_10);
  return;
}

