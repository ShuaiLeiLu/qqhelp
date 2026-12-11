// rea decompile_all
// name: FUN_004da0d4
// address: 0x4da0d4
// body: available
// range: 0x4da0d4-0x4da54b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004da0d4(int param_1,HWND param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  HDC hdc;
  HDC hdcSrc;
  byte bVar8;
  int aiStackY_1820 [1482];
  undefined1 *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined1 *puVar13;
  int iVar14;
  int iVar15;
  DWORD rop;
  undefined1 local_c8 [16];
  undefined4 local_b8;
  undefined4 local_b4;
  undefined1 local_b0 [36];
  undefined1 local_8c [8];
  undefined4 local_84;
  undefined4 local_80;
  undefined1 local_5b;
  tagRECT local_54;
  undefined4 local_44;
  int local_40 [4];
  int local_30;
  undefined4 *local_24;
  undefined4 *local_20;
  int local_1c;
  int *local_18;
  int local_14;
  undefined1 local_10 [4];
  int local_c;
  HWND local_8;
  
  bVar8 = 0;
  local_8 = param_2;
  FUN_00407b80(param_3,param_4,local_10);
  local_44 = DAT_0078cb8c;
  local_40[(uint)bVar8 * -2] = (&DAT_0078cb90)[(uint)bVar8 * -2];
  local_40[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
       (&DAT_0078cb94)[(uint)bVar8 * -2 + (uint)bVar8 * -2];
  (local_40 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
       (&DAT_0078cb94 + (uint)bVar8 * -2 + (uint)bVar8 * -2)[(uint)bVar8 * -2 + 1];
  iVar2 = FUN_004d7ad8(param_1,0,0);
  local_40[0] = local_40[0] + iVar2;
  local_40[2] = local_40[2] - iVar2;
  iVar3 = FUN_004d7ad8(param_1,0,1);
  iVar2 = local_c - _DAT_0078cb9c;
  if (local_c - _DAT_0078cb9c < local_40[0]) {
    iVar2 = local_40[0];
  }
  if ((int)(local_40[2] - DAT_0078cb84) < iVar2) {
    iVar2 = local_40[2] - DAT_0078cb84;
  }
  GetWindowRect(local_8,&local_54);
  FUN_004d7cb0(*(undefined4 *)(param_1 + 0x20),local_8,local_40 + 3);
  FUN_00407c24(local_40 + 3,-local_54.left,-local_54.top);
  uVar4 = FUN_0055aa68(local_40 + 3,1);
  uVar5 = FUN_0055aa54(local_40 + 3,1);
  local_18 = (int *)FUN_00515d88(uVar5,uVar4);
  local_1c = *(int *)(*(int *)(param_1 + 0x20) + 0x58);
  FUN_00407c24(&local_44,-local_54.left,-local_54.top);
  local_5b = 0;
  FUN_0050c810(local_8c,local_8,0);
  if (*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) != 0) {
    cVar1 = FUN_00404544(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48),
                         PTR_PTR_0052e690);
    if (cVar1 != '\0') {
      if (*(int *)(*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) + 0x280) == 0) {
        FUN_00407b80(0,0,&local_b8);
        local_84 = local_b8;
        local_80 = local_b4;
      }
      else {
        iVar6 = FUN_0053092c(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) + 0x280));
        iVar14 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c));
        iVar6 = iVar6 + *(int *)(iVar14 + 0x7a94);
        iVar14 = FUN_00530968(*(undefined4 *)
                               (*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) + 0x280))
        ;
        iVar15 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c));
        FUN_00407b80(iVar14 + *(int *)(iVar15 + 0x7a90),iVar6,&local_b8);
        local_84 = local_b8;
        local_80 = local_b4;
      }
    }
  }
  FUN_0050c930(local_8c,local_b0);
  iVar2 = iVar2 - local_54.top;
  iVar6 = (int)DAT_0078cb84 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((DAT_0078cb84 & 1) != 0);
  }
  iVar6 = (iVar6 + iVar2) - local_30;
  local_20 = (undefined4 *)(local_1c + 0x797c);
  uVar4 = *(undefined4 *)(local_1c + 0x798c);
  uVar5 = *(undefined4 *)(local_1c + 0x7990);
  puVar13 = local_b0;
  uVar11 = 1;
  uVar10 = 0;
  puVar9 = local_c8;
  local_14 = iVar6;
  uVar7 = (**(code **)(*local_18 + 0x2c))();
  FUN_00407b64(0,0,uVar7,puVar9,iVar6);
  FUN_0050ed10(*local_20,local_20[1],local_20[3],local_1c,local_18,local_40 + 3,local_c8,uVar10,
               uVar11,puVar13,uVar5,uVar4);
  local_24 = (undefined4 *)(local_1c + 0x79ac);
  uVar4 = *(undefined4 *)(local_1c + 0x79bc);
  uVar5 = *(undefined4 *)(local_1c + 0x79c0);
  puVar13 = local_b0;
  uVar12 = 1;
  uVar11 = 0;
  uVar7 = (**(code **)(*local_18 + 0x20))();
  puVar9 = local_c8;
  uVar10 = (**(code **)(*local_18 + 0x2c))();
  FUN_00407b64(0,local_14,uVar10,puVar9,uVar7);
  puVar9 = local_c8;
  FUN_00407b80(local_40[3],local_30 + local_14,&local_b8,puVar9,uVar11,uVar12,puVar13,uVar5,uVar4);
  FUN_0050ed10(*local_24,local_24[1],local_24[3],local_1c,local_18,&local_b8,puVar9,uVar11,uVar12,
               puVar13,uVar5,uVar4);
  if (iVar3 != 0) {
    uVar4 = *(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c);
    uVar7 = 1;
    puVar13 = local_c8;
    iVar6 = iVar3;
    uVar5 = (**(code **)(*local_18 + 0x2c))();
    FUN_00407b64(0,0,uVar5,puVar13,iVar6);
    FUN_004d8100(local_c8,0,local_18,uVar7,uVar4);
    uVar4 = *(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c);
    uVar10 = 3;
    uVar5 = (**(code **)(*local_18 + 0x20))();
    puVar13 = local_c8;
    uVar7 = (**(code **)(*local_18 + 0x2c))();
    iVar6 = (**(code **)(*local_18 + 0x20))();
    FUN_00407b64(0,iVar6 - iVar3,uVar7,puVar13,uVar5);
    FUN_004d8100(local_c8,0,local_18,uVar10,uVar4);
  }
  uVar5 = 1;
  iVar6 = (DAT_0078cb84 + iVar2) - local_30;
  puVar13 = local_c8;
  iVar3 = local_1c;
  uVar4 = (**(code **)(*local_18 + 0x2c))();
  FUN_00407b64(0,iVar2 - local_30,uVar4,puVar13,iVar6);
  FUN_004d830c(local_c8,2,local_18,uVar5,iVar3);
  hdc = GetWindowDC(local_8);
  rop = 0xcc0020;
  iVar15 = 0;
  iVar14 = 0;
  FUN_0043b8dc(local_18);
  hdcSrc = (HDC)FUN_00436ed0();
  iVar3 = (**(code **)(*local_18 + 0x20))();
  iVar6 = (**(code **)(*local_18 + 0x2c))();
  BitBlt(hdc,local_40[3],local_30,iVar6,iVar3,hdcSrc,iVar14,iVar15,rop);
  ReleaseDC(local_8,hdc);
  FUN_00414340(&local_18);
  iVar3 = *(int *)(param_1 + 0x31) - *(int *)(param_1 + 0x2d);
  if (iVar3 < 1) {
    iVar2 = iVar2 - local_40[0];
  }
  else {
    iVar6 = FUN_0055aa68(&local_44,0);
    if (iVar6 - DAT_0078cb84 == iVar2 - local_40[0]) {
      iVar2 = (iVar3 - *(int *)(param_1 + 0x35)) + 2;
    }
    else {
      iVar6 = FUN_0055aa68(&local_44,0);
      iVar2 = MulDiv(iVar2 - local_40[0],(iVar3 - *(int *)(param_1 + 0x35)) + 2,iVar6 - DAT_0078cb84
                    );
    }
  }
  if (iVar2 != DAT_0077adb0) {
    *(int *)(param_1 + 0x3d) = iVar2;
    *(undefined1 *)(*(int *)(param_1 + 0x20) + 0x5c) = 1;
    FUN_004dacd0(local_8,DAT_0077add4,5,iVar2);
    *(undefined1 *)(*(int *)(param_1 + 0x20) + 0x5c) = 0;
  }
  DAT_0077adb0 = iVar2;
  return 0;
}

