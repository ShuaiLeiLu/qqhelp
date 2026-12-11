// rea decompile_all
// name: FUN_004cde18
// address: 0x4cde18
// body: available
// range: 0x4cde18-0x4ce1f1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cde18(int *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  HDC pHVar5;
  bool bVar6;
  bool bVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  RECT *pRVar10;
  undefined1 *puVar11;
  uint uStack_40;
  RECT local_3c;
  undefined1 auStack_2c [12];
  undefined1 auStack_20 [16];
  
  iVar2 = FUN_0043667c(PTR_PTR_00434624,1);
  FUN_00436f50(iVar2,*(undefined4 *)(param_2 + 0x18));
  (**(code **)(*param_1 + 0x44))(param_1,&local_3c);
  FUN_00436f50(iVar2,*(undefined4 *)(param_2 + 0x18));
  FUN_00436dcc(iVar2,param_1[0x1a]);
  bVar6 = (*(uint *)(param_2 + 0x10) & 1) == 0;
  bVar7 = (*(uint *)(param_2 + 0x10) & 0x10) != 0;
  cVar1 = FUN_0051d444();
  if (cVar1 == '\0') {
    uStack_40 = 0x2010;
    if (!bVar6) {
      uStack_40 = 0x2210;
    }
    if ((*(byte *)(param_2 + 0x10) & 4) != 0) {
      uStack_40 = uStack_40 | 0x100;
    }
    if ((char)param_1[0xa0] != '\0' || bVar7) {
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
      FUN_00436358(*(undefined4 *)(iVar2 + 0x10),1);
      FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
      FUN_00436a80(iVar2,local_3c.left,local_3c.top,local_3c.bottom,local_3c.right);
      InflateRect(&local_3c,-1,-1);
    }
    if (bVar6) {
      DrawFrameControl(*(HDC *)(param_2 + 0x18),&local_3c,4,uStack_40);
    }
    else {
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000010);
      FUN_00436358(*(undefined4 *)(iVar2 + 0x10),1);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00000f);
      FUN_00436a80(iVar2,local_3c.left,local_3c.top,local_3c.bottom,local_3c.right);
      InflateRect(&local_3c,-1,-1);
    }
    if ((char)param_1[0xa0] != '\0') {
      (**(code **)(*param_1 + 0x44))(param_1,&local_3c);
      InflateRect(&local_3c,-1,-1);
    }
    FUN_00436dcc(iVar2,param_1[0x1a]);
    if (!bVar6) {
      FUN_00407c24(&local_3c,1,1);
    }
    if ((*(byte *)(param_1 + 0xa0) & bVar7) != 0) {
      iVar4 = FUN_0056d940(param_1[0x86]);
      if (iVar4 != 0) {
        iVar4 = FUN_0056d940(param_1[0x86]);
        if (*(char *)(*(int *)(iVar4 + 0xbc) + 4) == '\0') goto LAB_004ce151;
      }
      (**(code **)(*param_1 + 0x44))(param_1,&local_3c);
      InflateRect(&local_3c,-4,-4);
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00000f);
      if (*(char *)((int)param_1 + 0x24f) == '\x02') {
        local_3c.right = local_3c.right + -0xe;
      }
      pRVar10 = &local_3c;
      pHVar5 = (HDC)FUN_00436ed0(iVar2);
      DrawFocusRect(pHVar5,pRVar10);
    }
  }
  else {
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      uVar3 = 5;
    }
    else if (bVar6) {
      if (*(char *)(param_1[0x86] + 0x55) == '\0') {
        if ((char)param_1[0xa0] == '\0' && !bVar7) {
          uVar3 = 2;
        }
        else {
          uVar3 = 6;
        }
      }
      else {
        uVar3 = 3;
      }
    }
    else {
      uVar3 = 4;
    }
    FUN_004426f8(*(undefined4 *)PTR_DAT_007874bc,uVar3,auStack_2c);
    puVar11 = auStack_2c;
    uVar9 = 1;
    uVar8 = 0;
    uVar3 = FUN_00460b1c(param_1);
    FUN_0044262c(*(undefined4 *)PTR_DAT_007874bc,uVar3,*(undefined4 *)(param_2 + 0x18),uVar8,uVar9,
                 puVar11);
    FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,*(undefined4 *)(param_2 + 0x18),auStack_2c,0,
                 param_2 + 0x1c);
    param_2 = param_2 + 0x1c;
    pRVar10 = &local_3c;
    uVar3 = FUN_00436ed0(iVar2);
    FUN_00442504(*(undefined4 *)PTR_DAT_007874bc,uVar3,auStack_2c,pRVar10,param_2);
    if ((*(byte *)(param_1 + 0xa0) & bVar7) != 0) {
      iVar4 = FUN_0056d940(param_1[0x86]);
      if (iVar4 != 0) {
        iVar4 = FUN_0056d940(param_1[0x86]);
        if (*(char *)(*(int *)(iVar4 + 0xbc) + 4) == '\0') goto LAB_004ce151;
      }
      FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
      FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),0xff00000f);
      if (*(char *)((int)param_1 + 0x24f) == '\x02') {
        local_3c.right = local_3c.right + -0xe;
      }
      pRVar10 = &local_3c;
      pHVar5 = (HDC)FUN_00436ed0(iVar2);
      DrawFocusRect(pHVar5,pRVar10);
    }
  }
LAB_004ce151:
  FUN_004cbc90(param_1,iVar2);
  FUN_004d1db0(param_1,iVar2);
  if (*(char *)((int)param_1 + 0x24f) == '\x02') {
    FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),0xff000006);
    FUN_00436358(*(undefined4 *)(iVar2 + 0x10),1);
    FUN_004369e4(iVar2,param_1[0x12] + -0xf,4);
    FUN_00436984(iVar2,param_1[0x12] + -0xf,param_1[0x13] + -4);
    uVar3 = 3;
    FUN_00407b64(param_1[0x12] + -0x10,0,param_1[0x12],auStack_20,param_1[0x13]);
    FUN_0050b554(iVar2,*(undefined4 *)(param_1[0x1a] + 0x18),auStack_20,uVar3);
  }
  FUN_00436f50(iVar2,0);
  FUN_004043ac(iVar2);
  return;
}

