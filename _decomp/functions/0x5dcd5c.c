// rea decompile_all
// name: FUN_005dcd5c
// address: 0x5dcd5c
// body: available
// range: 0x5dcd5c-0x5dce65 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dcd8c (push 0x5dce66 followed by fs-segment stack chaining); handler 0x5dce66 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dcd5c(int param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *local_c;
  undefined4 local_8;
  
  local_8 = (int *)0x0;
  puStack_1c = (undefined1 *)0x5dcd7e;
  local_c = (int *)FUN_005a3ee8(PTR_PTR_005daaf0,1,0);
  puStack_20 = &LAB_005dce66;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0xf4))(local_c,1);
  (**(code **)(*local_c + 0x88))();
  do {
    do {
      do {
        cVar2 = FUN_005c8500(param_3);
        if (cVar2 != '\0') goto LAB_005dce50;
        cVar2 = FUN_005a5228(param_2,0xfa);
      } while (cVar2 == '\0');
      cVar2 = FUN_005c8500(param_3);
    } while (cVar2 != '\0');
    cVar2 = FUN_005a4ea0(local_c[0x36],*(undefined4 *)(param_2 + 0x10));
  } while (cVar2 == '\0');
  FUN_00414340(local_c + 0x45);
  *(undefined1 *)((int)local_c + 0x109) = 1;
  local_c[0x45] = *(int *)(param_1 + 0x90);
  iVar3 = FUN_005de6ec(PTR_DAT_005da9f0,1,param_1);
  local_c[0x46] = iVar3;
  local_c[0x44] = *(int *)(param_1 + 0x94);
  (**(code **)(*local_c + 0x6c))();
  local_8 = local_c;
  local_c = (int *)0x0;
LAB_005dce50:
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005dce6d;
  puStack_20 = (undefined1 *)0x5dce65;
  FUN_00414340(&local_c,uStack_24,puVar1);
  return;
}

