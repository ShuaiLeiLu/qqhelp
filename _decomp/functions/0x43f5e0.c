// rea decompile_all
// name: FUN_0043f5e0
// address: 0x43f5e0
// body: available
// range: 0x43f5e0-0x43f6e0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43f5fe (push 0x43f6e1 followed by fs-segment stack chaining); handler 0x43f6e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043f5e0(int param_1,int *param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_0043f6e1;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_3;
  iVar3 = FUN_0043f530(PTR_DAT_0043f250,1,param_2);
  *(undefined4 *)(iVar3 + 8) = *(undefined4 *)(param_1 + 0x1c);
  FUN_0043dedc(*(int *)(param_1 + 0x10),*(undefined4 *)(*(int *)(param_1 + 0x10) + 8),iVar3);
  (**(code **)(*param_2 + 0x24))(param_2,*(undefined4 *)(iVar3 + 8));
  uVar4 = FUN_00407300(&local_c);
  cVar2 = FUN_00414350(param_2,&DAT_0043f6f0,uVar4);
  if (cVar2 != '\0') {
    iVar3 = FUN_0043f530(PTR_DAT_0043f250,1,local_c);
    *(undefined4 *)(iVar3 + 8) = *(undefined4 *)(param_1 + 0x1c);
    FUN_0043dedc(*(int *)(param_1 + 0x14),*(undefined4 *)(*(int *)(param_1 + 0x14) + 8),iVar3);
  }
  uVar4 = FUN_00407300(&local_10);
  cVar2 = FUN_00414350(param_2,&DAT_0043f6f0,uVar4);
  if (cVar2 != '\0') {
    iVar3 = FUN_0043f530(PTR_DAT_0043f250,1,local_10);
    *(undefined4 *)(iVar3 + 8) = *(undefined4 *)(param_1 + 0x1c);
    FUN_0043dedc(*(int *)(param_1 + 0x18),*(undefined4 *)(*(int *)(param_1 + 0x18) + 8),iVar3);
  }
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 1;
  if (param_1 != 0) {
    param_1 = param_1 + 8;
  }
  FUN_00407344(local_8,param_1,&DAT_0043f6f0);
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0043f6e8;
  puStack_24 = (undefined1 *)0x43f6d8;
  FUN_00407300(&local_10,uStack_28,puVar1);
  puStack_24 = (undefined1 *)0x43f6e0;
  FUN_00407300(&local_c);
  return;
}

