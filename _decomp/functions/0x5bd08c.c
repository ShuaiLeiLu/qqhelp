// rea decompile_all
// name: FUN_005bd08c
// address: 0x5bd08c
// body: available
// range: 0x5bd08c-0x5bd1b9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5bd0b3 (push 0x5bd1ba followed by fs-segment stack chaining); handler 0x5bd1ba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005bd08c(int param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  char *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (char *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_005bd1ba;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_3;
  FUN_0059a408(param_2,&local_c);
  iVar2 = FUN_0040559c(local_c);
  if (iVar2 == 0) {
    if (param_4 != '\0') {
      FUN_004077e0(PTR_PTR_00787628,&local_14);
      FUN_00594e4c(PTR_PTR_00594a40,1,local_14);
      FUN_00404c50();
    }
  }
  else {
    FUN_0059a408(local_8,&local_10);
    iVar2 = FUN_0040559c(local_10);
    if (iVar2 == 0) {
      if (param_4 != '\0') {
        FUN_004077e0(PTR_PTR_00787020,&local_18);
        FUN_00594e4c(PTR_PTR_00594a40,1,local_18);
        FUN_00404c50();
      }
    }
    else {
      if (*local_c != '.') {
        FUN_004055e8(&local_c,&LAB_005bd1d4,local_c);
      }
      iVar2 = (**(code **)(**(int **)(param_1 + 0x14) + 0x54))(*(int **)(param_1 + 0x14),local_c);
      if (iVar2 == -1) {
        (**(code **)(**(int **)(param_1 + 0x14) + 0x38))(*(int **)(param_1 + 0x14),local_c);
        (**(code **)(**(int **)(param_1 + 0x10) + 0x38))(*(int **)(param_1 + 0x10),local_10);
      }
      else if (param_4 != '\0') {
        FUN_004077e0(PTR_PTR_00786d04,&local_1c);
        FUN_00594e4c(PTR_PTR_00594a40,1,local_1c);
        FUN_00404c50();
      }
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_005bd1c1;
  puStack_30 = (undefined1 *)0x5bd1b9;
  FUN_00405300(&local_1c,5,puVar1);
  return;
}

