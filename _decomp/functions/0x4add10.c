// rea decompile_all
// name: FUN_004add10
// address: 0x4add10
// body: available
// range: 0x4add10-0x4ade0c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4add31 (push 0x4ade0d followed by fs-segment stack chaining); handler 0x4ade0d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004add10(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x4add26;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 0x24));
  puStack_1c = &LAB_004ade0d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    piVar1 = *(int **)(param_1 + 4);
    if (piVar1 == (int *)0x0) break;
    if (*piVar1 != 0) {
      if (*(int *)(param_1 + 0x28) == 0) {
        if (*(short *)(param_1 + 0x3a) == 0) {
          FUN_004043ac(*piVar1);
        }
        else {
          (**(code **)(param_1 + 0x38))(*(undefined4 *)(param_1 + 0x3c),*piVar1);
        }
      }
      else {
        FUN_00404568(*piVar1,*(undefined4 *)(param_1 + 0x28));
        FUN_004043ac();
      }
    }
    iVar2 = *(int *)(param_1 + 4);
    *(undefined4 *)(param_1 + 4) = *(undefined4 *)(iVar2 + 4);
    FUN_00402f10(iVar2,0xc);
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -1;
  }
  if (*(int *)(param_1 + 4) == 0) {
    *(undefined4 *)(param_1 + 8) = 0;
  }
  while (puVar3 = puStack_18, iVar2 = *(int *)(param_1 + 0xc), iVar2 != 0) {
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(iVar2 + 4);
    FUN_00402f10(iVar2,0xc);
  }
  if (*(int *)(param_1 + 0xc) == 0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_004ade14;
  puStack_1c = (undefined1 *)0x4ade0c;
  FUN_004ae1e8(*(undefined4 *)(param_1 + 0x24),uStack_20,puVar3);
  return;
}

