// rea decompile_all
// name: FUN_00454138
// address: 0x454138
// body: available
// range: 0x454138-0x45422d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45415d (push 0x45422e followed by fs-segment stack chaining); handler 0x45422e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00454138(int param_1,undefined4 param_2)

{
  char cVar1;
  LPCSTR lpszHelp;
  HWND hWndMain;
  undefined4 *in_FS_OFFSET;
  UINT uCommand;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined4 local_114;
  undefined4 local_110;
  undefined1 local_10c;
  undefined1 local_108 [256];
  undefined4 local_8;
  
  puStack_120 = local_108 + 0x104;
  local_114 = 0;
  local_8 = 0;
  puStack_124 = &LAB_0045422e;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  local_10c = 0xb;
  local_110 = param_2;
  FUN_0040e82c(local_108,0xff,s_JumpID______s___0045423c,0,&local_110);
  FUN_00453c84(param_1,0,&local_8);
  uVar3 = 0x45419e;
  cVar1 = FUN_004545c8(param_1);
  if (cVar1 != '\0') {
    uVar3 = 0;
    FUN_0040554c(&local_114,local_108,0x100);
    cVar1 = FUN_00454520(param_1,1,local_114);
    if ((cVar1 != '\0') && (local_8 != 0)) {
      *(undefined1 *)(param_1 + 0x10) = 1;
      FUN_0040554c(param_1 + 0x14,local_108,0x100);
      puVar2 = local_108;
      uCommand = 0x102;
      lpszHelp = (LPCSTR)FUN_0040579c(local_8);
      hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
      WinHelpA(hWndMain,lpszHelp,uCommand,(ULONG_PTR)puVar2);
    }
  }
  puVar2 = puStack_124;
  *in_FS_OFFSET = uVar3;
  puStack_124 = &LAB_00454235;
  uStack_128 = 0x454225;
  FUN_004052dc(&local_114,uVar3,puVar2);
  uStack_128 = 0x45422d;
  FUN_004052dc(&local_8);
  return;
}

