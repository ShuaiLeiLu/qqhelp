// rea decompile_all
// name: FUN_005ad82c
// address: 0x5ad82c
// body: available
// range: 0x5ad82c-0x5ad967 inclusive
// range: 0x5ad993-0x5ad9a9 inclusive
// range: 0x5ad9d3-0x5adbe8 inclusive
// range: 0x5adc14-0x5adc1d inclusive
// range: 0x5adc3b-0x5adc63 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ad850 (push 0x5adc64 followed by fs-segment stack chaining); handler 0x5adc64 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ad8b3 (push 0x5adc1e followed by fs-segment stack chaining); handler 0x5adc1e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ad940 (push 0x5ad968 followed by fs-segment stack chaining); handler 0x5ad968 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5adb7c (push 0x5adbe9 followed by fs-segment stack chaining); handler 0x5adbe9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ad82c(int param_1,int *param_2)

{
  char cVar1;
  int *piVar2;
  undefined1 *puVar3;
  uint uVar4;
  int iVar5;
  int unaff_EBX;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  int iStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  int local_48;
  undefined4 *local_44;
  undefined1 *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 uStack_20;
  byte bVar6;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  uStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 8;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_005adc64;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  bVar6 = *(byte *)(param_1 + 0x92);
  local_2c = (undefined1 *)0x5ad876;
  local_c = param_2;
  local_8 = param_1;
  (**(code **)(**(int **)(param_1 + 0xa4) + 0x4c))
            (*(int **)(param_1 + 0xa4),*(undefined4 *)(param_1 + 0x88));
  local_2c = (undefined1 *)0x5ad88e;
  (**(code **)(**(int **)(local_8 + 0xa4) + 0x50))
            (*(int **)(local_8 + 0xa4),*(undefined2 *)(local_8 + 0x90));
  piVar2 = *(int **)(local_8 + 0xa4);
  *(byte *)((int)piVar2 + 0x107) = bVar6;
  local_2c = (undefined1 *)0x5ad8a8;
  (**(code **)(*piVar2 + 0x88))();
  local_30 = &LAB_005adc1e;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_38 = 0xff;
  local_3c = 0x5ad8ce;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406a34((int)register0x00000010 + -0x14,PTR_DAT_005952f4,1);
  local_38 = 0x5ad8e2;
  FUN_005acb14(local_8,*(undefined4 *)(local_8 + 0xa4));
  local_38 = 0;
  local_3c = 3;
  local_40 = (undefined1 *)((int)register0x00000010 + -0x14);
  local_44 = &local_10;
  local_48 = (int)register0x00000010 + -0x1c;
  puStack_4c = (undefined1 *)0x5ad908;
  FUN_00597b74(CONCAT31((int3)((uint)local_48 >> 8),bVar6 == 0),s_0_0_0_0_005adc88,&DAT_005adc7c);
  local_48 = 0x5ad91c;
  FUN_005ac34c(local_8,*(undefined4 *)(local_8 + 0xa4),unaff_EDI);
  local_48 = 0;
  puStack_4c = (undefined1 *)0x5ad935;
  (**(code **)(**(int **)(local_8 + 0xa4) + 0x84))(*(int **)(local_8 + 0xa4),unaff_EBX,local_10);
  puStack_50 = &LAB_005ad968;
  puStack_54 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_54;
  puStack_58 = (undefined1 *)0x0;
  iStack_5c = 0x5ad95e;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0xa4) + 0xb0))
            (*(int **)(local_8 + 0xa4),(int)register0x00000010 + -0x14,2);
  puVar3 = puStack_50;
  *in_FS_OFFSET = (int)puStack_58;
  switch(*(undefined1 *)(unaff_EBX + 1)) {
  case 0:
    break;
  case 1:
    puStack_50 = (undefined1 *)0x5ad9e0;
    FUN_004077e0(PTR_PTR_00786ac4,&local_24,puVar3);
    puStack_50 = (undefined1 *)0x5ad9ef;
    FUN_00594e4c(PTR_PTR_005a734c,1,local_24);
    puStack_50 = (undefined1 *)0x5ad9f4;
    FUN_00404c50();
    break;
  case 2:
    puStack_50 = (undefined1 *)0x5ada06;
    FUN_004077e0(PTR_PTR_007865ac,&local_28,puVar3);
    puStack_50 = (undefined1 *)0x5ada15;
    FUN_00594e4c(PTR_PTR_005a73b8,1,local_28);
    puStack_50 = (undefined1 *)0x5ada1a;
    FUN_00404c50();
    break;
  case 3:
    puStack_50 = (undefined1 *)0x5ada2c;
    FUN_004077e0(PTR_PTR_00786744,&local_2c,puVar3);
    puStack_50 = (undefined1 *)0x5ada3b;
    FUN_00594e4c(PTR_PTR_005a7428,1,local_2c);
    puStack_50 = (undefined1 *)0x5ada40;
    FUN_00404c50();
    break;
  case 4:
    puStack_50 = (undefined1 *)0x5ada52;
    FUN_004077e0(PTR_PTR_00787194,&local_30,puVar3);
    puStack_50 = (undefined1 *)0x5ada61;
    FUN_00594e4c(PTR_PTR_005a749c,1,local_30);
    puStack_50 = (undefined1 *)0x5ada66;
    FUN_00404c50();
    break;
  case 5:
    puStack_50 = (undefined1 *)0x5ada78;
    FUN_004077e0(PTR_PTR_00786b1c,&local_34,puVar3);
    puStack_50 = (undefined1 *)0x5ada87;
    FUN_00594e4c(PTR_PTR_005a7510,1,local_34);
    puStack_50 = (undefined1 *)0x5ada8c;
    FUN_00404c50();
    break;
  case 6:
    puStack_50 = (undefined1 *)0x5ada9e;
    FUN_004077e0(PTR_PTR_00786c70,&local_38,puVar3);
    puStack_50 = (undefined1 *)0x5adaad;
    FUN_00594e4c(PTR_PTR_005a7588,1,local_38);
    puStack_50 = (undefined1 *)0x5adab2;
    FUN_00404c50();
    break;
  case 7:
    puStack_50 = (undefined1 *)0x5adac1;
    FUN_004077e0(PTR_PTR_007868d4,&local_3c,puVar3);
    puStack_50 = (undefined1 *)0x5adad0;
    FUN_00594e4c(PTR_PTR_005a75f8,1,local_3c);
    puStack_50 = (undefined1 *)0x5adad5;
    FUN_00404c50();
    break;
  case 8:
    puStack_50 = (undefined1 *)0x5adae4;
    FUN_004077e0(PTR_PTR_00787578,&local_40,puVar3);
    puStack_50 = (undefined1 *)0x5adaf3;
    FUN_00594e4c(PTR_PTR_005a7664,1,local_40);
    puStack_50 = (undefined1 *)0x5adaf8;
    FUN_00404c50();
    break;
  default:
    puStack_50 = (undefined1 *)0x5adb07;
    FUN_004077e0(PTR_PTR_00787104,&local_44,puVar3);
    puStack_50 = (undefined1 *)0x5adb16;
    FUN_00594e4c(PTR_PTR_005a71ac,1,local_44);
    puStack_50 = (undefined1 *)0x5adb1b;
    FUN_00404c50();
  }
  puStack_50 = (undefined1 *)0x0;
  puStack_54 = (undefined1 *)0x5adb36;
  (**(code **)(**(int **)(local_8 + 0xa4) + 0xb0))
            (*(int **)(local_8 + 0xa4),(int)register0x00000010 + -0x14,2);
  cVar1 = *(char *)(unaff_EBX + 1);
  if (cVar1 == '\x01') {
    local_10 = 6;
    bVar6 = 0;
  }
  else if (cVar1 == '\x03') {
    local_10 = *(byte *)(unaff_EBX + 4) + 2;
  }
  else if (cVar1 == '\x04') {
    local_10 = 0x12;
    bVar6 = 1;
  }
  puStack_58 = &LAB_005adbe9;
  iStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0xa4) + 0xb0))
            (*(int **)(local_8 + 0xa4),(int)register0x00000010 + -0x14,local_10);
  uVar4 = (uint)bVar6;
  iVar5 = FUN_00404568(*(undefined4 *)(local_8 + 0xa4),PTR_PTR_005aec60);
  FUN_005a4e10(local_c,*(undefined4 *)(*(int *)(iVar5 + 0xd8) + 0x1c),
               CONCAT11(*(undefined1 *)(unaff_EBX + 4),*(undefined1 *)(unaff_EBX + 5)),uVar4);
  (**(code **)(*local_c + 0x28))();
  puVar3 = local_40;
  *in_FS_OFFSET = 0;
  *in_FS_OFFSET = (int)puStack_54;
  *in_FS_OFFSET = local_48;
  local_40 = &LAB_005adc6b;
  local_44 = (undefined4 *)0x5adc55;
  FUN_00405300(&local_48,0xc,puVar3);
  local_44 = (undefined4 *)0x5adc63;
  FUN_00406b60((int)register0x00000010 + -0x14,PTR_DAT_005952f4);
  return;
}

