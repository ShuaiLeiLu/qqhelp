// rea decompile_all
// name: FUN_00477294
// address: 0x477294
// body: available
// range: 0x477294-0x47747b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4772af (push 0x47755c followed by fs-segment stack chaining); handler 0x47755c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x477339 (push 0x47753f followed by fs-segment stack chaining); handler 0x47753f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4773b1 (push 0x47751d followed by fs-segment stack chaining); handler 0x47751d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4773c7 (push 0x47747c followed by fs-segment stack chaining); handler 0x47747c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00477294(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  HWND pHVar3;
  HWND pHVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  UINT UVar5;
  WPARAM WVar6;
  LPARAM LVar7;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  HWND local_20;
  undefined4 local_1c;
  undefined2 local_16;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  puStack_34 = &LAB_0047755c;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = param_1;
  FUN_00458a10();
  if (*(char *)((int)local_8 + 0x57) == '\0') {
    cVar2 = (**(code **)(*local_8 + 0x50))();
    if (((cVar2 != '\0') && ((*(byte *)(local_8 + 0xbd) & 8) == 0)) &&
       (*(char *)((int)local_8 + 0x22f) != '\x01')) goto LAB_00477305;
  }
  FUN_004077e0(PTR_PTR_00786d7c,&local_24);
  FUN_004124e0(PTR_DAT_00426080,1,local_24);
  FUN_00404c50();
LAB_00477305:
  pHVar3 = GetCapture();
  if (pHVar3 != (HWND)0x0) {
    LVar7 = 0;
    WVar6 = 0;
    UVar5 = 0x1f;
    pHVar3 = GetCapture();
    uStack_4c = (undefined1 *)0x47731f;
    SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  }
  ReleaseCapture();
  FUN_00479888(DAT_0078af2c);
  *in_FS_OFFSET = (int)register0x00000010 + -0x44;
  *(byte *)(local_8 + 0xbd) = *(byte *)(local_8 + 0xbd) | 8;
  local_20 = GetActiveWindow();
  local_14 = DAT_00776f90;
  FUN_00428de0(*(undefined4 *)(DAT_0078af30 + 0x7c),0,*(undefined4 *)(DAT_0078af30 + 0x78));
  *(int **)(DAT_0078af30 + 0x78) = local_8;
  local_16 = *(undefined2 *)(DAT_0078af30 + 0x44);
  FUN_0047882c(DAT_0078af30,0);
  local_1c = *(undefined4 *)(DAT_0078af30 + 0x48);
  local_10 = FUN_004715f4(0);
  uStack_4c = &LAB_0047751d;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x4773bc;
  FUN_004771e4(local_8);
  puStack_58 = &LAB_0047747c;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  LVar7 = 0;
  WVar6 = 0;
  UVar5 = 0xb000;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  local_8[0x93] = 0;
  do {
    FUN_0047a750(DAT_0078af2c);
    if (*(char *)(DAT_0078af2c + 0x9c) == '\0') {
      if (local_8[0x93] != 0) {
        FUN_00477144(local_8);
      }
    }
    else {
      local_8[0x93] = 2;
    }
    local_c = local_8[0x93];
  } while (local_c == 0);
  LVar7 = 0;
  WVar6 = 0;
  UVar5 = 0xb001;
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  pHVar3 = (HWND)FUN_00460b1c(local_8);
  pHVar4 = GetActiveWindow();
  puVar1 = puStack_54;
  if (pHVar3 != pHVar4) {
    local_20 = (HWND)0x0;
  }
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_00477483;
  puStack_58 = (undefined1 *)0x47747b;
  FUN_004771dc(local_8,uStack_5c,puVar1);
  return;
}

