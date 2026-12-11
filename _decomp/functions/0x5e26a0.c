// rea decompile_all
// name: FUN_005e26a0
// address: 0x5e26a0
// body: available
// range: 0x5e26a0-0x5e28a6 inclusive
// range: 0x5e28ca-0x5e28e4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e26c5 (push 0x5e28e5 followed by fs-segment stack chaining); handler 0x5e28e5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e2718 (push 0x5e28a7 followed by fs-segment stack chaining); handler 0x5e28a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e26a0(int *param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_005e28e5;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x5e26cf;
  local_c = param_2;
  local_8 = param_1;
  cVar4 = FUN_005e387c(param_3);
  if (cVar4 == '\0') {
    puStack_38 = (undefined1 *)0x5e26db;
    FUN_005afdf8(local_8);
  }
  if (local_8[0x24] != 0) {
    puStack_38 = (undefined1 *)0x5e26f3;
    FUN_005a5cbc(*(undefined4 *)(local_8[0x24] + 0x98));
  }
  puStack_38 = (undefined1 *)0x5e26fd;
  (**(code **)(*local_8 + 0x58))(local_8,0);
  puStack_38 = (undefined1 *)0x5e2705;
  cVar4 = (**(code **)(*local_8 + 100))();
  if (cVar4 != '\0') goto LAB_005e28ca;
  puStack_3c = &LAB_005e28a7;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0x98))(local_8,*(undefined1 *)(local_8[0x4f] + 0x2c));
  cVar4 = *(char *)(local_c + 0xd8);
  if (cVar4 == '\0') {
LAB_005e274e:
    piVar1 = (int *)local_8[0x24];
    cVar4 = FUN_00404544(piVar1,PTR_PTR_005c878c);
    if (cVar4 != '\0') {
      (**(code **)(*piVar1 + 0xf4))(piVar1,1);
      FUN_005c3dbc(local_8[0x4f],&local_10);
      (**(code **)(*(int *)local_8[0x24] + 0xf8))((int *)local_8[0x24],local_10);
    }
  }
  else if (cVar4 == '\x01') {
LAB_005e27a2:
    if (local_8[0x24] == 0) {
      uVar5 = FUN_005a7cd8(PTR_PTR_005a78b4,PTR_PTR_005c878c,local_8);
      (**(code **)(*local_8 + 0x50))(local_8,uVar5);
      if (local_8[0x24] == 0) {
        FUN_004077e0(PTR_PTR_00787494,&local_14);
        FUN_00594e4c(PTR_PTR_005a6ce4,1,local_14);
        FUN_00404c50();
      }
      *(undefined1 *)(local_8 + 0x26) = 1;
      iVar2 = local_8[0x24];
      *(int *)(iVar2 + 0x30) = local_8[0xc];
      *(int *)(iVar2 + 0x34) = local_8[0xd];
    }
    else {
      cVar4 = FUN_00404544(local_8[0x24],PTR_PTR_005c878c);
      if (cVar4 == '\0') {
        FUN_004077e0(PTR_PTR_00787494,&local_18);
        FUN_00594e4c(PTR_PTR_005a6ce4,1,local_18);
        FUN_00404c50();
      }
    }
    FUN_005c3dbc(local_8[0x4f],&local_1c);
    (**(code **)(*(int *)local_8[0x24] + 0xf8))((int *)local_8[0x24],local_1c);
    (**(code **)(*(int *)local_8[0x24] + 0xf4))
              ((int *)local_8[0x24],*(char *)(local_c + 0xd8) == '\x03');
  }
  else {
    if (cVar4 == '\x02') goto LAB_005e274e;
    if (cVar4 == '\x03') goto LAB_005e27a2;
  }
  (**(code **)(*local_8 + 0x9c))();
  *in_FS_OFFSET = uStack_40;
LAB_005e28ca:
  puVar3 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_005e28ec;
  puStack_30 = (undefined1 *)0x5e28e4;
  FUN_00405300(&local_1c,4,puVar3);
  return;
}

