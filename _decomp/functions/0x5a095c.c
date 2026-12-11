// rea decompile_all
// name: FUN_005a095c
// address: 0x5a095c
// body: available
// range: 0x5a095c-0x5a0a63 inclusive
// range: 0x5a0a6b-0x5a0a85 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0979 (push 0x5a0a86 followed by fs-segment stack chaining); handler 0x5a0a86 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0991 (push 0x5a0a64 followed by fs-segment stack chaining); handler 0x5a0a64 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a095c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  DWORD dwErrCode;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_18 = 0;
  puStack_28 = &LAB_005a0a86;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_34 = &LAB_005a0a64;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  do {
    dwErrCode = (*DAT_0077f7bc)();
    if (dwErrCode == 0) {
      if (local_8 != 0) {
        if (*local_c != 0) {
          local_10 = local_c + 1;
          iVar2 = *local_c;
          do {
            FUN_0059f2a8(*(undefined4 *)(param_4 + -4),local_10 + 2,0,&local_14);
            puVar3 = &local_18;
            FUN_0059f2a8(*(undefined4 *)(param_4 + -4),local_10,0,puVar3,local_14);
            FUN_0059a910(param_1,local_18,puVar3);
            local_10 = local_10 + 6;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        puVar1 = puStack_30;
        *in_FS_OFFSET = uStack_38;
        puStack_30 = (undefined1 *)0x5a0a6b;
        puStack_34 = (undefined1 *)0x5a0a63;
        FUN_00402f10(local_c,uStack_38,puVar1);
        return;
      }
      FUN_00404cfc();
LAB_005a0a6b:
      puVar1 = puStack_24;
      *in_FS_OFFSET = uStack_2c;
      puStack_24 = &LAB_005a0a8d;
      puStack_28 = (undefined1 *)0x5a0a85;
      FUN_00405300(&local_18,2,puVar1);
      return;
    }
    if (dwErrCode == 0x32) {
      FUN_00404cfc();
      goto LAB_005a0a6b;
    }
    if (dwErrCode == 0x7a) {
      FUN_00402f30(&local_c,local_8);
    }
    else {
      SetLastError(dwErrCode);
      FUN_00597568();
    }
  } while( true );
}

