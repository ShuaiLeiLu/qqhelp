// rea decompile_all
// name: FUN_006e87cc
// address: 0x6e87cc
// body: available
// range: 0x6e87cc-0x6e896c inclusive
// range: 0x6e8986-0x6e89c8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e87ec (push 0x6e89c9 followed by fs-segment stack chaining); handler 0x6e89c9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e87fa (push 0x6e896d followed by fs-segment stack chaining); handler 0x6e896d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e87cc(undefined4 param_1,byte param_2)

{
  undefined1 *puVar1;
  char cVar2;
  HWND hWnd;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  UINT Msg;
  WPARAM wParam;
  undefined4 uVar5;
  LPARAM lParam;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 4;
  do {
    local_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_24 = &LAB_006e89c9;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_006e896d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  iVar3 = 0;
  local_10 = 0;
  do {
    iVar3 = iVar3 + 1;
    if (iVar3 == 3) {
      param_2 = param_2 ^ 1;
    }
    if (param_2 == 0) {
      FUN_00405374(&local_8,s_http____s_xml_crop_xml_006e8a38);
      if (DAT_0078dad1 == '\0') {
        local_24 = DAT_0078da38;
        local_20 = (undefined1 *)CONCAT31(local_20._1_3_,0xb);
        FUN_0040e878(local_8,&local_24,0,&local_28);
        FUN_00405374(&local_8,local_28);
      }
      else {
        local_24 = DAT_0078da3c;
        local_20 = (undefined1 *)CONCAT31(local_20._1_3_,0xb);
        FUN_0040e878(local_8,&local_24,0,(int)register0x00000010 + -0x1c);
        FUN_00405374(&local_8,unaff_EDI);
      }
    }
    else {
      (**(code **)(*DAT_0078da9c + 0x4c))(DAT_0078da9c,u_crop_006e89dc,&local_c);
      bVar4 = true;
      FUN_00405cb0(local_c);
      if (bVar4) {
        FUN_0040565c(&local_8,3);
      }
      else {
        (**(code **)(*DAT_0078da9c + 0x4c))
                  (DAT_0078da9c,u_crop_006e89dc,(int)register0x00000010 + -0x14,&local_8,
                   DAT_006e89e8);
        FUN_00405564(&local_10,unaff_EBX);
        uVar5 = local_10;
        FUN_004055e8((int)register0x00000010 + -0x18,s_http____006e89f4,DAT_0078db78);
        FUN_00413aa4(uVar5,s_http____006e89f4,unaff_ESI);
      }
    }
    if (3 < iVar3) {
LAB_006e8921:
      FUN_006da634(PTR_DAT_006cc754);
      lParam = 0;
      wParam = 0;
      Msg = 0x7f0;
      hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
      PostMessageA(hWnd,Msg,wParam,lParam);
      *in_FS_OFFSET = uStack_34;
      goto LAB_006e8986;
    }
    cVar2 = FUN_006e7960(PTR_DAT_006cc700,local_8,s_crop_xml_006e8a58);
    if (cVar2 != '\0') goto LAB_006e8921;
  } while (iVar3 < 4);
  FUN_006e7944(PTR_DAT_006cc700);
  *in_FS_OFFSET = uStack_34;
LAB_006e8986:
  puVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006e89d0;
  local_24 = (undefined1 *)0x6e899b;
  FUN_004052dc(&local_28,local_28,puVar1);
  local_24 = (undefined1 *)0x6e89a8;
  FUN_00405300((int)register0x00000010 + -0x1c,2);
  local_24 = (undefined1 *)0x6e89b0;
  FUN_004059e8((int)register0x00000010 + -0x14);
  local_24 = (undefined1 *)0x6e89b8;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x6e89c0;
  FUN_004059e8(&local_c);
  local_24 = (undefined1 *)0x6e89c8;
  FUN_004052dc(&local_8);
  return;
}

