// rea decompile_all
// name: FUN_006c61ec
// address: 0x6c61ec
// body: available
// range: 0x6c61ec-0x6c63fe inclusive
// range: 0x6c641b-0x6c6546 inclusive
// range: 0x6c6551-0x6c659a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c620d (push 0x6c659b followed by fs-segment stack chaining); handler 0x6c659b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c621b (push 0x6c6547 followed by fs-segment stack chaining); handler 0x6c6547 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6399 (push 0x6c63ff followed by fs-segment stack chaining); handler 0x6c63ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c61ec(int param_1)

{
  int iVar1;
  int iVar2;
  HWND hWnd;
  int unaff_EBX;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  undefined4 local_50;
  char *pcVar3;
  undefined4 *puVar4;
  char *pcVar5;
  UINT Msg;
  undefined1 *puVar6;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  char *local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = (int)register0x00000010 + -4;
  local_10 = 9;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006c659b;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30 = &LAB_006c6547;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_8 = param_1;
  iVar1 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x354));
  if (iVar1 == 0) {
    *in_FS_OFFSET = local_34;
  }
  else {
    iVar1 = FUN_00499cd4(*(undefined4 *)(local_8 + 0x354));
    FUN_00405374(&local_10,*(undefined4 *)(iVar1 + 0x24));
    FUN_00405330(PTR_DAT_0078762c,local_10);
    FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_pt_local_token_006c65b4,&local_c);
    FUN_0040d0a8(*(undefined4 *)(local_8 + 0x35c),&local_20);
    local_50 = local_c;
    FUN_0040565c((int)register0x00000010 + -0x1c,6);
    FUN_006cccb0(PTR_DAT_006cc700,unaff_EDI,s_http___xui_ptlogin2_qq_com_006c6648);
    if (unaff_EBX == 0) {
      FUN_0061ceac(*(undefined4 *)PTR_DAT_007876f0,s_NewSpeedLogin_006c666c,&local_28);
      FUN_006cccb0(PTR_DAT_006cc700,local_28,0);
      FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_pt_local_token_006c65b4,&local_c);
      FUN_0040d0a8(*(undefined4 *)(local_8 + 0x35c),&local_30);
      local_50 = s__callback_ptui_getst_CB_pt_local_006c6618;
      FUN_0040565c(&local_2c,6);
      FUN_006cccb0(PTR_DAT_006cc700,local_2c,s_http___xui_ptlogin2_qq_com_006c6648);
      FUN_004771dc(local_8);
      FUN_0047703c(local_8);
      local_50 = (char *)0x6c6381;
      ShellExecuteA((HWND)0x0,&DAT_006c669c,s_http___www_qqhelper_net__sso_006c667c,(LPCSTR)0x0,
                    (LPCSTR)0x0,1);
      *in_FS_OFFSET = local_34;
    }
    else {
      puVar6 = &LAB_006c63ff;
      iVar1 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)register0x00000010 + -0x40;
      puVar4 = &local_34;
      FUN_00582b5c(unaff_EBX,s_var_sso_get_st_uin__006c66b8,&DAT_006c66ac);
      FUN_00405374((int)register0x00000010 + -0x14,local_34);
      FUN_00405b74((int)register0x00000010 + -0x38,unaff_EBX);
      FUN_005e5b04(iVar2,(int)register0x00000010 + -0x18);
      (**(code **)(*unaff_ESI + 0x4c))
                (unaff_ESI,u_keyindex_006c66d0,(int)register0x00000010 + -0x3c);
      FUN_00405564(local_8 + 0x38c,puVar6);
      *in_FS_OFFSET = (int)puVar4;
      pcVar5 = s_https___ssl_ptlogin2_qq_com_jump_006c66f8;
      pcVar3 = s__keyindex__006c672c;
      local_50 = *(char **)(local_8 + 0x38c);
      iVar2 = local_10;
      FUN_0040565c((int)register0x00000010 + -0x44,6,iVar1,local_c,
                   s__pt_aid_549000912_daid_5_u1_http_006c6740);
      FUN_006cccb0(PTR_DAT_006cc700,pcVar5,0);
      *(undefined4 *)(*(int *)(local_8 + 0x334) + 0xc) = 0;
      FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,&DAT_006c67c0,(int)register0x00000010 + -0x48);
      FUN_00405330(PTR_DAT_00787418,iVar2);
      FUN_006e4e5c(PTR_DAT_006cc700,(int)register0x00000010 + -0x4c);
      FUN_004055e8(PTR_DAT_00787348,s_g_tk__006c67d0,pcVar3);
      FUN_00405330(PTR_DAT_007872c8,*(undefined4 *)PTR_DAT_0078762c);
      iVar2 = FUN_00499cd4(*(undefined4 *)(local_8 + 0x354));
      (**(code **)(**(int **)(iVar2 + 8) + 0xc))(*(int **)(iVar2 + 8),0,&local_50);
      FUN_00405330(PTR_DAT_00787200,local_50);
      FUN_00405330(PTR_DAT_00786928,*(undefined4 *)PTR_DAT_0078762c);
      FUN_004771dc(local_8);
      FUN_0047703c(local_8);
      if (*PTR_DAT_0078645c == '\0') {
        lParam = 0;
        wParam = 0;
        Msg = 0x803;
        hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
        PostMessageA(hWnd,Msg,wParam,lParam);
      }
      *PTR_DAT_0078645c = 1;
      *(undefined4 *)(local_8 + 0x24c) = 1;
      *in_FS_OFFSET = local_34;
    }
  }
  iVar2 = (int)local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006c65a2;
  local_24 = (undefined1 *)0x6c656b;
  FUN_00405300(&local_50,5,iVar2);
  local_24 = (undefined1 *)0x6c6578;
  FUN_00405a00((int)register0x00000010 + -0x3c,2);
  local_24 = (undefined1 *)0x6c6585;
  FUN_00405300(&local_34,7);
  local_24 = (undefined1 *)0x6c658d;
  FUN_00407300((int)register0x00000010 + -0x18);
  local_24 = (undefined1 *)0x6c659a;
  FUN_00405300((int)register0x00000010 + -0x14,3);
  return;
}

