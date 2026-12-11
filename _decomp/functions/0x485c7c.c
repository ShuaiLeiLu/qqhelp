// rea decompile_all
// name: FUN_00485c7c
// address: 0x485c7c
// body: available
// range: 0x485c7c-0x485d04 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x485c92 (push 0x485d05 followed by fs-segment stack chaining); handler 0x485d05 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00485c7c(int *param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_00485d05;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0045a1b0(param_1,&local_8);
  cVar2 = FUN_004719a0(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 4)),local_8);
  if (cVar2 != '\0') {
    cVar2 = (**(code **)(*param_1 + 0x50))();
    if ((((cVar2 != '\0') && (*(char *)((int)param_1 + 0x57) != '\0')) && (param_1[0xc] != 0)) &&
       (*(char *)(param_1[0xc] + 0x1a6) != '\0')) {
      FUN_004045b4(param_1);
      *(undefined4 *)(param_2 + 0xc) = 1;
      goto LAB_00485cef;
    }
  }
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
LAB_00485cef:
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00485d0c;
  puStack_18 = (undefined1 *)0x485d04;
  FUN_004052dc(&local_8,uStack_1c,puVar1);
  return;
}

