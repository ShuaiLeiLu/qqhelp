// rea decompile_all
// name: FUN_0042c024
// address: 0x42c024
// body: available
// range: 0x42c024-0x42c14c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42c05c (push 0x42c14d followed by fs-segment stack chaining); handler 0x42c14d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c024(int param_1,char param_2,undefined4 param_3,undefined4 param_4,short param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  DWORD DVar3;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined1 local_5;
  
  local_24 = 0;
  local_28 = 0;
  local_1c = 0;
  local_20 = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_48 = (undefined1 *)0x42c047;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_4c = &LAB_0042c14d;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  if (param_5 == -1) {
    puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
    uVar2 = FUN_0040d6e4(param_3,param_4);
    FUN_0042bf1c(param_1,0,uVar2);
    if (*(int *)(param_1 + 4) < 0) {
      FUN_0040dbd0(param_3,&local_1c);
      local_18 = local_1c;
      local_14 = 0xb;
      DVar3 = GetLastError();
      FUN_00411c98(DVar3,&local_20);
      local_10 = local_20;
      local_c = 0xb;
      FUN_004125d8(PTR_DAT_00425c44,1,PTR_PTR_00787758,1,&local_18);
      FUN_00404c50();
    }
  }
  else {
    puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
    uVar2 = FUN_0040d668(param_3,param_5);
    FUN_0042bf1c(param_1,0,uVar2);
    if (*(int *)(param_1 + 4) < 0) {
      FUN_0040dbd0(param_3,&local_24);
      local_18 = local_24;
      local_14 = 0xb;
      DVar3 = GetLastError();
      FUN_00411c98(DVar3,&local_28);
      local_10 = local_28;
      local_c = 0xb;
      FUN_004125d8(PTR_DAT_00425ca0,1,PTR_PTR_0078644c,1,&local_18);
      FUN_00404c50();
    }
  }
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_0042c154;
  puStack_4c = (undefined1 *)0x42c14c;
  FUN_00405300(&local_28,4,puVar1);
  return;
}

