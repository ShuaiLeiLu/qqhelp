// rea decompile_all
// name: FUN_0054e800
// address: 0x54e800
// body: available
// range: 0x54e800-0x54ef16 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0054e800(int *param_1,HDC param_2,undefined1 param_3)

{
  char cVar1;
  undefined1 uVar2;
  HDC hdc;
  int iVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  HDC apHStackY_185c [1514];
  char in_stack_ffffff54;
  undefined4 *puVar7;
  undefined4 uVar8;
  int iVar9;
  HDC in_stack_ffffff60;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  DWORD DVar13;
  tagRECT local_90;
  tagRECT local_80;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  int local_64;
  char local_40;
  undefined1 local_3f;
  LONG local_38;
  undefined4 auStack_34 [3];
  undefined1 auStack_28 [24];
  
  bVar6 = 0;
  if (*(char *)((int)param_1 + 0x1a6) == '\0') {
    return;
  }
  if (param_1[0x8a] == 0) {
    return;
  }
  local_90.left = (LONG)param_2;
  local_90.top._0_1_ = param_3;
  cVar1 = FUN_0056e41c(param_1[0x8a],0);
  if (cVar1 == '\0') {
    return;
  }
  if ((HDC)local_90.left == (HDC)0x0) {
    hdc = (HDC)FUN_00436ed0(param_1[0x82]);
  }
  else {
    hdc = (HDC)local_90.left;
  }
  cVar1 = FUN_0056b7b0(param_1[0x8a]);
  if ((((cVar1 != '\0') && (*(char *)(param_1[0x8a] + 0xd) == '\0')) ||
      (cVar1 = FUN_00404544(param_1,DAT_007750d8), cVar1 != '\0')) || (*PTR_PTR_007867a0 != '\0')) {
    iVar3 = GetClipBox(hdc,&local_80);
    if (iVar3 == 0) {
      return;
    }
    cVar1 = FUN_0056b834(param_1[0x8a],0);
    if (cVar1 == '\0') {
      iVar3 = param_1[0x8a];
      if ((*(char *)(iVar3 + 0x40) == '\0') && (*(char *)(iVar3 + 0x80) == '\0')) {
        local_90.top._1_1_ = '\0';
      }
      else {
        local_90.top._1_1_ = '\x01';
      }
      cVar1 = FUN_0056e030(iVar3);
      if (cVar1 == '\0') {
        *(undefined1 *)(param_1[0x8a] + 0x40) = 0;
      }
      else {
        iVar3 = FUN_0055aa54(&local_80,1);
        if ((iVar3 == param_1[0x12]) && (iVar3 = FUN_0055aa68(&local_80,1), iVar3 == param_1[0x13]))
        {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
        *(undefined1 *)(param_1[0x8a] + 0x40) = uVar2;
      }
      if ((local_90.top._1_1_ != '\0') && (cVar1 = (**(code **)(*param_1 + 0xd0))(), cVar1 == '\0'))
      {
        return;
      }
      FUN_00407b64(0,0,param_1[0x12]);
      uVar11 = 0;
      uVar10 = 0;
      uVar8 = 0;
      FUN_00407b64(0,0,0,auStack_28,0);
      FUN_0056fc60(param_1,param_1[0x8a],auStack_28,uVar8,uVar10,uVar11);
      cVar1 = (char)((uint)uVar10 >> 8);
      FUN_00407b80(0,0,auStack_34 + 2);
      puVar7 = auStack_34 + 2;
      uVar10 = 0;
      uVar8 = 1;
      if ((cVar1 == '\0') || (cVar1 = FUN_0056e030(param_1[0x8a]), cVar1 == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = 1;
      }
      FUN_0051c1a0(hdc,param_1,uVar11,uVar8,uVar10,puVar7);
      in_stack_ffffff54 = (char)uVar10;
    }
    goto LAB_0054eef8;
  }
  FUN_00407b64(0,0,param_1[0x12]);
  *(undefined1 *)(param_1[0x8a] + 0x28) = 0;
  iVar4 = FUN_0056cc88();
  local_90.right = SaveDC(hdc);
  iVar3 = 0;
  iVar12 = 0x54e9ff;
  FUN_00510afc(hdc,param_1,0);
  if (*(char *)(param_1[0x8a] + 0xd) == '\0') {
    local_3f = 0;
    FUN_0050c97c(&local_70,param_1[0xc],0);
    if (local_40 == '\x03') {
      *(undefined1 *)(param_1[0x8a] + 0x28) = 1;
      return;
    }
  }
  else {
    local_6c = FUN_004358a0(param_1[0x1c]);
    local_40 = '\x01';
  }
  iVar5 = FUN_0056d940(param_1[0x8a]);
  iVar9 = param_1[0x8a];
  if ((*(int *)(*(int *)(iVar5 + 0x7894) + 0x40 + *(int *)(iVar9 + 0x34) * 300) == 100) &&
     (local_40 == '\x02')) {
    cVar1 = FUN_0056b834(iVar9,0);
    if (cVar1 == '\0') {
      if (iVar4 == 0) {
        DVar13 = 0xcc0020;
        iVar3 = local_64;
        FUN_0043b8dc(local_70);
        in_stack_ffffff60 = (HDC)FUN_00436ed0();
        BitBlt(hdc,0,0,param_1[0x12],param_1[0x13],in_stack_ffffff60,local_68,iVar3,DVar13);
        iVar12 = local_68;
      }
      else {
        if (*(int *)(param_1[0x8a] + 0x4c) == 0) {
          uVar8 = FUN_00515d88(param_1[0x12],param_1[0x13]);
          *(undefined4 *)(param_1[0x8a] + 0x4c) = uVar8;
        }
        FUN_004c2530(hdc,&local_80,iVar4,&local_38);
        local_80.left = local_38;
        auStack_34[(uint)bVar6 * -2 + -0x12] = auStack_34[(uint)bVar6 * -2];
        auStack_34[(uint)bVar6 * -2 + (uint)bVar6 * -2 + -0x11] =
             auStack_34[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
        (auStack_34 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + -0x11)[(uint)bVar6 * -2 + 1] =
             (auStack_34 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
        iVar3 = FUN_0056d940(param_1[0x8a]);
        if (*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_1[0x8a] + 0x34) * 300) == 100)
        {
          FUN_00510860(hdc,&local_80,local_6c);
        }
        else {
          uVar8 = FUN_0056c41c(param_1[0x8a],0,0);
          FUN_00510860(hdc,&local_80,uVar8);
        }
        if (0 < iVar4) {
          FUN_0043b8dc(*(undefined4 *)(param_1[0x8a] + 0x4c));
          uVar8 = FUN_00436ed0();
          FUN_00510a34(hdc,0,0,iVar4,0,0,uVar8);
        }
        iVar3 = local_64 + iVar4;
        DVar13 = 0xcc0020;
        iVar12 = local_68 + iVar4;
        FUN_0043b8dc(local_70);
        in_stack_ffffff60 = (HDC)FUN_00436ed0();
        BitBlt(hdc,iVar4,iVar4,param_1[0x12] + iVar4 * -2,param_1[0x13] + iVar4 * -2,
               in_stack_ffffff60,iVar12,iVar3,DVar13);
      }
    }
  }
  else {
    iVar9 = FUN_0056d940(iVar9);
    iVar9 = *(int *)(*(int *)(iVar9 + 0x7894) + 0x40 + *(int *)(param_1[0x8a] + 0x34) * 300);
    if (iVar9 == 0) {
      iVar9 = FUN_0056d940(param_1[0x8a]);
      uVar8 = FUN_0055a910(CONCAT31((int3)((uint)param_1[0x8a] >> 8),
                                    *(undefined1 *)(param_1[0x8a] + 0xd)),param_1[0x1c],
                           *(undefined4 *)
                            (*(int *)(iVar9 + 0x7894) + 0xc + *(int *)(param_1[0x8a] + 0x34) * 300))
      ;
    }
    else if (iVar9 == 100) {
      uVar8 = local_6c;
    }
    else {
      iVar3 = FUN_0056d940(param_1[0x8a]);
      iVar3 = SUB84((double)((float)*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 +
                                            *(int *)(param_1[0x8a] + 0x34) * 300) / _DAT_0054ef18),0
                   );
      iVar12 = FUN_0056d940(param_1[0x8a]);
      uVar8 = FUN_0055a910(CONCAT31((int3)((uint)param_1[0x8a] >> 8),
                                    *(undefined1 *)(param_1[0x8a] + 0xd)),param_1[0x1c],
                           *(undefined4 *)
                            (*(int *)(iVar12 + 0x7894) + 0xc + *(int *)(param_1[0x8a] + 0x34) * 300)
                          );
      iVar12 = 0x54ec8e;
      uVar8 = FUN_00515eb8(local_6c,uVar8);
    }
    if (iVar4 == 0) {
      FUN_00510860(local_90.left,&local_80,uVar8);
    }
    else {
      if (*(int *)(param_1[0x8a] + 0x4c) == 0) {
        uVar10 = FUN_00515d88(param_1[0x12],param_1[0x13]);
        *(undefined4 *)(param_1[0x8a] + 0x4c) = uVar10;
      }
      iVar3 = FUN_0056d940(param_1[0x8a]);
      if (*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_1[0x8a] + 0x34) * 300) == 100) {
        uVar10 = FUN_0056d940(param_1[0x8a]);
        cVar1 = FUN_005606c0(uVar10,*(undefined4 *)(param_1[0x8a] + 0x30));
        if ((cVar1 == '\0') ||
           (iVar3 = FUN_0056d940(param_1[0x8a]),
           (*(ushort *)(*(int *)(iVar3 + 0x788c) + 0x22 + *(int *)(param_1[0x8a] + 0x30) * 0x38) & 4
           ) == 4)) {
          FUN_004c2530(hdc,&local_80,0,&local_38);
          iVar3 = 0;
          DVar13 = 0xcc0020;
          iVar12 = 0;
          FUN_0043b8dc(*(undefined4 *)(param_1[0x8a] + 0x4c));
          in_stack_ffffff60 = (HDC)FUN_00436ed0();
          BitBlt(hdc,0,0,param_1[0x12],param_1[0x13],in_stack_ffffff60,iVar12,iVar3,DVar13);
          goto LAB_0054edea;
        }
      }
      FUN_004c2530(hdc,&local_80,iVar4,&local_38);
      local_80.left = local_38;
      auStack_34[(uint)bVar6 * -2 + -0x12] = auStack_34[(uint)bVar6 * -2];
      auStack_34[(uint)bVar6 * -2 + (uint)bVar6 * -2 + -0x11] =
           auStack_34[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
      (auStack_34 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + -0x11)[(uint)bVar6 * -2 + 1] =
           (auStack_34 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
      FUN_00510860(hdc,&local_80,uVar8);
      iVar3 = param_1[0x13];
      FUN_0043b8dc(*(undefined4 *)(param_1[0x8a] + 0x4c));
      iVar12 = FUN_00436ed0();
      in_stack_ffffff60 = (HDC)0x0;
      FUN_00510a34(hdc,0,0,iVar4,0,0,iVar12);
    }
  }
LAB_0054edea:
  (**(code **)(*param_1 + 0x44))(param_1,&local_80);
  iVar4 = -((uint)(*(char *)((int)param_1 + 0x211) != '\0') * param_1[0x85] + param_1[0x86] +
           (uint)(*(char *)((int)param_1 + 0x212) != '\0') * param_1[0x85]);
  InflateRect(&local_90,iVar4,iVar4);
  if (in_stack_ffffff60 == (HDC)0x0) {
    iVar4 = param_1[0x82];
  }
  else {
    iVar4 = FUN_0043667c(PTR_PTR_00434624,1);
    FUN_00436f50(iVar4,in_stack_ffffff60);
    (**(code **)(**(int **)(iVar4 + 0xc) + 8))(*(int **)(iVar4 + 0xc),param_1[0x1a]);
    FUN_00436648(*(undefined4 *)(iVar4 + 0x14),1);
  }
  iVar9 = 0;
  FUN_00550444(param_1,&local_90,iVar4);
  if (*(short *)((int)param_1 + 0x232) != 0) {
    (*(code *)param_1[0x8c])(param_1[0x8d],param_1,iVar3);
  }
  if (iVar9 != 0) {
    FUN_00414340(apHStackY_185c + 0x5f1);
  }
  *(undefined1 *)(param_1[0x8a] + 0x80) = 0;
  RestoreDC(hdc,iVar12);
  FUN_00407b80(0,0,auStack_34 + 2);
  in_stack_ffffff54 = '\0';
  FUN_0051c1a0(hdc,param_1,1,1,0,auStack_34 + 2);
LAB_0054eef8:
  if ((in_stack_ffffff54 != '\0') && ((*(byte *)(param_1 + 0x15) & 0x80) == 0)) {
    FUN_0051bf58(param_1);
  }
  return;
}

