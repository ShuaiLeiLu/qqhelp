// rea decompile_all
// name: FUN_004d3090
// address: 0x4d3090
// body: available
// range: 0x4d3090-0x4d3269 inclusive
// range: 0x4d329b-0x4d3357 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d311d (push 0x4d3294 followed by fs-segment stack chaining); handler 0x4d3294 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d315d (push 0x4d326a followed by fs-segment stack chaining); handler 0x4d326a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d3090(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 int param_6,int param_7)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  undefined4 uVar9;
  int iVar10;
  HIMAGELIST p_Var11;
  HICON pHVar12;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar13;
  int x;
  undefined1 *puVar14;
  int y;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined1 *puVar19;
  DWORD DVar20;
  HICON pHVar21;
  undefined1 *puVar22;
  HBRUSH pHVar23;
  COLORREF CVar24;
  UINT UVar25;
  UINT UVar26;
  undefined1 local_50 [2];
  undefined1 auStack_4e [14];
  undefined1 local_40 [16];
  undefined1 local_30 [36];
  int local_c;
  undefined4 local_8;
  
  puVar22 = local_30 + 0x2c;
  cVar1 = FUN_004673b4(param_1);
  if ((cVar1 != '\0') && (-1 < param_2)) {
    iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80));
    if (param_2 < iVar2) {
      iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
      cVar1 = *(char *)(iVar2 + 0xc);
      if (cVar1 != '\0') {
        if (cVar1 == '\x01') {
          CVar24 = 0xffffffff;
          p_Var11 = (HIMAGELIST)FUN_00467588(param_1);
          ImageList_SetBkColor(p_Var11,CVar24);
          UVar25 = 1;
          p_Var11 = (HIMAGELIST)FUN_00467588(param_1);
          pHVar12 = ImageList_GetIcon(p_Var11,param_2,UVar25);
          if (pHVar12 == (HICON)0x0) {
            return;
          }
          UVar26 = 3;
          pHVar23 = (HBRUSH)0x0;
          UVar25 = 0;
          iVar2 = FUN_004d4710(param_1);
          iVar10 = FUN_004d473c(param_1);
          pHVar21 = pHVar12;
          pHVar5 = (HDC)FUN_00436ed0(param_3);
          DrawIconEx(pHVar5,param_7,param_6,pHVar21,iVar10,iVar2,UVar25,pHVar23,UVar26);
          DestroyIcon(pHVar12);
          return;
        }
        if (cVar1 != '\x02') {
          return;
        }
      }
      FUN_004d4710(param_1);
      uVar3 = FUN_004d473c(param_1);
      local_c = FUN_004d3d40(param_1,param_2,uVar3);
      if (local_c != 0) {
        *in_FS_OFFSET = local_50 + -0x18;
        FUN_0043b8dc(local_c);
        FUN_004369bc();
        uVar3 = FUN_004d4710(param_1);
        uVar4 = FUN_004d473c(param_1);
        local_8 = FUN_00515d88(uVar4,uVar3);
        FUN_0043b8dc(local_8);
        FUN_004369bc();
        uVar3 = *in_FS_OFFSET;
        *in_FS_OFFSET = local_50 + -0x24;
        DVar20 = 0xcc0020;
        iVar2 = param_7;
        iVar10 = param_6;
        pHVar5 = (HDC)FUN_00436ed0(param_3);
        iVar6 = FUN_004d4710(param_1);
        iVar7 = FUN_004d473c(param_1);
        y = 0;
        x = 0;
        FUN_0043b8dc(local_8);
        pHVar8 = (HDC)FUN_00436ed0();
        BitBlt(pHVar8,x,y,iVar7,iVar6,pHVar5,iVar2,iVar10,DVar20);
        iVar2 = local_c;
        FUN_0055af0c(local_8,0,0,local_30);
        puVar19 = local_30;
        uVar18 = 0;
        uVar17 = 0x1fffffff;
        uVar16 = 0;
        uVar15 = 0;
        uVar4 = FUN_004d4710(param_1);
        puVar14 = local_40;
        uVar9 = FUN_004d473c(param_1);
        FUN_0042742c(0,0,uVar9,puVar14,uVar4);
        puVar14 = local_40;
        uVar4 = FUN_004d4710(param_1);
        puVar13 = local_50;
        uVar9 = FUN_004d473c(param_1);
        FUN_0042742c(0,0,uVar9,puVar13,uVar4);
        FUN_005135c4(local_50,puVar14,local_8,uVar15,uVar16,uVar17,uVar18,puVar19,iVar2);
        DVar20 = 0xcc0020;
        iVar7 = 0;
        iVar6 = 0;
        FUN_0043b8dc(local_8);
        pHVar5 = (HDC)FUN_00436ed0();
        iVar2 = FUN_004d4710(param_1);
        iVar10 = FUN_004d473c(param_1);
        pHVar8 = (HDC)FUN_00436ed0(param_3);
        BitBlt(pHVar8,param_7,param_6,iVar10,iVar2,pHVar5,iVar6,iVar7,DVar20);
        *in_FS_OFFSET = uVar3;
        FUN_0043b8dc(local_8,uVar3,puVar22);
        FUN_00436da4();
        FUN_00414340(&local_8);
        return;
      }
    }
    else {
      CVar24 = 0xffffffff;
      p_Var11 = (HIMAGELIST)FUN_00467588(param_1);
      ImageList_SetBkColor(p_Var11,CVar24);
      UVar25 = 1;
      p_Var11 = (HIMAGELIST)FUN_00467588(param_1);
      pHVar12 = ImageList_GetIcon(p_Var11,param_2,UVar25);
      if (pHVar12 != (HICON)0x0) {
        UVar26 = 3;
        pHVar23 = (HBRUSH)0x0;
        UVar25 = 0;
        iVar2 = FUN_004d4710(param_1);
        iVar10 = FUN_004d473c(param_1);
        pHVar21 = pHVar12;
        pHVar5 = (HDC)FUN_00436ed0(param_3);
        DrawIconEx(pHVar5,param_7,param_6,pHVar21,iVar10,iVar2,UVar25,pHVar23,UVar26);
        DestroyIcon(pHVar12);
      }
    }
  }
  return;
}

