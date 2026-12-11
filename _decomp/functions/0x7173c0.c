// rea decompile_all
// name: FUN_007173c0
// address: 0x7173c0
// body: available
// range: 0x7173c0-0x7174a1 inclusive
// range: 0x7174ac-0x7174b5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x717404 (push 0x7174a2 followed by fs-segment stack chaining); handler 0x7174a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_007173c0(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 local_9;
  undefined1 local_8 [4];
  
  puStack_1c = (undefined1 *)0x7173e6;
  iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_Work_007174bc);
  if (extraout_EDX == 0 && iVar2 == 0) {
    puStack_20 = &LAB_007174a2;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = local_8 + 4;
    if ((*(char *)(param_1 + 0x154) == '\0') &&
       (iVar2 = *(int *)(*(int *)PTR_DAT_007876d8 + 8), puStack_1c = local_8 + 4, -1 < iVar2 + -1))
    {
      iVar4 = 0;
      puStack_1c = local_8 + 4;
      do {
        iVar3 = FUN_00428d5c(*(undefined4 *)PTR_DAT_007876d8,iVar4);
        if (*(int *)(iVar3 + 0x1c) == param_2) {
          iVar3 = FUN_00428d5c(*(undefined4 *)PTR_DAT_007876d8,iVar4);
          cVar1 = FUN_00716f94(param_1,*(undefined4 *)(iVar3 + 0x18),0);
          if (cVar1 != '\0') {
            FUN_006d28f8(PTR_DAT_006cc754,&LAB_007174e4,0);
            *in_FS_OFFSET = uStack_24;
            return 1;
          }
        }
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
    local_9 = 0;
    *in_FS_OFFSET = uStack_24;
  }
  else {
    local_9 = 1;
  }
  return local_9;
}

