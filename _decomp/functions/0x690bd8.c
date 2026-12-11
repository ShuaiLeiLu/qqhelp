// rea decompile_all
// name: FUN_00690bd8
// address: 0x690bd8
// body: available
// range: 0x690bd8-0x690d34 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x690bf1 (push 0x690d35 followed by fs-segment stack chaining); handler 0x690d35 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00690bd8(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_00690d35;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar4 = FUN_0050a034(*(undefined4 *)(param_1 + 0x488));
  if (iVar4 == 0) {
    iVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x4a0) + 0x218) + 0x14))();
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      local_8 = iVar4;
      do {
        piVar1 = *(int **)(*(int *)(param_1 + 0x4a0) + 0x218);
        (**(code **)(*piVar1 + 0xc))(piVar1,iVar6,&local_c);
        uVar3 = local_c;
        piVar1 = *(int **)(*(int *)(param_1 + 0x4a0) + 0x218);
        uVar5 = (**(code **)(*piVar1 + 0x18))(piVar1,iVar6);
        piVar1 = *(int **)(*(int *)(param_1 + 0x498) + 0x218);
        (**(code **)(*piVar1 + 0x3c))(piVar1,uVar3,uVar5);
        iVar6 = iVar6 + 1;
        local_8 = local_8 + -1;
      } while (local_8 != 0);
    }
    (**(code **)(**(int **)(*(int *)(param_1 + 0x4a0) + 0x218) + 0x44))();
    FUN_00690d44(param_1,*(undefined4 *)(param_1 + 0x4a0),0);
  }
  else if (iVar4 == 1) {
    iVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x4d0) + 0x218) + 0x14))();
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      local_8 = iVar4;
      do {
        piVar1 = *(int **)(*(int *)(param_1 + 0x4d0) + 0x218);
        (**(code **)(*piVar1 + 0xc))(piVar1,iVar6,&local_10);
        uVar3 = local_10;
        piVar1 = *(int **)(*(int *)(param_1 + 0x4d0) + 0x218);
        uVar5 = (**(code **)(*piVar1 + 0x18))(piVar1,iVar6);
        piVar1 = *(int **)(*(int *)(param_1 + 0x4c8) + 0x218);
        (**(code **)(*piVar1 + 0x3c))(piVar1,uVar3,uVar5);
        iVar6 = iVar6 + 1;
        local_8 = local_8 + -1;
      } while (local_8 != 0);
    }
    (**(code **)(**(int **)(*(int *)(param_1 + 0x4d0) + 0x218) + 0x44))();
    FUN_00690d44(param_1,*(undefined4 *)(param_1 + 0x4d0),0);
  }
  puVar2 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00690d3c;
  puStack_24 = (undefined1 *)0x690d34;
  FUN_00405300(&local_10,2,puVar2);
  return;
}

