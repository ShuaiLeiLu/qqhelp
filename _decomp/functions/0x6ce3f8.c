// rea decompile_all
// name: FUN_006ce3f8
// address: 0x6ce3f8
// body: available
// range: 0x6ce3f8-0x6ce5c6 inclusive
// range: 0x6ce5e0-0x6ce622 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ce418 (push 0x6ce623 followed by fs-segment stack chaining); handler 0x6ce623 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ce426 (push 0x6ce5c7 followed by fs-segment stack chaining); handler 0x6ce5c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ce3f8(undefined4 param_1,byte param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined3 uVar4;
  HWND hWnd;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int iVar5;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  bool bVar6;
  UINT Msg;
  WPARAM wParam;
  int iVar7;
  LPARAM lParam;
  undefined4 *puStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 5;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006ce623;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30 = &LAB_006ce5c7;
  puStack_34 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_34;
  FUN_0061cf28(DAT_0078da84,s_NCInfo_006ce678,s_http___appimg_qq_com_happyfarm_d_006ce63c);
  iVar5 = 0;
  do {
    iVar5 = iVar5 + 1;
    if (iVar5 == 3) {
      param_2 = param_2 ^ 1;
    }
    if (param_2 == 0) {
      FUN_00405374(&local_8,s_http____s_xml_NCdata_zh_CN_xml_006ce6bc);
      if (DAT_0078dad1 == '\0') {
        local_2c = DAT_0078da38;
        local_28 = CONCAT31(local_28._1_3_,0xb);
        FUN_0040e878(local_8,&local_2c,0,&local_30);
        FUN_00405374(&local_8,local_30);
      }
      else {
        local_2c = DAT_0078da3c;
        local_28 = CONCAT31(local_28._1_3_,0xb);
        FUN_0040e878(local_8,&local_2c,0,&local_24);
        FUN_00405374(&local_8,local_24);
      }
    }
    else {
      (**(code **)(*DAT_0078da9c + 0x4c))(DAT_0078da9c,u_NCdata_zh_CN_006ce684,&local_c);
      bVar6 = true;
      local_30 = (undefined1 *)0x6ce46c;
      uVar3 = FUN_00405cb0(local_c);
      uVar4 = (undefined3)((uint)uVar3 >> 8);
      if (bVar6) {
        local_30 = (undefined1 *)CONCAT31(uVar4,DAT_006ce6a0);
        puStack_34 = &local_8;
        FUN_0061ceac(DAT_0078da84,s_NCInfo_006ce678,(int)register0x00000010 + -0x1c);
        uVar3 = unaff_EDI;
        FUN_004055e8(&local_20,s_http____006ce6ac,DAT_0078db78);
        FUN_00413aa4(uVar3,s_http____006ce6ac,local_20);
      }
      else {
        local_30 = (undefined1 *)CONCAT31(uVar4,DAT_006ce6a0);
        puStack_34 = &local_8;
        (**(code **)(*DAT_0078da9c + 0x4c))
                  (DAT_0078da9c,u_NCdata_zh_CN_006ce684,(int)register0x00000010 + -0x14);
        FUN_00405564(&local_10,unaff_EBX);
        iVar7 = local_10;
        FUN_004055e8((int)register0x00000010 + -0x18,s_http____006ce6ac,DAT_0078db78);
        FUN_00413aa4(iVar7,s_http____006ce6ac,unaff_ESI);
      }
    }
    if (3 < iVar5) {
LAB_006ce585:
      lParam = 0;
      wParam = 0;
      Msg = 0x7f0;
      hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
      PostMessageA(hWnd,Msg,wParam,lParam);
      *in_FS_OFFSET = (int)puStack_34;
      goto LAB_006ce5e0;
    }
    cVar2 = FUN_006e7960(PTR_DAT_006cc700,local_8,s_NCdata_zh_CN_xml_006ce6e4);
    if (cVar2 != '\0') goto LAB_006ce585;
  } while (iVar5 < 4);
  FUN_006e7944(PTR_DAT_006cc700);
  *in_FS_OFFSET = (int)puStack_34;
LAB_006ce5e0:
  puVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006ce62a;
  local_24 = (undefined1 *)0x6ce5f5;
  FUN_004052dc(&local_30,local_28,puVar1);
  local_24 = (undefined1 *)0x6ce602;
  FUN_00405300(&local_24,4);
  local_24 = (undefined1 *)0x6ce60a;
  FUN_004059e8((int)register0x00000010 + -0x14);
  local_24 = (undefined1 *)0x6ce612;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x6ce61a;
  FUN_004059e8(&local_c);
  local_24 = (undefined1 *)0x6ce622;
  FUN_004052dc(&local_8);
  return;
}

