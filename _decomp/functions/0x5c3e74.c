// rea decompile_all
// name: FUN_005c3e74
// address: 0x5c3e74
// body: available
// range: 0x5c3e74-0x5c40ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c3e9c (push 0x5c40ac followed by fs-segment stack chaining); handler 0x5c40ac lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c3e74(int param_1,byte param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined *local_20;
  char *local_1c;
  undefined *local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  byte local_5;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  puStack_34 = &LAB_005c40ac;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = param_2;
  if (*(int *)(param_1 + 8) == 0) {
    FUN_004077e0(PTR_PTR_00786ee8,&local_10);
    FUN_00594e4c(PTR_PTR_005c3760,1,local_10);
    FUN_00404c50();
    puVar1 = puStack_30;
  }
  puStack_30 = puVar1;
  if (*(int *)(param_1 + 0x18) == 0) {
    FUN_004077e0(PTR_PTR_00786a4c,&local_14);
    FUN_00594e4c(PTR_PTR_005c3760,1,local_14);
    FUN_00404c50();
  }
  FUN_004055e8(&local_c,*(undefined4 *)(param_1 + 8),&DAT_005c40c4);
  if ((*(int *)(param_1 + 0x20) != 0) && ((local_5 & 1) != 0)) {
    FUN_004055a4(&local_c,*(undefined4 *)(param_1 + 0x20));
    if (*(int *)(param_1 + 0x24) != 0) {
      FUN_0040565c(&local_c,3);
    }
    FUN_004055a4(&local_c,&DAT_005c40dc);
  }
  if (*(char *)(param_1 + 0x2c) == '\x01') {
    FUN_0040565c(&local_c,4);
  }
  else {
    FUN_004055a4(&local_c,*(undefined4 *)(param_1 + 0x18));
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    local_20 = &DAT_005c4100;
    local_1c = s_HTTPS_005c4110;
    local_18 = &DAT_005c4120;
    iVar2 = FUN_0059766c(*(undefined4 *)(param_1 + 8),&local_20,2,0);
    bVar3 = iVar2 == 1;
    if (iVar2 == 0) {
      FUN_004056e8(*(undefined4 *)(param_1 + 0x10),&DAT_005c412c);
      if (!bVar3) {
        FUN_0040565c(&local_c,3);
      }
    }
    else if (bVar3) {
      FUN_004056e8(*(undefined4 *)(param_1 + 0x10),&DAT_005c4138);
      if (!bVar3) {
        FUN_0040565c(&local_c,3);
      }
    }
    else {
      bVar3 = iVar2 == 2;
      if (bVar3) {
        FUN_004056e8(*(undefined4 *)(param_1 + 0x10),&DAT_005c4144);
        if (!bVar3) {
          FUN_0040565c(&local_c,3);
        }
      }
      else {
        FUN_0040565c(&local_c,3);
      }
    }
  }
  FUN_005c4154(param_1,&local_24);
  FUN_004055a4(&local_c,local_24);
  if ((*(int *)(param_1 + 0x1c) != 0) && ((local_5 & 2) != 0)) {
    FUN_0040565c(&local_c,3);
  }
  FUN_00405330(param_3,local_c);
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005c40b3;
  puStack_34 = (undefined1 *)0x5c409e;
  FUN_004052dc(&local_24,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x5c40ab;
  FUN_00405300(&local_14,3);
  return;
}

