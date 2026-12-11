// rea decompile_all
// name: FUN_0059f2a8
// address: 0x59f2a8
// body: available
// range: 0x59f2a8-0x59f3be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59f2d0 (push 0x59f3bf followed by fs-segment stack chaining); handler 0x59f3bf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059f2a8(int *param_1,undefined2 *param_2,char param_3,undefined4 *param_4)

{
  undefined1 *puVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined2 *local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_0059f3bf;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_c = param_2;
  local_8 = param_1;
  if (param_3 == '\0') {
    FUN_0040d0a8(*(undefined1 *)param_2,&local_10);
    FUN_0040d0a8(*(undefined1 *)((int)local_c + 1),&local_14);
    FUN_0040d0a8(*(undefined1 *)(local_c + 1),&local_18);
    FUN_0040d0a8(*(undefined1 *)((int)local_c + 3),&local_1c);
    FUN_0040565c(param_4,7);
  }
  else if (param_3 == '\x01') {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_4);
    iVar4 = 8;
    puVar3 = local_c;
    do {
      uVar2 = (**(code **)(*local_8 + 0x54))(local_8,*puVar3,*local_8,*param_4);
      FUN_0040d1bc(uVar2,1,&local_20);
      FUN_0040565c(param_4,3);
      puVar3 = puVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    iVar4 = FUN_0040559c(*param_4);
    FUN_00405928(param_4,iVar4 + -1);
  }
  else {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005a2f58(param_1);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0059f3c6;
  puStack_34 = (undefined1 *)0x59f3be;
  FUN_00405300(&local_20,5,puVar1);
  return;
}

