// rea decompile_all
// name: FUN_0043a290
// address: 0x43a290
// body: available
// range: 0x43a290-0x43a3aa inclusive
// range: 0x43a3d2-0x43a3d7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43a323 (push 0x43a3cb followed by fs-segment stack chaining); handler 0x43a3cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43a352 (push 0x43a3ab followed by fs-segment stack chaining); handler 0x43a3ab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043a290(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  UINT UVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_dc [128];
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined4 local_26 [2];
  undefined2 local_1c;
  undefined2 local_1a;
  ushort local_18;
  undefined2 local_12;
  HDC local_10;
  UINT local_c;
  undefined4 local_8;
  
  puVar5 = (undefined1 *)((int)local_26 + 0x22);
  if (*(int *)(param_1 + 0x28) == 0) {
    return;
  }
  FUN_00403aac(local_26,0x16,0);
  iVar1 = *(int *)(param_1 + 0x28);
  local_26[0] = 0x9ac6cdd7;
  local_18 = *(ushort *)(iVar1 + 0x18);
  if (local_18 == 0) {
    local_18 = 0x60;
  }
  iVar2 = MulDiv(*(int *)(iVar1 + 0xc),(uint)local_18,0x9ec);
  local_1c = (undefined2)iVar2;
  iVar2 = MulDiv(*(int *)(iVar1 + 0x10),(uint)local_18,0x9ec);
  local_1a = (undefined2)iVar2;
  local_12 = FUN_00438030(local_26);
  local_10 = GetDC((HWND)0x0);
  *in_FS_OFFSET = (int)local_26 + -0x16;
  local_c = GetWinMetaFileBits(*(HENHMETAFILE *)(iVar1 + 8),0,(LPBYTE)0x0,8,local_10);
  local_8 = (LPBYTE)FUN_00402ee0(local_c);
  uVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_dc + 0x94;
  UVar3 = GetWinMetaFileBits(*(HENHMETAFILE *)(iVar1 + 8),local_c,local_8,8,local_10);
  if (UVar3 < local_c) {
    FUN_00437220();
  }
  FUN_0042bd2c(param_2,local_26,0x16);
  FUN_0042bd2c(param_2,local_8,local_c);
  *in_FS_OFFSET = uVar4;
  FUN_00402f10(local_8,local_c,puVar5);
  return;
}

