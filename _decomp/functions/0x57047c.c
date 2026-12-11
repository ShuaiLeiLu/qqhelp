// rea decompile_all
// name: FUN_0057047c
// address: 0x57047c
// body: available
// range: 0x57047c-0x5705b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x57048f (push 0x5705b7 followed by fs-segment stack chaining); handler 0x5705b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057047c(int param_1,char param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_14 = &LAB_005705b7;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != *(char *)(param_1 + 0x19)) {
    if (param_2 == '\0') {
      puVar1 = (undefined1 *)((int)register0x00000010 + -4);
      if (*(int *)(param_1 + 0x1c) != 0) {
        FUN_00414340(param_1 + 0x1c);
        puVar1 = puStack_10;
      }
      puStack_10 = puVar1;
      *(undefined1 *)(param_1 + 0x19) = 0;
      puVar1 = puStack_10;
    }
    else {
      *(undefined1 *)(param_1 + 0x19) = 1;
      puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
      if (*(int *)(param_1 + 0x1c) == 0) {
        puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
        uVar3 = FUN_0056af6c(PTR_PTR_0056a414,1,*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x44),
                             param_1);
        *(undefined4 *)(param_1 + 0x1c) = uVar3;
      }
      FUN_0045a0d0(*(undefined4 *)(param_1 + 0x1c),0);
      (**(code **)(**(int **)(param_1 + 0x1c) + 0x68))
                (*(int **)(param_1 + 0x1c),
                 *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x44) + 0x30));
      FUN_00449a20(*(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x44))
      ;
      FUN_005706b0(param_1);
      FUN_004055e8(&local_8,*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x44) + 8),
                   s_Label_005705cc);
      (**(code **)(**(int **)(param_1 + 0x1c) + 0x18))(*(int **)(param_1 + 0x1c),local_8);
      if (*(int *)(param_1 + 8) == 0) {
        FUN_00405330(param_1 + 8,*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x44) + 8));
      }
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(param_1 + 8));
      if ((*(char *)(*(int *)(*(int *)(param_1 + 0x20) + 0x44) + 0x57) == '\0') &&
         ((*(byte *)(*(int *)(param_1 + 0x1c) + 0x1c) & 0x10) == 0)) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
      FUN_0045a0d0(*(undefined4 *)(param_1 + 0x1c),uVar3);
      cVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x20) + 0x44) + 0x50))();
      if ((cVar2 == '\0') && (*(char *)(param_1 + 0x18) == '\0')) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
      (**(code **)(**(int **)(param_1 + 0x1c) + 100))(*(int **)(param_1 + 0x1c),uVar3);
      (**(code **)(**(int **)(param_1 + 0x1c) + 0x5c))(*(int **)(param_1 + 0x1c),1);
      FUN_005700b0(param_1);
      puVar1 = puStack_10;
    }
  }
  puStack_10 = puVar1;
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_005705be;
  puStack_14 = (undefined1 *)0x5705b6;
  FUN_004052dc(&local_8,uStack_18,puVar1);
  return;
}

