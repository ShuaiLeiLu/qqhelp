// rea decompile_all
// name: FUN_0061e06c
// address: 0x61e06c
// body: available
// range: 0x61e06c-0x61e17e inclusive
// range: 0x61e1a5-0x61e1d8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61e086 (push 0x61e1d9 followed by fs-segment stack chaining); handler 0x61e1d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61e0cc (push 0x61e17f followed by fs-segment stack chaining); handler 0x61e17f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061e06c(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int *in_FS_OFFSET;
  int iStack_3c;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_0061e1d9;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  puStack_30 = (undefined1 *)0x61e091;
  local_8 = param_1;
  FUN_0061e3a4(param_1);
  puStack_30 = (undefined1 *)0x61e099;
  FUN_0061e430(local_8);
  puStack_30 = (undefined1 *)0x61e0a1;
  FUN_0061e594(local_8);
  if (*(int *)(local_8 + 0x3c) != 0) {
    puStack_30 = (undefined1 *)0x61e0b2;
    FUN_0061dc24(local_8);
  }
  puStack_30 = (undefined1 *)0x0;
  puStack_34 = (undefined1 *)0x0;
  iStack_38 = 0x61e0c1;
  FUN_0042bb4c(*(undefined4 *)(local_8 + 0x1c));
  puStack_34 = &LAB_0061e17f;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  if (*(char *)(local_8 + 0x18) == '\0') {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    iVar3 = (**(code **)(**(int **)(local_8 + 0x30) + 0x14))();
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        puStack_34 = (undefined1 *)0x61e11d;
        FUN_0042b2e4(*(undefined4 *)(local_8 + 0x30),iVar4,&local_c);
        if (local_c != 0) {
          uVar1 = *(undefined4 *)(local_8 + 0x30);
          puStack_34 = (undefined1 *)0x61e135;
          FUN_0042b2e4(uVar1,iVar4,&local_14);
          puStack_34 = (undefined1 *)0x61e143;
          FUN_0061e44c(local_8,local_14,&local_10);
          puStack_34 = (undefined1 *)0x61e14f;
          FUN_0042b374(uVar1,iVar4,local_10);
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    puStack_34 = *(undefined1 **)(local_8 + 0x1c);
    iStack_38 = 0;
    iStack_3c = 0;
    FUN_005e0c84(*(undefined4 *)(local_8 + 0x10),*(undefined4 *)(local_8 + 0x38),
                 *(undefined4 *)(local_8 + 0x30));
  }
  else {
    iStack_3c = *(int *)(local_8 + 0x1c);
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005e3628(*(undefined4 *)(local_8 + 0x10),*(undefined4 *)(local_8 + 0x38),
                 *(undefined4 *)(local_8 + 0x34));
  }
  puVar2 = puStack_34;
  *in_FS_OFFSET = iStack_3c;
  if (*(int *)(local_8 + 0x3c) != 0) {
    puStack_34 = (undefined1 *)0x61e1b6;
    FUN_0061de00(local_8,iStack_3c,puVar2);
  }
  puStack_34 = (undefined1 *)0x61e1be;
  FUN_0061e1e8(local_8);
  puVar2 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_0061e1e0;
  iStack_2c = 0x61e1d8;
  FUN_00405300(&local_14,3,puVar2);
  return;
}

