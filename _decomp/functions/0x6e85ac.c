// rea decompile_all
// name: FUN_006e85ac
// address: 0x6e85ac
// body: available
// range: 0x6e85ac-0x6e86e5 inclusive
// range: 0x6e86f7-0x6e870a inclusive
// range: 0x6e8724-0x6e874e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e85c6 (push 0x6e874f followed by fs-segment stack chaining); handler 0x6e874f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e85d4 (push 0x6e870b followed by fs-segment stack chaining); handler 0x6e870b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e8686 (push 0x6e86e6 followed by fs-segment stack chaining); handler 0x6e86e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e85ac(void)

{
  undefined1 *puVar1;
  char cVar2;
  HWND hWnd;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  undefined4 uVar3;
  WPARAM wParam;
  LPARAM lParam;
  undefined1 auStack_46 [2];
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = auStack_46 + 0x42;
  puStack_3c = auStack_46 + 0x42;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_006e874f;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  puStack_40 = &LAB_006e870b;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  FUN_00405374(&local_8,s_http____s_xml_encrypt_js_006e8768);
  if (DAT_0078dad1 == '\0') {
    local_18 = DAT_0078da38;
    local_14 = CONCAT31(local_14._1_3_,0xb);
    FUN_0040e878(local_8,&local_18,0);
    FUN_00405374(&local_8,local_1c);
  }
  else {
    local_18 = DAT_0078da3c;
    local_14 = CONCAT31(local_14._1_3_,0xb);
    FUN_0040e878(local_8,&local_18,0);
    FUN_00405374(&local_8,local_10);
  }
  cVar2 = FUN_006e7960(PTR_DAT_006cc700,local_8,s_encrypt_js_006e878c);
  if (cVar2 == '\0') {
    FUN_006e7944(PTR_DAT_006cc700);
    puVar1 = puStack_30;
    *in_FS_OFFSET = uStack_44;
    *in_FS_OFFSET = local_38;
    puStack_30 = &LAB_006e8756;
    puStack_34 = (undefined1 *)0x6e873e;
    FUN_00405300(&local_20,2,puVar1);
    puStack_34 = (undefined1 *)0x6e8746;
    FUN_004052dc(&local_10);
    puStack_34 = (undefined1 *)0x6e874e;
    FUN_004052dc(&local_8);
    return;
  }
  local_c = FUN_0040437c(PTR_PTR_00426a34,1);
  DAT_0078da8c = FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_46 + -10;
  FUN_004055e8(&local_20,DAT_0078db9c,s_xml_encrypt_js_006e87a0);
  FUN_0042c2fc(local_c,local_20);
  FUN_0042c210(local_c,DAT_0078da8c);
  *in_FS_OFFSET = uVar3;
  FUN_004043ac(local_c,uVar3,auStack_46 + 0x42);
  lParam = 0;
  wParam = 0;
  Msg = 0x7f0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

