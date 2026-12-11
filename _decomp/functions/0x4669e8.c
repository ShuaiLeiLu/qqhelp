// rea decompile_all
// name: FUN_004669e8
// address: 0x4669e8
// body: available
// range: 0x4669e8-0x466adf inclusive
// range: 0x466ae7-0x466aec inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x466a13 (push 0x466ae0 followed by fs-segment stack chaining); handler 0x466ae0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004669e8(int *param_1,undefined4 param_2)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if ((char)param_1[0x1a] != '\0') {
    return;
  }
  *(undefined1 *)(param_1 + 0x1a) = 1;
  puStack_1c = &LAB_00466ae0;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((char)param_2 != *(char *)((int)param_1 + 0x69)) {
    iVar4 = *(int *)(param_1[0x14] + 8);
    if (-1 < iVar4 + -1) {
      iVar3 = 0;
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      do {
        piVar2 = (int *)FUN_00404568(*(undefined4 *)(*(int *)(param_1[0x14] + 4) + iVar3 * 4),
                                     PTR_LAB_0046610c);
        if (piVar2 != (int *)0x0) {
          (**(code **)(*piVar2 + 0x50))(piVar2,param_2);
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *(char *)((int)param_1 + 0x69) = (char)param_2;
    if ((0 < param_1[0x1b]) && (*(char *)((int)param_1 + 0x69) != '\0')) {
      iVar4 = FUN_00466540(param_1[0x17]);
      if (-1 < iVar4 + -1) {
        iVar3 = 0;
        do {
          piVar2 = (int *)FUN_0046652c(param_1[0x17],iVar3);
          if (piVar2 != param_1) {
            cVar1 = FUN_00404544(piVar2,PTR_PTR_00466004);
            if ((cVar1 != '\0') && (piVar2[0x1b] == param_1[0x1b])) {
              FUN_004669e8(piVar2,0);
            }
          }
          iVar3 = iVar3 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
    (**(code **)(*param_1 + 0x30))();
  }
  *in_FS_OFFSET = uStack_20;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  return;
}

