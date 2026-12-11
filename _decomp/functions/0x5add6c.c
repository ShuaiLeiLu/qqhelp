// rea decompile_all
// name: FUN_005add6c
// address: 0x5add6c
// body: available
// range: 0x5add6c-0x5aded9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5add90 (push 0x5adeda followed by fs-segment stack chaining); handler 0x5adeda lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005add6c(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined1 *param_5,undefined2 *param_6)

{
  byte bVar1;
  undefined1 *puVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined2 local_1c [8];
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)(local_1c + 0xc);
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  puStack_3c = &LAB_005adeda;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = param_3;
  iVar4 = FUN_00406858(param_2);
  if (4 < iVar4) {
    if (*(char *)(param_2 + 3) == '\x01') {
      iVar4 = 8;
      FUN_00599a34(param_2,4,&local_20);
      FUN_00405330(local_8,local_20);
      *param_5 = 0;
    }
    else if (*(char *)(param_2 + 3) == '\x03') {
      bVar1 = *(byte *)(param_2 + 4);
      iVar4 = bVar1 + 4;
      iVar5 = FUN_00406858(param_2);
      if (iVar5 < (int)(bVar1 + 9)) goto LAB_005adebf;
      FUN_00599b78(param_2,5,*(undefined1 *)(param_2 + 4),&local_24,0,0);
      FUN_00405330(local_8,local_24);
    }
    else {
      iVar4 = 0x14;
      FUN_00599aec(param_2,local_1c,5);
      local_c = 8;
      puVar6 = local_1c;
      do {
        uVar3 = (**(code **)(**(int **)PTR_DAT_007874fc + 0x54))(*(int **)PTR_DAT_007874fc,*puVar6);
        *puVar6 = uVar3;
        puVar6 = puVar6 + 1;
        local_c = local_c + -1;
      } while (local_c != 0);
      FUN_00597f04(local_1c,&local_28);
      FUN_00405330(local_8,local_28);
      *param_5 = 1;
    }
    *param_6 = CONCAT11(*(undefined1 *)(param_2 + iVar4),*(undefined1 *)(param_2 + 1 + iVar4));
    iVar4 = iVar4 + 2;
    iVar5 = FUN_00406858(param_2);
    FUN_00406a34(param_4,PTR_DAT_005952f4,1,iVar5 - iVar4);
    uVar7 = 0;
    iVar5 = FUN_00406858(param_2);
    FUN_00597850(param_2,iVar4,param_4,iVar5 - iVar4,uVar7);
  }
LAB_005adebf:
  puVar2 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_005adee1;
  puStack_3c = (undefined1 *)0x5aded9;
  FUN_00405300(&local_28,3,puVar2);
  return;
}

