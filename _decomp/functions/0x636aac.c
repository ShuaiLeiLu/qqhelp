// rea decompile_all
// name: FUN_00636aac
// address: 0x636aac
// body: available
// range: 0x636aac-0x636b7d inclusive
// range: 0x636ba8-0x636bd1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x636ac9 (push 0x636bd2 followed by fs-segment stack chaining); handler 0x636bd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x636af9 (push 0x636ba1 followed by fs-segment stack chaining); handler 0x636ba1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x636b1b (push 0x636b7e followed by fs-segment stack chaining); handler 0x636b7e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00636aac(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = 5;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  puStack_18 = &LAB_00636bd2;
  local_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  if (*(int *)(param_1 + 100) == 0) {
    puStack_20 = (undefined1 *)0x636bb1;
    FUN_006374f4(param_1,0);
    *in_FS_OFFSET = local_1c;
    puStack_14 = &LAB_00636bd9;
    puStack_18 = (undefined1 *)0x636bd1;
    FUN_00405f54(&local_2c,PTR_DAT_00401160,2);
    return;
  }
  puStack_20 = (undefined1 *)0x636adc;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0063f670();
  puStack_20 = (undefined1 *)0x636ae8;
  FUN_006374f4(param_1,1);
  iVar2 = *(int *)(param_1 + 100);
  puStack_24 = &LAB_00636ba1;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_2c = (undefined1 *)0x636b03;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00636874(param_1);
  local_2c = (undefined1 *)0x636b08;
  FUN_0063535c();
  local_2c = (undefined1 *)0x636b10;
  FUN_00641008(iVar2);
  puStack_30 = &LAB_00636b7e;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00641ae4(iVar2);
  while (puVar1 = local_2c, *(char *)(iVar2 + 0xa1) == '\0') {
    FUN_00640458(iVar2,*(undefined4 *)(param_1 + 0x70),&local_1c);
    FUN_00640458(iVar2,*(undefined4 *)(param_1 + 0x6c),&local_2c);
    FUN_0063531c(*(undefined4 *)(param_1 + 0x78),&local_2c,&local_1c);
    FUN_00641d64(iVar2);
  }
  *in_FS_OFFSET = uStack_34;
  local_2c = &LAB_00636b85;
  puStack_30 = (undefined1 *)0x636b7d;
  FUN_00641028(iVar2,uStack_34,puVar1);
  return;
}

