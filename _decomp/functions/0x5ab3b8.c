// rea decompile_all
// name: FUN_005ab3b8
// address: 0x5ab3b8
// body: available
// range: 0x5ab3b8-0x5ab661 inclusive
// range: 0x5ab699-0x5ab6ae inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ab3d4 (push 0x5ab6af followed by fs-segment stack chaining); handler 0x5ab6af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ab497 (push 0x5ab662 followed by fs-segment stack chaining); handler 0x5ab662 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ab3b8(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  int *in_FS_OFFSET;
  int iStack_38;
  undefined1 *puStack_34;
  int iStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  int local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_24 = (int)register0x00000010 + -4;
  local_c = 0;
  puStack_28 = &LAB_005ab6af;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  iStack_30 = 0x5ab3df;
  local_8 = param_1;
  cVar4 = (**(code **)(*param_1 + 100))();
  if (cVar4 != '\0') {
    iStack_30 = 0x5ab3f0;
    FUN_004077e0(PTR_PTR_0078690c,&local_c);
    iStack_30 = 0x5ab3ff;
    FUN_00594e4c(PTR_PTR_005a6948,1,local_c);
    iStack_30 = 0x5ab404;
    FUN_00404c50();
  }
  if (local_8[0x31] == 0) {
    iStack_30 = 0x5ab421;
    FUN_00594e4c(PTR_PTR_005a6bb0,1,s_A_Host_is_required_005ab6c8);
    iStack_30 = 0x5ab426;
    FUN_00404c50();
  }
  if ((short)local_8[0x37] == 0) {
    iStack_30 = 0x5ab444;
    FUN_00594e4c(PTR_PTR_005a6b50,1,s_A_Port_is_required_005ab6e4);
    iStack_30 = 0x5ab449;
    FUN_00404c50();
  }
  if (local_8[0x24] == 0) {
    iStack_30 = 0x5ab460;
    uVar5 = (**(code **)(*local_8 + 0x8c))();
    iStack_30 = 0x5ab46a;
    (**(code **)(*local_8 + 0x50))(local_8,uVar5);
    *(undefined1 *)(local_8 + 0x26) = 1;
    iVar1 = local_8[0x24];
    *(int *)(iVar1 + 0x30) = local_8[0xc];
    *(int *)(iVar1 + 0x34) = local_8[0xd];
  }
  puStack_34 = &LAB_005ab662;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  iStack_30 = (int)register0x00000010 + -4;
  if (local_8[0x30] != 0) {
    iStack_30 = (int)register0x00000010 + -4;
    (**(code **)(*(int *)local_8[0x24] + 0x48))((int *)local_8[0x24],local_8[0x30]);
  }
  (**(code **)(*(int *)local_8[0x24] + 0x50))((int *)local_8[0x24],(short)local_8[0x37]);
  (**(code **)(*(int *)local_8[0x24] + 0x4c))((int *)local_8[0x24],local_8[0x31]);
  iVar1 = local_8[0x24];
  *(int *)(iVar1 + 0x8c) = local_8[0x2f];
  *(int *)(iVar1 + 0xb8) = local_8[0x38];
  if (local_8[0x2a] != 0) {
    FUN_00405330(local_8[0x2a] + 0xdc,local_8[0x2c]);
    iVar1 = local_8[0x2a];
    *(short *)(iVar1 + 0xe0) = (short)local_8[0x2d];
    *(short *)(iVar1 + 0xe4) = (short)local_8[0x2e];
    *(undefined2 *)(iVar1 + 0xe2) = *(undefined2 *)((int)local_8 + 0xb6);
    *(char *)(iVar1 + 0x107) = (char)local_8[0x32];
    FUN_005ae9f4(iVar1,(char)local_8[0x3a]);
    FUN_005aeb7c(local_8[0x2a],*(undefined1 *)((int)local_8 + 0xe9));
    iVar1 = local_8[0x2a];
    *(int *)(iVar1 + 0xe8) = local_8[0x3c];
    *(int *)(iVar1 + 0xec) = local_8[0x3d];
    *(int *)(iVar1 + 0xf0) = local_8[0x3e];
    *(int *)(iVar1 + 0xf4) = local_8[0x3f];
    *(int *)(iVar1 + 0xf8) = local_8[0x40];
    *(int *)(iVar1 + 0xfc) = local_8[0x41];
  }
  (**(code **)(*(int *)local_8[0x24] + 0x88))();
  piVar2 = *(int **)(local_8[0x24] + 0x9c);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 0x34))(piVar2,local_8);
  }
  local_14 = local_8[0x31];
  local_10 = 0xb;
  FUN_005a42ac(local_8,2,&local_14);
  (**(code **)(*local_8 + 0x88))();
  puVar3 = puStack_28;
  *in_FS_OFFSET = 0;
  *in_FS_OFFSET = iStack_30;
  puStack_28 = &LAB_005ab6b6;
  iStack_2c = 0x5ab6ae;
  FUN_004052dc(&local_c,iStack_30,puVar3);
  return;
}

