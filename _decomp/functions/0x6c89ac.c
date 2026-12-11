// rea decompile_all
// name: FUN_006c89ac
// address: 0x6c89ac
// body: available
// range: 0x6c89ac-0x6c8a55 inclusive
// range: 0x6c8a60-0x6c8a8d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c89c9 (push 0x6c8a8e followed by fs-segment stack chaining); handler 0x6c8a8e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c89d7 (push 0x6c8a56 followed by fs-segment stack chaining); handler 0x6c8a56 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c89ac(undefined4 param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  local_18 = 0;
  puStack_2c = &LAB_006c8a8e;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &LAB_006c8a56;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  iVar4 = 0;
  local_8 = param_1;
  do {
    FUN_00582c80(100);
    iVar4 = iVar4 + 1;
    uVar2 = FUN_004059e8(&local_c);
    uVar3 = FUN_00407300(&local_10);
    FUN_006225d8(local_8,0xcb,&local_18,uVar3,uVar2);
    FUN_00407344(&local_14,local_18,&DAT_006c8a9c);
    (**(code **)(*local_14 + 0x24))();
    FUN_00407410();
    (**(code **)(*local_10 + 0xe8))();
    FUN_00407410();
    FUN_00405564(param_2,local_c);
    puVar1 = puStack_28;
    if (*param_2 != 0) break;
  } while (iVar4 < 0x15);
  *in_FS_OFFSET = uStack_3c;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_006c8a95;
  puStack_2c = (undefined1 *)0x6c8a75;
  FUN_00407300(&local_18,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x6c8a7d;
  FUN_00407300(&local_14);
  puStack_2c = (undefined1 *)0x6c8a85;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x6c8a8d;
  FUN_004059e8(&local_c);
  return;
}

