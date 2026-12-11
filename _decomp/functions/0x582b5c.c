// rea decompile_all
// name: FUN_00582b5c
// address: 0x582b5c
// body: available
// range: 0x582b5c-0x582c6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x582b9f (push 0x582c6f followed by fs-segment stack chaining); handler 0x582c6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00582b5c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 char param_5)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_30 = (undefined1 *)0x582b84;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_30 = (undefined1 *)0x582b8c;
  FUN_0040578c(local_c);
  puStack_30 = (undefined1 *)0x582b94;
  FUN_0040578c(local_10);
  puStack_34 = &LAB_00582c6f;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_4);
  FUN_0040ca88(local_8,&local_20);
  if (local_20 != 0) {
    if (param_5 == '\0') {
      FUN_00405374(&local_14,local_8);
      FUN_00405374(&local_18,local_c);
      FUN_00405374(&local_1c,local_10);
    }
    else {
      FUN_0040c860(local_8,&local_14);
      FUN_0040c860(local_c,&local_18);
      FUN_0040c860(local_10,&local_1c);
    }
    iVar2 = FUN_004058e0(local_18,local_14);
    if (iVar2 != 0) {
      iVar2 = FUN_004058e0(local_18,local_14);
      iVar3 = FUN_0040559c(local_18);
      iVar2 = iVar2 + iVar3;
      iVar3 = FUN_00416cc0(local_1c,local_14,iVar2);
      if ((iVar2 < iVar3) && (0 < iVar3)) {
        FUN_004057fc(local_8,iVar2,iVar3 - iVar2,param_4);
      }
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00582c76;
  puStack_34 = (undefined1 *)0x582c6e;
  FUN_00405300(&local_20,7,puVar1);
  return;
}

