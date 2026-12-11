// rea decompile_all
// name: FUN_006c770c
// address: 0x6c770c
// body: available
// range: 0x6c770c-0x6c7a49 inclusive
// range: 0x6c7a51-0x6c7a80 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c772d (push 0x6c7a81 followed by fs-segment stack chaining); handler 0x6c7a81 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c773b (push 0x6c7a4a followed by fs-segment stack chaining); handler 0x6c7a4a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c770c(int *param_1,char param_2)

{
  int *piVar1;
  int **ppiVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  HWND hWnd;
  undefined4 unaff_EBX;
  int *in_FS_OFFSET;
  bool bVar6;
  unkbyte10 in_ST0;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  int ***pppiVar7;
  int *local_40;
  undefined2 local_3c;
  undefined2 uStack_3a;
  int **local_38;
  int local_34;
  int *local_30;
  int local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  int local_10;
  undefined1 *local_c;
  undefined4 local_8;
  
  local_18 = (int **)((int)register0x00000010 + -4);
  local_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 7;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_1c = &LAB_006c7a81;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_20;
  local_28 = &LAB_006c7a4a;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_2c;
  param_1[0xdb] = 0;
  local_8 = param_1;
  if (*(int *)PTR_DAT_0078762c == 0) {
    local_30 = (int *)0x6c7758;
    local_24 = (undefined1 *)((int)register0x00000010 + -4);
    local_18 = (int **)((int)register0x00000010 + -4);
    FUN_00404cfc();
  }
  else {
    local_30 = (int *)0x6c776f;
    FUN_00405330(PTR_DAT_00786928,*(undefined4 *)PTR_DAT_0078762c);
    local_30 = (int *)0x6c777f;
    FUN_00405374(&local_c,*(undefined4 *)PTR_DAT_0078762c);
    if (param_2 == '\0') {
      local_30 = (int *)0x6c778b;
      cVar3 = FUN_006c7b68(local_8);
      if (cVar3 != '\0') {
        local_30 = (int *)0x6c7794;
        FUN_00404cfc();
        goto LAB_006c7a51;
      }
    }
    local_30 = (int *)0x6c77ac;
    FUN_0045a1e0(local_8[0xc3],&DAT_006c7a98);
    local_30 = (int *)0x6c77bc;
    FUN_0045a0d0(local_8[0xc3],1);
    local_30 = (int *)0x6c77c7;
    (**(code **)(*local_8 + 0x80))();
    local_30 = (int *)0x6c77cc;
    FUN_0040343c();
    local_30 = &local_10;
    local_34 = (int)register0x00000010 + -0x14;
    local_38 = (int **)0x6c77e8;
    FUN_0061ceac(*(undefined4 *)PTR_DAT_007876f0,s_LoginVCode_006c7ab4,&local_18);
    local_38 = local_18;
    local_28 = local_c;
    local_24 = (undefined1 *)CONCAT31(local_24._1_3_,0xb);
    local_3c = 0x77fb;
    uStack_3a = 0x6c;
    FUN_00403ae8();
    local_40 = (int *)((unkuint10)in_ST0 >> 0x20);
    local_3c = (undefined2)((unkuint10)in_ST0 >> 0x40);
    FUN_0040f778(&local_2c);
    ppiVar2 = local_38;
    local_20 = local_2c;
    local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,0xb);
    local_38 = (int **)0x6c7822;
    FUN_0040e878(ppiVar2,&local_28,1);
    local_34 = 0x6c7831;
    FUN_006cccb0(PTR_DAT_006cc700,unaff_EBX,0);
    local_34 = 0x6c7841;
    FUN_00405330(local_8 + 0xdc,local_10);
    local_34 = 1;
    local_38 = &local_30;
    local_3c = 0x785f;
    uStack_3a = 0x6c;
    FUN_00582b5c(local_8[0xdc],&PTR_LAB_006c7ad4,&DAT_006c7ac8);
    local_3c = 0x7874;
    uStack_3a = 0x6c;
    uVar4 = FUN_004055e8(local_8 + 0xe0,&DAT_006c7ae0,local_30);
    local_3c = (undefined2)CONCAT31((int3)((uint)uVar4 >> 8),DAT_006c7ae4);
    uStack_3a = (undefined2)((uint)uVar4 >> 0x10);
    local_40 = &local_34;
    FUN_00413aa4(local_8[0xe0],&DAT_006c7af0,0);
    FUN_00405330(local_8 + 0xe0,local_34);
    pppiVar7 = &local_38;
    FUN_00582b5c(local_8[0xdc],&DAT_006c7afc,&DAT_006c7ac8,pppiVar7,1);
    FUN_00405330(local_8 + 0xdc,local_38);
    iVar5 = FUN_0040559c(local_8[0xdc]);
    if (iVar5 == 4) {
      FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_ptvfsession_006c7b08,&local_3c);
      FUN_00405330(local_8 + 0xdd,CONCAT22(uStack_3a,local_3c));
      FUN_0045a0d0(local_8[0xd6],1);
    }
    else {
      FUN_00405330(local_8 + 0xd8,local_8[0xdc]);
    }
    FUN_0045a0d0(local_8[0xc3],0);
    if (((*(char *)local_8[0xdc] == '@') || (*(char *)local_8[0xdc] == '!')) ||
       (FUN_0045a1b0(local_8[0xc2],&local_40), local_40 == (int *)0x0)) {
      lParam = 0;
      wParam = 1;
      Msg = 0x805;
      hWnd = (HWND)FUN_00460b1c(local_8);
      PostMessageA(hWnd,Msg,wParam,lParam);
      piVar1 = local_40;
      *in_FS_OFFSET = (int)pppiVar7;
      local_40 = (int *)0x6c7a51;
      iVar5 = FUN_0040559c(local_8[0xdc],pppiVar7,piVar1);
      bVar6 = iVar5 == 4;
      if ((!bVar6) && (FUN_004056e8(local_8[0xdc],&LAB_006c7b60), !bVar6)) {
        return;
      }
      if (*PTR_DAT_007866d4 != '\0') {
        FUN_006c40b8(local_8,local_8);
      }
      return;
    }
    FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,&DAT_006c7b1c,&DAT_006c7b14,0x40040);
    (**(code **)(*(int *)local_8[0xcd] + 100))((int *)local_8[0xcd],1);
    local_30 = (int *)0x6c79ad;
    FUN_0045a1e0(local_8[0xcc],0);
    local_30 = (int *)0x6c79bd;
    FUN_0045a1e0(local_8[0xc2],0);
    local_30 = (int *)0x6c79d0;
    FUN_0050a03c(local_8[0xbe],2);
    local_30 = (int *)0x6c79e1;
    FUN_006c67d8(local_8,local_8[0xbe]);
    local_30 = (int *)0x6c79e6;
    FUN_00404cfc();
  }
LAB_006c7a51:
  ppiVar2 = local_18;
  *in_FS_OFFSET = local_20;
  local_18 = (int **)&LAB_006c7a88;
  local_1c = (undefined1 *)0x6c7a66;
  FUN_004052dc(&local_40,local_20,ppiVar2);
  local_1c = (undefined1 *)0x6c7a73;
  FUN_00405300(&local_3c,5);
  local_1c = (undefined1 *)0x6c7a80;
  FUN_00405300(&local_18,4);
  return;
}

