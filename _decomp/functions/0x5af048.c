// rea decompile_all
// name: FUN_005af048
// address: 0x5af048
// body: available
// range: 0x5af048-0x5af283 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5af067 (push 0x5af284 followed by fs-segment stack chaining); handler 0x5af284 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005af048(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined1 local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_2c = &LAB_005af284;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_1;
  FUN_005ae5f0(param_1);
  piVar1 = *(int **)(local_8 + 0x100);
  if (piVar1 == (int *)0x0) {
    FUN_00405374(&local_c,*(undefined4 *)(local_8 + 0x94));
    uVar6 = *(uint *)(local_8 + 0xb0);
    cVar3 = *(char *)(local_8 + 0x107);
  }
  else {
    cVar3 = (**(code **)(*piVar1 + 0x40))();
    if (cVar3 == '\0') {
      FUN_00405374(&local_c,*(undefined4 *)(local_8 + 0x94));
      uVar6 = *(uint *)(local_8 + 0xb0);
      cVar3 = *(char *)(local_8 + 0x107);
    }
    else {
      FUN_00405374(&local_c,piVar1[0x22]);
      uVar6 = (uint)*(ushort *)(piVar1 + 0x24);
      cVar3 = *(char *)((int)piVar1 + 0x92);
    }
  }
  if (cVar3 == '\0') {
    cVar4 = FUN_005a2fec(*(undefined4 *)PTR_DAT_007874fc,local_c);
    if (cVar4 == '\0') {
      if (*(short *)(local_8 + 0x32) != 0) {
        local_18 = local_c;
        local_14 = 0xb;
        FUN_005a42ac(local_8,0,&local_18,0);
      }
      FUN_005a3160(*(undefined4 *)PTR_DAT_007874fc,local_c,0,&local_10);
    }
    else {
      FUN_00405374(&local_10,local_c);
    }
  }
  else {
    FUN_00597fa0(local_c,&local_10);
    if (local_10 == 0) {
      if (*(short *)(local_8 + 0x32) != 0) {
        local_18 = local_c;
        local_14 = 0xb;
        FUN_005a42ac(local_8,0,&local_18,0);
      }
      FUN_005a3160(*(undefined4 *)PTR_DAT_007874fc,local_c,cVar3,&local_10);
    }
    else {
      FUN_00405374(&local_10,local_c);
    }
  }
  FUN_005a4e10(*(undefined4 *)(local_8 + 0xd8),local_10,uVar6,cVar3);
  if (*(short *)(local_8 + 0x32) != 0) {
    local_18 = *(undefined4 *)(*(int *)(local_8 + 0xd8) + 0x1c);
    local_14 = 0xb;
    FUN_005a42ac(local_8,1,&local_18,0);
  }
  iVar5 = *(int *)(local_8 + 0x8c);
  if ((iVar5 == -1) || (iVar5 == 0)) {
    iVar5 = -2;
  }
  if (iVar5 == -2) {
    cVar3 = FUN_005a47f0(PTR_PTR_005a458c);
    if (cVar3 == '\0') {
      (**(code **)(**(int **)(local_8 + 0xd8) + 0x28))();
    }
    else {
      FUN_005aeee8(120000);
    }
  }
  else {
    FUN_005aeee8();
  }
  if (piVar1 != (int *)0x0) {
    cVar3 = (**(code **)(*piVar1 + 0x40))();
    if (cVar3 != '\0') {
      FUN_005aa5cc(piVar1,local_8,*(undefined4 *)(local_8 + 0x94),*(undefined1 *)(local_8 + 0x107),
                   *(undefined2 *)(local_8 + 0xb0));
    }
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005af28b;
  puStack_2c = (undefined1 *)0x5af283;
  FUN_00405300(&local_10,2,puVar2);
  return;
}

