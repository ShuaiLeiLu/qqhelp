// rea decompile_all
// name: FUN_00449b3c
// address: 0x449b3c
// body: available
// range: 0x449b3c-0x449bc8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x449b53 (push 0x449bc9 followed by fs-segment stack chaining); handler 0x449bc9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00449b3c(int *param_1,int param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_00449bc9;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_1[0x5a] != 0) {
    cVar3 = (**(code **)(*param_1 + 0x50))();
    puVar2 = puStack_18;
    if ((cVar3 != '\0') && ((char)param_1[0x5c] != '\0')) {
      FUN_0045a1b0(param_1,&local_8);
      cVar3 = FUN_004719a0(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 4)),local_8);
      puVar2 = puStack_18;
      if (cVar3 != '\0') {
        piVar1 = (int *)param_1[0x5a];
        cVar3 = FUN_004045b4(piVar1);
        puVar2 = puStack_18;
        if (cVar3 != '\0') {
          (**(code **)(*piVar1 + 0xc4))();
          *(undefined4 *)(param_2 + 0xc) = 1;
          puVar2 = puStack_18;
        }
      }
    }
  }
  puStack_18 = puVar2;
  puVar2 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00449bd0;
  puStack_1c = (undefined1 *)0x449bc8;
  FUN_004052dc(&local_8,uStack_20,puVar2);
  return;
}

