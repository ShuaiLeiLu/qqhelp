// rea decompile_all
// name: FUN_0062704c
// address: 0x62704c
// body: available
// range: 0x62704c-0x627115 inclusive
// range: 0x62711d-0x627121 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62706a (push 0x627116 followed by fs-segment stack chaining); handler 0x627116 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062704c(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x62705f;
  FUN_00626b4c(param_1);
  puStack_18 = &LAB_00627116;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(HANDLE *)(param_1 + 0x2c) != (HANDLE)0x0) {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    iVar2 = WSACancelAsyncRequest(*(HANDLE *)(param_1 + 0x2c));
    FUN_00626598(iVar2,s_WSACancelASyncRequest_0062712c);
  }
  *(undefined4 *)(param_1 + 0x2c) = 0;
  if ((param_2 == -1) || (param_2 != *(int *)(param_1 + 4))) {
    FUN_00404cfc();
    return;
  }
  FUN_004045b4(param_1,param_1,3);
  iVar2 = closesocket(*(SOCKET *)(param_1 + 4));
  FUN_00626598(iVar2,s_closesocket_0062714c);
  *(undefined4 *)(param_1 + 4) = 0xffffffff;
  *(undefined2 *)(param_1 + 0x18) = 2;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined2 *)(param_1 + 0x1a) = 0;
  *(undefined1 *)(param_1 + 8) = 0;
  FUN_00414340(param_1 + 0xc);
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = (undefined1 *)0x62711d;
  puStack_18 = (undefined1 *)0x627115;
  FUN_00626b58(param_1,uStack_1c,puVar1);
  return;
}

