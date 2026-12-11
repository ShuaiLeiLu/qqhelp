// rea decompile_all
// name: FUN_0052861c
// address: 0x52861c
// body: available
// range: 0x52861c-0x5289ff inclusive
// range: 0x528a07-0x528b89 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x528917 (push 0x528a00 followed by fs-segment stack chaining); handler 0x528a00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0052861c(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  short sVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined3 uVar7;
  int *piVar8;
  int *piVar9;
  undefined4 *in_FS_OFFSET;
  byte bVar10;
  int aiStackY_17f8 [1511];
  undefined1 *puVar11;
  undefined4 uVar12;
  undefined1 *puVar13;
  undefined4 uVar14;
  int iStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 local_34 [8];
  undefined1 local_2c [16];
  undefined4 local_1c;
  int local_18 [3];
  int *local_c;
  undefined4 *local_8;
  
  bVar10 = 0;
  *(undefined1 *)(param_4 + -1) = 0;
  local_8 = param_1;
  if ((((*(int *)(param_4 + -8) + *(int *)(param_4 + -0xc) == 100) &&
       (*(int *)(param_4 + -0xc) - 1U < 99)) &&
      (*(short *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + 0x22 +
                 *(int *)(param_4 + -0x14) * 0x38) == 0)) &&
     (*(int *)(*(int *)(param_4 + -0x18) + 9) < 2)) {
    puStack_44 = (undefined1 *)0x52869a;
    cVar2 = FUN_005606c0(*(undefined4 *)(param_4 + -0x10),*(undefined4 *)(param_4 + -0x14));
    if (cVar2 != '\0') {
      iVar3 = *(int *)(param_4 + -0x14);
      puStack_44 = *(undefined1 **)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + iVar3 * 0x38);
      if (puStack_44 == (undefined1 *)0x0) {
        puStack_44 = *(undefined1 **)(*(int *)(param_4 + -0x10) + 0x7a80);
        puStack_48 = (undefined1 *)
                     (*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + 0xc + iVar3 * 0x38);
        iVar3 = *(int *)(param_4 + -8) * 0xff;
        iStack_4c = iVar3 / 100;
        iVar3 = FUN_004034f4(param_4,iVar3 % 100);
        iVar3 = FUN_004b6854(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x18),iVar3 * 0xff)
        ;
        return iVar3;
      }
      puStack_48 = (undefined1 *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + 0xc + iVar3 * 0x38)
      ;
      iVar3 = *(int *)(param_4 + -8) * 0xff;
      iStack_4c = iVar3 / 100;
      iVar3 = FUN_004034f4(param_4,iVar3 % 100);
      iVar3 = FUN_004b6854(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x18),iVar3 * 0xff);
      return iVar3;
    }
  }
  piVar8 = (int *)(param_4 + -0x24 + (uint)bVar10 * -8);
  local_1c = *(undefined4 *)(param_4 + -0x28);
  piVar9 = piVar8 + (uint)bVar10 * -2 + 1;
  local_18[(uint)bVar10 * -2] = *piVar8;
  local_18[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1] = *piVar9;
  (local_18 + (uint)bVar10 * -2 + (uint)bVar10 * -2 + 1)[(uint)bVar10 * -2 + 1] =
       piVar9[(uint)bVar10 * -2 + 1];
  if (0 < *(int *)(param_4 + -8)) {
    if (-1 < *(int *)(param_4 + -0x14)) {
      puStack_44 = (undefined1 *)0x5287d6;
      iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + -0x10) + 0x788c));
      if (*(int *)(param_4 + -0x14) < iVar3) {
        iVar3 = *(int *)(param_4 + -0x14);
        if ((char)*(undefined2 *)
                   (*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + 0x1e + iVar3 * 0x38) == '\0') {
          iVar3 = *(int *)(param_4 + -0x14);
          puStack_44 = (undefined1 *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + iVar3 * 0x38);
          sVar1 = *(short *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + 0x22 + iVar3 * 0x38);
          puStack_48 = (undefined1 *)
                       CONCAT31((int3)(char)((ushort)sVar1 >> 8),PTR_DAT_00786700[sVar1]);
          iStack_4c = 0x52888f;
          uVar4 = FUN_0043b8dc(*local_8);
          iStack_4c = 0x5288a9;
          FUN_00516320(uVar4,&local_1c,
                       *(undefined4 *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + iVar3 * 0x38))
          ;
        }
        else {
          puStack_44 = (undefined1 *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + iVar3 * 0x38);
          sVar1 = *(short *)(*(int *)(*(int *)(param_4 + -0x10) + 0x788c) + 0x22 + iVar3 * 0x38);
          puStack_48 = (undefined1 *)
                       CONCAT31((int3)(char)((ushort)sVar1 >> 8),PTR_DAT_00786700[sVar1]);
          iStack_4c = 0x528848;
          FUN_00516968(*local_8,&local_1c,PTR_DAT_00786d20);
        }
        *(undefined1 *)(param_4 + -1) = 1;
      }
    }
    if (local_18[1] != -1) {
      puStack_44 = (undefined1 *)0xff;
      puStack_48 = (undefined1 *)0x5288ce;
      FUN_005239c8(*local_8,&local_1c,*(undefined4 *)(param_4 + -0x30));
    }
  }
  if (0 < *(int *)(param_4 + -0xc)) {
    if (*(char *)(param_4 + -1) != '\0') {
      puStack_44 = (undefined1 *)0x5288f5;
      puStack_44 = (undefined1 *)FUN_0055aa68(param_4 + -0x28,1);
      puStack_48 = (undefined1 *)0x528903;
      uVar4 = FUN_0055aa54(param_4 + -0x28,1);
      puVar11 = puStack_44;
      puStack_44 = (undefined1 *)0x528909;
      local_c = (int *)FUN_00515d88(uVar4,puVar11);
      puStack_48 = &LAB_00528a00;
      iStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &iStack_4c;
      puStack_44 = (undefined1 *)(local_18 + 5);
      iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -0x34));
      if (iVar3 < 1) {
        FUN_005239c8(local_c,param_4 + -0x28,*(undefined4 *)(param_4 + -0x30),0xff);
      }
      else {
        uVar14 = 0;
        uVar12 = 0;
        uVar4 = (**(code **)(*local_c + 0x20))();
        puVar11 = local_2c;
        uVar5 = (**(code **)(*local_c + 0x2c))();
        FUN_00407b64(0,0,uVar5,puVar11,uVar4);
        FUN_004b6004(local_c,local_2c,*(undefined4 *)(param_4 + -0x18),uVar12,uVar14);
      }
      uVar4 = (**(code **)(*local_c + 0x20))();
      puVar11 = local_2c;
      uVar5 = (**(code **)(*local_c + 0x2c))();
      FUN_00407b64(0,0,uVar5,puVar11,uVar4);
      puVar11 = local_2c;
      FUN_00407b80(*(undefined4 *)(param_4 + -0x28),*(undefined4 *)(param_4 + -0x24),local_34,
                   puVar11);
      puVar13 = local_34;
      uVar4 = FUN_0043da8c((*(int *)(param_4 + -8) * 0xff) / 100,0xff,100,puVar13);
      uVar4 = FUN_0043db50(uVar4,0);
      FUN_00512efc(*local_8,local_c,uVar4,puVar13,puVar11);
      puVar11 = puStack_44;
      *in_FS_OFFSET = iStack_4c;
      puStack_44 = (undefined1 *)0x528a52;
      puStack_48 = (undefined1 *)0x5289ff;
      iVar3 = FUN_00414340(&local_c,iStack_4c,puVar11);
      return iVar3;
    }
    puStack_44 = (undefined1 *)0x528a12;
    iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -0x34));
    if (iVar3 < 1) {
      puStack_44 = (undefined1 *)0xff;
      puStack_48 = (undefined1 *)0x528a4d;
      iVar3 = FUN_005239c8(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x30));
      return iVar3;
    }
    puStack_44 = (undefined1 *)0x0;
    puStack_48 = (undefined1 *)0x0;
    iStack_4c = 0x528a30;
    FUN_004b6004(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x18));
  }
  iVar3 = *(int *)(param_4 + -0xc) + *(int *)(param_4 + -8);
  if (iVar3 == 0) {
    puStack_44 = (undefined1 *)0x528aa4;
    uVar4 = FUN_00522d20(*local_8,local_1c,local_18[0]);
    *(undefined4 *)(param_4 + -0x38) = uVar4;
    if (*(int *)(param_4 + -0x38) == 0) {
      puStack_44 = (undefined1 *)(((100 - *(int *)(param_4 + -0x2c)) * 0xff) / 100);
      puStack_48 = (undefined1 *)0x528b83;
      iVar6 = FUN_005239c8(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x30));
    }
    else if (*(int *)(param_4 + -0x2c) == 0) {
      puStack_44 = (undefined1 *)0xff;
      puStack_48 = (undefined1 *)0x528ae4;
      iVar6 = FUN_005239c8(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x30));
    }
    else {
      uVar7 = (undefined3)((uint)param_4 >> 8);
      if (*(int *)(param_4 + -0x2c) == 100) {
        puStack_44 = (undefined1 *)CONCAT31(uVar7,*(undefined1 *)(param_4 + -0x35));
        puStack_48 = (undefined1 *)0x528b06;
        iVar6 = FUN_005239c8(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x30));
      }
      else {
        puStack_44 = (undefined1 *)CONCAT31(uVar7,'d' - *(char *)(param_4 + -0x2c));
        puStack_48 = (undefined1 *)0x528b39;
        puStack_48 = (undefined1 *)
                     FUN_0043db50(*(undefined1 *)(param_4 + -0x35),
                                  ((100 - *(int *)(param_4 + -0x2c)) * 0xff) / 100);
        iStack_4c = 0x528b50;
        iVar6 = FUN_00523a8c(*local_8,param_4 + -0x28,*(undefined4 *)(param_4 + -0x30));
      }
    }
  }
  else {
    iVar6 = iVar3 + -100;
    if (iVar3 - 1U < 99) {
      puStack_44 = *(undefined1 **)(param_4 + -0x30);
      puStack_48 = (undefined1 *)0x528a8f;
      iVar6 = FUN_00523824(*local_8,param_4 + -0x28,
                           *(char *)(param_4 + -0xc) + *(char *)(param_4 + -8));
    }
  }
  return iVar6;
}

