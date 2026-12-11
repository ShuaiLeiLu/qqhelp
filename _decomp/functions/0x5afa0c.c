// rea decompile_all
// name: FUN_005afa0c
// address: 0x5afa0c
// body: available
// range: 0x5afa0c-0x5afb18 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5afa29 (push 0x5afb19 followed by fs-segment stack chaining); handler 0x5afb19 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005afa0c(int param_1,int *param_2)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_005afb19;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = *(int **)(param_1 + 0x90);
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != local_8) {
    iVar1 = *(int *)(param_1 + 0x8c);
    puVar2 = (undefined1 *)((int)register0x00000010 + -4);
    if ((((param_2 != (int *)0x0) &&
         (puVar2 = (undefined1 *)((int)register0x00000010 + -4), iVar1 != 0)) &&
        (puVar2 = (undefined1 *)((int)register0x00000010 + -4), param_2[0x27] != 0)) &&
       (puVar2 = (undefined1 *)((int)register0x00000010 + -4), iVar1 != param_2[0x27])) {
      FUN_004077e0(PTR_PTR_00787734,&local_c);
      FUN_00594e4c(PTR_PTR_00594a40,1,local_c);
      FUN_00404c50();
      puVar2 = puStack_1c;
    }
    puStack_1c = puVar2;
    if (*(char *)(param_1 + 0x98) != '\0') {
      if (local_8 != (int *)0x0) {
        *(undefined4 *)(param_1 + 0x90) = 0;
        FUN_0059ab38(&local_8);
      }
      *(undefined1 *)(param_1 + 0x98) = 0;
    }
    *(undefined4 *)(param_1 + 0xa8) = 0;
    if (local_8 != (int *)0x0) {
      FUN_005a44b0(local_8,0);
      FUN_004325c8(local_8,param_1);
    }
    if (param_2 != (int *)0x0) {
      FUN_00432398(param_2,param_1);
      FUN_005a44b0(param_2,param_1);
      if (iVar1 != 0) {
        (**(code **)(*param_2 + 0x54))(param_2,iVar1);
      }
      cVar3 = FUN_00404544(param_2,PTR_PTR_005ae31c);
      if (cVar3 != '\0') {
        *(int **)(param_1 + 0xa8) = param_2;
      }
    }
    *(int **)(param_1 + 0x90) = param_2;
    puVar2 = puStack_1c;
  }
  puStack_1c = puVar2;
  puVar2 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005afb20;
  puStack_20 = (undefined1 *)0x5afb18;
  FUN_004052dc(&local_c,uStack_24,puVar2);
  return;
}

