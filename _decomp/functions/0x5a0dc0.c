// rea decompile_all
// name: FUN_005a0dc0
// address: 0x5a0dc0
// body: available
// range: 0x5a0dc0-0x5a0eb2 inclusive
// range: 0x5a0eba-0x5a0ecf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0dda (push 0x5a0ed0 followed by fs-segment stack chaining); handler 0x5a0ed0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0dfa (push 0x5a0eb3 followed by fs-segment stack chaining); handler 0x5a0eb3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a0dc0(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  DWORD dwErrCode;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_24 = &LAB_005a0ed0;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = 0x3c00;
  puStack_2c = (undefined1 *)0x5a0dec;
  local_c = (int *)FUN_00402ee0(0x3c00);
  puStack_30 = &LAB_005a0eb3;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  do {
    dwErrCode = (*DAT_0077f7c0)();
    if (dwErrCode == 0) {
      if (local_8 != 0) {
        if (*local_c != 0) {
          local_10 = local_c + 1;
          iVar2 = *local_c;
          do {
            FUN_0059f2a8(*(undefined4 *)(param_4 + -4),local_10,0,&local_14);
            (**(code **)(*param_1 + 0x38))(param_1,local_14);
            local_10 = local_10 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        puVar1 = puStack_2c;
        *in_FS_OFFSET = uStack_34;
        puStack_2c = (undefined1 *)0x5a0eba;
        puStack_30 = (undefined1 *)0x5a0eb2;
        FUN_00402f10(local_c,uStack_34,puVar1);
        return;
      }
      FUN_00404cfc();
LAB_005a0eba:
      puVar1 = puStack_20;
      *in_FS_OFFSET = uStack_28;
      puStack_20 = &LAB_005a0ed7;
      puStack_24 = (undefined1 *)0x5a0ecf;
      FUN_004052dc(&local_14,uStack_28,puVar1);
      return;
    }
    if ((dwErrCode == 0x32) || (dwErrCode == 0xe8)) {
      FUN_00404cfc();
      goto LAB_005a0eba;
    }
    if (dwErrCode == 0xea) {
      FUN_00402f30(&local_c,local_8);
    }
    else {
      SetLastError(dwErrCode);
      FUN_00597568();
    }
  } while( true );
}

