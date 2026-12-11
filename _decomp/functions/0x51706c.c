// rea decompile_all
// name: FUN_0051706c
// address: 0x51706c
// body: available
// range: 0x51706c-0x51715a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51708f (push 0x517178 followed by fs-segment stack chaining); handler 0x517178 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5170a7 (push 0x51715b followed by fs-segment stack chaining); handler 0x51715b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051706c(HGDIOBJ param_1,undefined4 param_2,uint param_3,LPSIZE param_4,undefined4 param_5,
                 char param_6)

{
  HGDIOBJ h;
  uint uVar1;
  undefined4 uVar2;
  LONG LVar3;
  int c;
  LPCSTR lpString;
  BOOL BVar4;
  undefined4 *in_FS_OFFSET;
  LPSIZE psizl;
  undefined4 uVar5;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined1 local_1c [16];
  HDC local_c;
  undefined4 local_8;
  
  puStack_30 = local_1c + 0x18;
  local_20 = 0;
  puStack_34 = &LAB_00517178;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = param_3;
  local_c = GetDC((HWND)0x0);
  uVar5 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_1c + -0x28;
  h = SelectObject(local_c,param_1);
  if (param_6 == '\0') {
    psizl = param_4;
    c = FUN_0040559c(param_2);
    lpString = (LPCSTR)FUN_0040579c(param_2);
    BVar4 = GetTextExtentPoint32A(local_c,lpString,c,psizl);
    if (BVar4 == 0) {
      param_4->cx = 0;
      param_4->cy = 0;
    }
  }
  else {
    FUN_00407b64(0,0,param_5,local_1c,0);
    uVar1 = local_8 | 0x400;
    uVar2 = FUN_0040579c(param_2);
    FUN_004054d4(&local_20,uVar2);
    FUN_00510dcc(local_c,local_20,local_1c,uVar1);
    LVar3 = FUN_0055aa54(local_1c,0);
    param_4->cx = LVar3;
    LVar3 = FUN_0055aa68(local_1c,0);
    param_4->cy = LVar3;
  }
  SelectObject(local_c,h);
  *in_FS_OFFSET = uVar5;
  ReleaseDC((HWND)0x0,local_c);
  return;
}

