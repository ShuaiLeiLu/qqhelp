// rea decompile_all
// name: FUN_004d1048
// address: 0x4d1048
// body: available
// range: 0x4d1048-0x4d13fa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d1048(int *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  HDC pHVar9;
  bool bVar10;
  bool bVar11;
  int *piVar12;
  int iVar13;
  int iVar14;
  RECT *pRVar15;
  undefined1 *puVar16;
  uint uStack_50;
  RECT RStack_4c;
  undefined1 auStack_3c [12];
  undefined1 local_30 [8];
  undefined1 local_28 [16];
  undefined1 auStack_18 [8];
  
  if ((*(byte *)(param_1 + 7) & 8) != 0) {
    return;
  }
  iVar2 = FUN_0043667c(PTR_PTR_00434624,1);
  FUN_00436f50(iVar2,*(undefined4 *)(param_2 + 0x18));
  uVar3 = (uint)*(byte *)((int)param_1 + 0x222);
  uVar4 = (uint)*(byte *)((int)param_1 + 0x272);
  iVar14 = param_1[0x8a];
  iVar13 = param_1[0x89];
  piVar12 = param_1 + 0xa8;
  iVar8 = (int)param_1 + 0x2a9;
  uVar5 = FUN_0045c4bc(param_1,0);
  uVar6 = FUN_004cf100(param_1);
  uVar7 = FUN_004cf148(param_1);
  FUN_00407b80(uVar7,uVar6,local_30,uVar5,iVar8,piVar12,iVar13,iVar14,uVar4,uVar3);
  (**(code **)(*param_1 + 0x44))(param_1,local_28);
  FUN_004d03f4(param_1,auStack_18);
  FUN_00516cec(local_28,local_30,auStack_18,uVar5,iVar8,piVar12,iVar13,iVar14,uVar4,uVar3);
  (**(code **)(*param_1 + 0x44))(param_1,&RStack_4c);
  FUN_00436f50(iVar2,*(undefined4 *)(param_2 + 0x18));
  FUN_00436dcc(iVar2,param_1[0x1a]);
  bVar10 = (*(uint *)(param_2 + 0x10) & 1) == 0;
  bVar11 = (*(uint *)(param_2 + 0x10) & 0x10) != 0;
  cVar1 = FUN_0051d444();
  if (cVar1 == '\0') {
    uStack_50 = 0x2010;
    if (!bVar10) {
      uStack_50 = 0x2210;
    }
    if ((*(byte *)(param_2 + 0x10) & 4) != 0) {
      uStack_50 = uStack_50 | 0x100;
    }
    if ((char)param_1[0xa6] != '\0' || bVar11) {
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
      FUN_00436358(*(undefined4 *)(iVar2 + 0x10),1);
      FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
      FUN_00436a80(iVar2,RStack_4c.left,RStack_4c.top,RStack_4c.bottom,RStack_4c.right);
      InflateRect(&RStack_4c,-1,-1);
    }
    if (bVar10) {
      DrawFrameControl(*(HDC *)(param_2 + 0x18),&RStack_4c,4,uStack_50);
    }
    else {
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000010);
      FUN_00436358(*(undefined4 *)(iVar2 + 0x10),1);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00000f);
      FUN_00436a80(iVar2,RStack_4c.left,RStack_4c.top,RStack_4c.bottom,RStack_4c.right);
      InflateRect(&RStack_4c,-1,-1);
    }
    if ((char)param_1[0xa6] != '\0') {
      (**(code **)(*param_1 + 0x44))(param_1,&RStack_4c);
      InflateRect(&RStack_4c,-1,-1);
    }
    FUN_00436dcc(iVar2,param_1[0x1a]);
    if (!bVar10) {
      FUN_00407c24(&RStack_4c,1,1);
    }
    if (((*(byte *)(param_1 + 0xa6) & bVar11) != 0) &&
       ((iVar8 = FUN_0056d940(param_1[0x8d]), iVar8 == 0 ||
        (iVar8 = FUN_0056d940(param_1[0x8d]), *(char *)(*(int *)(iVar8 + 0xbc) + 4) != '\0')))) {
      (**(code **)(*param_1 + 0x44))(param_1,&RStack_4c);
      InflateRect(&RStack_4c,-4,-4);
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00000f);
      pRVar15 = &RStack_4c;
      pHVar9 = (HDC)FUN_00436ed0(iVar2);
      DrawFocusRect(pHVar9,pRVar15);
    }
  }
  else {
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      uVar5 = 5;
    }
    else if (bVar10) {
      if (*(char *)(param_1[0x8d] + 0x55) == '\0') {
        if ((char)param_1[0xa6] == '\0' && !bVar11) {
          uVar5 = 2;
        }
        else {
          uVar5 = 6;
        }
      }
      else {
        uVar5 = 3;
      }
    }
    else {
      uVar5 = 4;
    }
    FUN_004426f8(*(undefined4 *)PTR_DAT_007874bc,uVar5,auStack_3c);
    puVar16 = auStack_3c;
    uVar7 = 1;
    uVar6 = 0;
    uVar5 = FUN_00460b1c(param_1);
    FUN_0044262c(*(undefined4 *)PTR_DAT_007874bc,uVar5,*(undefined4 *)(param_2 + 0x18),uVar6,uVar7,
                 puVar16);
    FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,*(undefined4 *)(param_2 + 0x18),auStack_3c,0,
                 param_2 + 0x1c);
    param_2 = param_2 + 0x1c;
    pRVar15 = &RStack_4c;
    uVar5 = FUN_00436ed0(iVar2);
    FUN_00442504(*(undefined4 *)PTR_DAT_007874bc,uVar5,auStack_3c,pRVar15,param_2);
    if (((*(byte *)(param_1 + 0xa6) & bVar11) != 0) &&
       ((iVar8 = FUN_0056d940(param_1[0x8d]), iVar8 == 0 ||
        (iVar8 = FUN_0056d940(param_1[0x8d]), *(char *)(*(int *)(iVar8 + 0xbc) + 4) != '\0')))) {
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00000f);
      pRVar15 = &RStack_4c;
      pHVar9 = (HDC)FUN_00436ed0(iVar2);
      DrawFocusRect(pHVar9,pRVar15);
    }
  }
  FUN_004cedcc(param_1,iVar2);
  FUN_004d1db0(param_1,iVar2);
  FUN_00436f50(iVar2,0);
  FUN_004043ac(iVar2);
  return;
}

