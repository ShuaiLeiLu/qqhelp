// rea decompile_all
// name: FUN_005c2cb0
// address: 0x5c2cb0
// body: available
// range: 0x5c2cb0-0x5c2e5a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c2cd1 (push 0x5c2e5b followed by fs-segment stack chaining); handler 0x5c2e5b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c2cb0(int param_1,undefined4 param_2)

{
  undefined1 **ppuVar1;
  int iVar2;
  int *in_FS_OFFSET;
  undefined4 *puStack_3c;
  undefined4 local_38;
  undefined1 **local_34;
  undefined4 *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = 6;
  do {
    local_8 = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_20 = &LAB_005c2e5b;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = 0x5c2cea;
  FUN_004055e8(&local_8,&DAT_005c2e70,*(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0xc))
  ;
  local_2c = *(undefined4 *)(param_1 + 0x2c);
  local_30 = &local_1c;
  local_34 = (undefined1 **)0x5c2d0a;
  local_28 = param_2;
  FUN_005c06f0(*(undefined4 *)(param_1 + 0x1c),0,*(undefined1 *)(param_1 + 0x30));
  local_34 = (undefined1 **)0x5c2d26;
  FUN_00599008(s__s_Content_Disposition__form_dat_005c2e7c,(int)register0x00000010 + -0x18,1);
  local_34 = (undefined1 **)0x5c2d2e;
  iVar2 = FUN_0040559c(*(undefined4 *)(param_1 + 0xc));
  if (0 < iVar2) {
    local_34 = &local_20;
    local_38 = *(undefined4 *)(param_1 + 0x2c);
    puStack_3c = &local_2c;
    FUN_005c06f0(*(undefined4 *)(param_1 + 0xc),0,*(undefined1 *)(param_1 + 0x30));
    local_28 = local_2c;
    local_24 = CONCAT31(local_24._1_3_,0xb);
    FUN_00599008(s___filename___s__005c2eb4,&local_28,0);
    FUN_004055a4(param_2,local_20);
  }
  FUN_004055a4(param_2,&DAT_005c2ecc);
  iVar2 = FUN_0040559c(*(undefined4 *)(param_1 + 0x14));
  if (0 < iVar2) {
    local_28 = *(undefined4 *)(param_1 + 0x14);
    local_24 = CONCAT31(local_24._1_3_,0xb);
    FUN_00599008(s_Content_Type___s_005c2ed8,&local_28,0,&local_30);
    FUN_004055a4(param_2,local_30);
    iVar2 = FUN_0040559c(*(undefined4 *)(param_1 + 0x10));
    if (0 < iVar2) {
      local_28 = *(undefined4 *)(param_1 + 0x10);
      local_24 = CONCAT31(local_24._1_3_,0xb);
      FUN_00599008(s___charset___s__005c2ef4,&local_28,0,&local_34);
      FUN_004055a4(param_2,local_34);
    }
    FUN_004055a4(param_2,&DAT_005c2ecc);
  }
  iVar2 = FUN_0040559c(*(undefined4 *)(param_1 + 0x18));
  if (0 < iVar2) {
    local_28 = *(undefined4 *)(param_1 + 0x18);
    local_24 = CONCAT31(local_24._1_3_,0xb);
    FUN_00599008(s_Content_Transfer_Encoding___s_005c2f0c,&local_28,0,&local_38);
    FUN_004055a4(param_2,local_38);
  }
  FUN_004055a4(param_2,&DAT_005c2ecc);
  ppuVar1 = local_34;
  *in_FS_OFFSET = (int)puStack_3c;
  local_34 = (undefined1 **)&LAB_005c2e62;
  local_38 = 0x5c2e45;
  FUN_00405300(&local_38,4,ppuVar1);
  local_38 = 0x5c2e52;
  FUN_00405300(&local_20,2);
  local_38 = 0x5c2e5a;
  FUN_004052dc(&local_8);
  return;
}

