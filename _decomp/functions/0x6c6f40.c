// rea decompile_all
// name: FUN_006c6f40
// address: 0x6c6f40
// body: available
// range: 0x6c6f40-0x6c703b inclusive
// range: 0x6c7046-0x6c7063 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6f5b (push 0x6c708e followed by fs-segment stack chaining); handler 0x6c708e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6fab (push 0x6c7064 followed by fs-segment stack chaining); handler 0x6c7064 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6fb9 (push 0x6c703c followed by fs-segment stack chaining); handler 0x6c703c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c6f40(int param_1)

{
  undefined1 *puVar1;
  LPCSTR lpNewFileName;
  LPCSTR lpExistingFileName;
  undefined4 *in_FS_OFFSET;
  BOOL bFailIfExists;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_006c708e;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6c6f73;
  FUN_004055e8(&local_8,*(undefined4 *)PTR_DAT_00786f54,s_user_dat_006c70a4);
  puStack_38 = (undefined1 *)0x6c6f80;
  FUN_006e9c00(PTR_DAT_006cc700,local_8);
  puStack_38 = (undefined1 *)0x6c6f8c;
  local_c = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_38 = (undefined1 *)0x6c6f9d;
  local_10 = FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  puStack_3c = &LAB_006c7064;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  puStack_48 = &LAB_006c703c;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042bb4c(local_10);
  FUN_0042a4a4(*(undefined4 *)(param_1 + 0x394),&local_14);
  FUN_0042c5a0(local_10,local_14);
  FUN_004a5a54();
  FUN_004055e8(&local_18,local_8,&DAT_006c70b8);
  FUN_0042c228(local_c,local_18);
  bFailIfExists = 0;
  lpNewFileName = (LPCSTR)FUN_0040579c(local_8);
  FUN_004055e8(&local_1c,local_8,&DAT_006c70b8);
  lpExistingFileName = (LPCSTR)FUN_0040579c(local_1c);
  CopyFileA(lpExistingFileName,lpNewFileName,bFailIfExists);
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_4c;
  *in_FS_OFFSET = local_40;
  puStack_38 = &LAB_006c706b;
  puStack_3c = (undefined1 *)0x6c705b;
  FUN_004043ac(local_10,local_40,puVar1);
  puStack_3c = (undefined1 *)0x6c7063;
  FUN_004043ac(local_c);
  return;
}

