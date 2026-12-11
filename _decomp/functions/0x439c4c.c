// rea decompile_all
// name: FUN_00439c4c
// address: 0x439c4c
// body: available
// range: 0x439c4c-0x439dba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x439cb0 (push 0x439dbb followed by fs-segment stack chaining); handler 0x439dbb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439c4c(int param_1,int *param_2,int param_3)

{
  int iVar1;
  undefined1 *puVar2;
  short sVar3;
  int iVar4;
  HENHMETAFILE pHVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined1 local_9a [104];
  LONG local_32;
  LONG local_2e;
  undefined4 local_2a;
  int local_26;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  ushort local_18;
  short local_12;
  BYTE *local_10;
  UINT local_c;
  undefined4 local_8;
  
  puStack_ac = (undefined1 *)0x439c67;
  local_c = param_3;
  local_8 = param_2;
  FUN_00439ae8(param_1);
  puStack_ac = (undefined1 *)0x439c77;
  (**(code **)(*local_8 + 0xc))(local_8,&local_26,0x16);
  if (local_26 == -0x65393229) {
    puStack_ac = (undefined1 *)0x439c88;
    sVar3 = FUN_00438030(&local_26);
    if (sVar3 == local_12) goto LAB_00439c93;
  }
  puStack_ac = (undefined1 *)0x439c93;
  FUN_004371c0();
LAB_00439c93:
  local_c = local_c - 0x16;
  puStack_ac = (undefined1 *)0x439c9f;
  local_10 = (BYTE *)FUN_00402ee0(local_c);
  iVar1 = *(int *)(param_1 + 0x28);
  puStack_b0 = &LAB_00439dbb;
  uStack_b4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b4;
  puStack_ac = local_9a + 0x96;
  (**(code **)(*local_8 + 0xc))(local_8,local_10,local_c);
  *(ushort *)(*(int *)(param_1 + 0x28) + 0x18) = local_18;
  if (local_18 == 0) {
    local_18 = 0x60;
  }
  iVar4 = MulDiv((int)local_1c - (int)local_20,0x9ec,(uint)local_18);
  *(int *)(iVar1 + 0xc) = iVar4;
  iVar4 = MulDiv((int)local_1a - (int)local_1e,0x9ec,(uint)local_18);
  *(int *)(iVar1 + 0x10) = iVar4;
  local_9a._100_4_ = 8;
  local_32 = 0;
  local_2e = 0;
  local_2a = 0;
  pHVar5 = SetWinMetaFileBits(local_c,local_10,(HDC)0x0,(METAFILEPICT *)(local_9a + 100));
  *(HENHMETAFILE *)(iVar1 + 8) = pHVar5;
  if (pHVar5 == (HENHMETAFILE)0x0) {
    FUN_004371c0();
  }
  GetEnhMetaFileHeader(*(HENHMETAFILE *)(iVar1 + 8),100,(LPENHMETAHEADER)local_9a);
  local_9a._100_4_ = 8;
  local_32 = local_9a._32_4_;
  local_2e = local_9a._36_4_;
  local_2a = 0;
  DeleteEnhMetaFile(*(HENHMETAFILE *)(iVar1 + 8));
  pHVar5 = SetWinMetaFileBits(local_c,local_10,(HDC)0x0,(METAFILEPICT *)(local_9a + 100));
  *(HENHMETAFILE *)(iVar1 + 8) = pHVar5;
  if (pHVar5 == (HENHMETAFILE)0x0) {
    FUN_004371c0();
  }
  puVar2 = puStack_ac;
  *(undefined1 *)(param_1 + 0x2c) = 0;
  *in_FS_OFFSET = uStack_b4;
  puStack_ac = &LAB_00439dc2;
  puStack_b0 = (undefined1 *)0x439dba;
  FUN_00402f10(local_10,local_c,puVar2);
  return;
}

