// rea decompile_all
// name: FUN_00486118
// address: 0x486118
// body: available
// range: 0x486118-0x486531 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x486138 (push 0x486532 followed by fs-segment stack chaining); handler 0x486532 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00486118(int *param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  HDC pHVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  RECT *pRVar11;
  undefined1 *puVar12;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined1 local_40 [16];
  undefined1 local_30 [12];
  RECT local_24;
  undefined1 local_14 [8];
  uint local_c;
  undefined1 local_6;
  byte local_5;
  
  puStack_60 = local_14 + 0x10;
  local_50 = 0;
  local_44 = 0;
  puStack_64 = &LAB_00486532;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  FUN_00436f50(param_1[0x86],*(undefined4 *)(param_2 + 0x18));
  (**(code **)(*param_1 + 0x44))(param_1,&local_24);
  FUN_00436f50(param_1[0x86],*(undefined4 *)(param_2 + 0x18));
  FUN_00436dcc(param_1[0x86],param_1[0x1a]);
  bVar6 = (*(uint *)(param_2 + 0x10) & 1) == 0;
  local_5 = (*(uint *)(param_2 + 0x10) & 0x10) != 0;
  cVar1 = (**(code **)(*param_1 + 0x50))();
  if (cVar1 == '\0') {
    local_6 = 1;
  }
  else if (bVar6) {
    local_6 = 0;
  }
  else {
    local_6 = 2;
  }
  FUN_0044238c();
  cVar1 = FUN_00442494();
  if (cVar1 == '\0') {
    (**(code **)(*param_1 + 0x44))(param_1,&local_24);
    local_c = 0x2010;
    if (!bVar6) {
      local_c = 0x2210;
    }
    if ((*(byte *)(param_2 + 0x10) & 4) != 0) {
      local_c = local_c | 0x100;
    }
    if ((char)param_1[0x8b] != '\0' || local_5 != 0) {
      FUN_0043624c(*(undefined4 *)(param_1[0x86] + 0x10),0xff000006);
      FUN_00436358(*(undefined4 *)(param_1[0x86] + 0x10),1);
      FUN_00436648(*(undefined4 *)(param_1[0x86] + 0x14),1);
      FUN_00436a80(param_1[0x86],local_24.left,local_24.top,local_24.bottom,local_24.right);
      InflateRect(&local_24,-1,-1);
    }
    if (bVar6) {
      DrawFrameControl(*(HDC *)(param_2 + 0x18),&local_24,4,local_c);
    }
    else {
      FUN_0043624c(*(undefined4 *)(param_1[0x86] + 0x10),0xff000010);
      FUN_00436358(*(undefined4 *)(param_1[0x86] + 0x10),1);
      FUN_0043652c(*(undefined4 *)(param_1[0x86] + 0x14),0xff00000f);
      FUN_00436a80(param_1[0x86],local_24.left,local_24.top,local_24.bottom,local_24.right);
      InflateRect(&local_24,-1,-1);
    }
    if ((char)param_1[0x8b] != '\0') {
      (**(code **)(*param_1 + 0x44))(param_1,&local_24);
      InflateRect(&local_24,-1,-1);
    }
    FUN_00436dcc(param_1[0x86],param_1[0x1a]);
    if (!bVar6) {
      OffsetRect(&local_24,1,1);
    }
    FUN_00427404(0,0,local_4c);
    puVar12 = local_4c;
    FUN_0045a1b0(param_1,&local_50);
    uVar4 = (uint)*(byte *)((int)param_1 + 0x222);
    iVar8 = param_1[0x8a];
    iVar7 = param_1[0x89];
    uVar3 = CONCAT31((int3)((uint)iVar7 >> 8),local_6);
    uVar10 = 0;
    uVar2 = local_50;
    uVar9 = FUN_0045c4bc(param_1,0);
    FUN_004850b0(param_1[0x87],param_1[0x86],&local_24,local_40,uVar9,uVar10,uVar3,iVar7,iVar8,uVar4
                 ,uVar2,puVar12);
    if ((*(byte *)(param_1 + 0x8b) & local_5) != 0) {
      (**(code **)(*param_1 + 0x44))(param_1,&local_24);
      InflateRect(&local_24,-4,-4);
      FUN_0043624c(*(undefined4 *)(param_1[0x86] + 0x10),0xff000006);
      FUN_0043652c(*(undefined4 *)(param_1[0x86] + 0x14),0xff00000f);
      pRVar11 = &local_24;
      pHVar5 = (HDC)FUN_00436ed0(param_1[0x86]);
      DrawFocusRect(pHVar5,pRVar11);
    }
  }
  else {
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      cVar1 = '\x05';
    }
    else if (bVar6) {
      if (*(char *)((int)param_1 + 0x22e) == '\0') {
        if ((char)param_1[0x8b] == '\0' && local_5 == 0) {
          cVar1 = '\x02';
        }
        else {
          cVar1 = '\x06';
        }
      }
      else {
        cVar1 = '\x03';
      }
    }
    else {
      cVar1 = '\x04';
    }
    uVar2 = FUN_0044238c();
    FUN_004426f8(uVar2,cVar1,local_30);
    puVar12 = local_30;
    uVar10 = 1;
    uVar9 = 0;
    uVar2 = FUN_00460b1c(param_1);
    uVar3 = FUN_0044238c();
    FUN_0044262c(uVar3,uVar2,*(undefined4 *)(param_2 + 0x18),uVar9,uVar10,puVar12);
    iVar8 = param_2 + 0x1c;
    uVar3 = 0;
    uVar2 = FUN_0044238c();
    FUN_004425a0(uVar2,*(undefined4 *)(param_2 + 0x18),local_30,uVar3,iVar8);
    param_2 = param_2 + 0x1c;
    pRVar11 = &local_24;
    uVar2 = FUN_00436ed0(param_1[0x86]);
    uVar3 = FUN_0044238c();
    FUN_00442504(uVar3,uVar2,local_30,pRVar11,param_2);
    if (cVar1 == '\x04') {
      FUN_00427404(1,0,local_14);
    }
    else {
      FUN_00427404(0,0,local_14);
    }
    puVar12 = local_14;
    FUN_0045a1b0(param_1,&local_44);
    uVar4 = (uint)*(byte *)((int)param_1 + 0x222);
    iVar8 = param_1[0x8a];
    iVar7 = param_1[0x89];
    uVar3 = CONCAT31((int3)((uint)iVar7 >> 8),local_6);
    uVar10 = 0;
    uVar2 = local_44;
    uVar9 = FUN_0045c4bc(param_1,0);
    FUN_004850b0(param_1[0x87],param_1[0x86],&local_24,local_40,uVar9,uVar10,uVar3,iVar7,iVar8,uVar4
                 ,uVar2,puVar12);
    if ((*(byte *)(param_1 + 0x8b) & local_5) != 0) {
      FUN_0043624c(*(undefined4 *)(param_1[0x86] + 0x10),0xff000006);
      FUN_0043652c(*(undefined4 *)(param_1[0x86] + 0x14),0xff00000f);
      pRVar11 = &local_24;
      pHVar5 = (HDC)FUN_00436ed0(param_1[0x86]);
      DrawFocusRect(pHVar5,pRVar11);
    }
  }
  FUN_00436f50(param_1[0x86],0);
  puVar12 = puStack_60;
  *in_FS_OFFSET = uStack_68;
  puStack_60 = &LAB_00486539;
  puStack_64 = (undefined1 *)0x486529;
  FUN_004052dc(&local_50,uStack_68,puVar12);
  puStack_64 = (undefined1 *)0x486531;
  FUN_004052dc(&local_44);
  return;
}

