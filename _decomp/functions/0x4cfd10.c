// rea decompile_all
// name: FUN_004cfd10
// address: 0x4cfd10
// body: available
// range: 0x4cfd10-0x4d01ef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004cfd10(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  HRGN pHVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 in_stack_ffffff54;
  int *piVar11;
  char *pcVar12;
  int iVar13;
  undefined1 *puVar14;
  int iVar15;
  undefined4 uVar16;
  char local_90;
  undefined1 auStack_8e [2];
  int local_8c;
  int local_88;
  int local_84;
  undefined1 local_68 [40];
  undefined1 auStack_40 [8];
  char local_38 [8];
  undefined1 local_30 [8];
  undefined1 local_28 [8];
  undefined1 local_20 [16];
  
  local_90 = '\x01';
  FUN_0050c97c(local_68,param_1[0xc],0);
  if (local_38[0] == '\x03') {
    iVar2 = param_1[0x8d];
    *(undefined1 *)(iVar2 + 0x28) = 1;
    local_90 = '\0';
    goto LAB_004d01e2;
  }
  FUN_0050c930(local_68,&local_8c);
  FUN_0056cbe8(param_1[0x8d]);
  iVar2 = FUN_0056d940(param_1[0x8d]);
  iVar3 = FUN_004cec2c(param_1);
  if ((iVar3 == 3) &&
     (*(int *)(*(int *)(iVar2 + 0x7894) + 8 + *(int *)(param_1[0x8d] + 0x34) * 300) < 4)) {
    iVar3 = 1;
  }
  else {
    uVar6 = FUN_004cec2c(param_1);
    iVar3 = FUN_0043da8c(uVar6,*(int *)(*(int *)(iVar2 + 0x7894) + 8 +
                                       *(int *)(param_1[0x8d] + 0x34) * 300) + -1);
  }
  FUN_00407b64(0,0,param_1[0x12]);
  FUN_00407b80(param_1[0x10],param_1[0x11],local_20);
  FUN_0050df8c(param_1[0x8d],&local_8c,iVar3,iVar3 == 2,iVar3 == 2);
  cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(param_1[0x8d] + 0x30));
  if (cVar1 != '\0') {
    if ((((*(char *)((int)param_1 + 0x23a) == '\0') ||
         (*(int *)(*(int *)(iVar2 + 0x788c) + 0x34 + *(int *)(param_1[0x8d] + 0x30) * 0x38) != 2))
        || ((*(byte *)(param_1 + 7) & 0x10) != 0)) ||
       ((*PTR_PTR_007867a0 != '\0' || (param_1[0x96] != 0)))) {
      if ((*(char *)((int)param_1 + 0x273) != '\0') &&
         ((iVar3 != 0 ||
          ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1[0x8d] + 0x30) * 0x38) & 2
           ) != 2)))) {
        local_88 = local_88 + param_1[0x10];
        local_84 = local_84 + param_1[0x11];
        uVar6 = (**(code **)(**(int **)(param_1[0x8d] + 0x4c) + 0x20))();
        puVar14 = local_30;
        piVar11 = *(int **)(param_1[0x8d] + 0x4c);
        uVar8 = 0x4cff96;
        uVar7 = (**(code **)(*piVar11 + 0x2c))();
        FUN_00407b64(0,0,uVar7,in_stack_ffffff54,uVar8);
        FUN_00523da0(piVar11,local_38,auStack_8e + -6,puVar14,uVar6);
        local_90 = '\x01' - (char)param_1[0x10];
        local_8c = local_8c - param_1[0x11];
      }
    }
    else {
      if ((HGDIOBJ)0x1 < (HGDIOBJ)param_1[0xa7]) {
        DeleteObject((HGDIOBJ)param_1[0xa7]);
      }
      pHVar4 = CreateRectRgn(0,0,param_1[0x12],param_1[0x13]);
      param_1[0xa7] = (int)pHVar4;
      if ((*(char *)((int)param_1 + 0x273) != '\0') &&
         ((iVar3 != 0 ||
          ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1[0x8d] + 0x30) * 0x38) & 2
           ) != 2)))) {
        FUN_004c302c(*(undefined4 *)(param_1[0x8d] + 0x4c),param_1[0xa7],
                     CONCAT31((int3)((uint)*(undefined4 *)(iVar2 + 0x788c) >> 8),1));
      }
    }
  }
  FUN_0056cb40(*(undefined4 *)(param_1[0x8d] + 0x4c),param_1[0x8d],1);
  uVar5 = (uint)*(byte *)((int)param_1 + 0x272);
  iVar15 = param_1[0x8a];
  iVar13 = param_1[0x89];
  piVar11 = param_1 + 0xa8;
  iVar9 = (int)param_1 + 0x2a9;
  uVar6 = FUN_0045c4bc(param_1,0);
  uVar7 = FUN_004cf100(param_1);
  uVar8 = FUN_004cf148(param_1);
  FUN_00407b80(uVar8,uVar7,local_28,uVar6,iVar9,piVar11,iVar13,iVar15,uVar5);
  (**(code **)(*param_1 + 0x44))(param_1,local_38);
  FUN_004d03f4(param_1,local_20);
  FUN_00516cec(local_38,local_28,local_20,uVar6,iVar9,piVar11,iVar13,iVar15,uVar5);
  if ((char)param_1[0x9c] != '\0') {
    FUN_004cedcc(param_1,0);
  }
  FUN_004d1db0(param_1,0);
  if (*(char *)((int)param_1 + 0x273) == '\0') {
    cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(param_1[0x8d] + 0x30));
    if ((cVar1 != '\0') &&
       ((iVar3 != 0 ||
        ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1[0x8d] + 0x30) * 0x38) & 2)
         != 2)))) {
      iVar9 = param_1[0x8d];
      if ((*(int *)(*(int *)(iVar2 + 0x788c) + 0x34 + *(int *)(iVar9 + 0x30) * 0x38) == 2) &&
         ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
        FUN_004c302c(*(undefined4 *)(iVar9 + 0x4c),param_1[0xa7],1,iVar3);
      }
      else {
        uVar16 = 1;
        uVar7 = (**(code **)(**(int **)(param_1[0x8d] + 0x4c) + 0x20))();
        pcVar12 = local_38;
        uVar10 = 0x4d0146;
        uVar8 = (**(code **)(**(int **)(param_1[0x8d] + 0x4c) + 0x2c))();
        FUN_00407b64(0,0,uVar8,uVar6,uVar10);
        FUN_00523da0(*(undefined4 *)(iVar9 + 0x4c),auStack_40,auStack_8e + -0xe,pcVar12,uVar7,uVar16
                    );
      }
    }
  }
  cVar1 = (**(code **)(*param_1 + 0x50))();
  if (cVar1 == '\0') {
LAB_004d0184:
    FUN_00407b80(param_1[0x10],param_1[0x11],local_20);
    FUN_00523ca8(*(undefined4 *)(param_1[0x8d] + 0x4c),(char)param_1[0x90],param_1[0xc]);
  }
  else {
    iVar2 = (**(code **)(*param_1 + 0x3c))();
    if (iVar2 != 0) {
      iVar2 = (**(code **)(*param_1 + 0x3c))();
      if (*(char *)(iVar2 + 0x6a) == '\0') goto LAB_004d0184;
    }
  }
  if (*(short *)((int)param_1 + 0x27a) != 0) {
    (*(code *)param_1[0x9e])(param_1[0x9f],param_1,*(undefined4 *)(param_1[0x8d] + 0x4c));
  }
  iVar2 = param_1[0x8d];
  *(undefined1 *)(iVar2 + 0x80) = 0;
LAB_004d01e2:
  return CONCAT31((int3)((uint)iVar2 >> 8),local_90);
}

