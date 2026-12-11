// rea decompile_all
// name: FUN_0055e560
// address: 0x55e560
// body: available
// range: 0x55e560-0x55e5f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55e580 (push 0x55e5f8 followed by fs-segment stack chaining); handler 0x55e5f8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055e560(int param_1,char param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  int local_10;
  undefined4 *local_c;
  char local_5;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_24 = &LAB_0055e5f8;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar3 = 0;
  local_c = (undefined4 *)PTR_LAB_00786670;
  local_5 = param_2;
  do {
    if (local_5 == '\0') {
      FUN_005693ec(*(undefined4 *)(param_1 + 0x78),iVar3,&local_10);
      if (local_10 == 0) goto LAB_0055e5a6;
    }
    else {
LAB_0055e5a6:
      FUN_0056958c(*(undefined4 *)(param_1 + 0x78),iVar3,*local_c);
    }
    FUN_005693ec(*(undefined4 *)(param_1 + 0x78),iVar3,&local_14);
    piVar1 = *(int **)(*(int *)(param_1 + 0x7aac) + iVar3 * 4);
    (**(code **)(*piVar1 + 0x2c))(piVar1,local_14);
    puVar2 = puStack_20;
    iVar3 = iVar3 + 1;
    local_c = local_c + 1;
    if (iVar3 == 0x17) {
      *in_FS_OFFSET = uStack_28;
      puStack_20 = &LAB_0055e5ff;
      puStack_24 = (undefined1 *)0x55e5f7;
      FUN_00405300(&local_14,2,puVar2);
      return;
    }
  } while( true );
}

