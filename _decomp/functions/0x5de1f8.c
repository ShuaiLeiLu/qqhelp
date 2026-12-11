// rea decompile_all
// name: FUN_005de1f8
// address: 0x5de1f8
// body: available
// range: 0x5de1f8-0x5de253 inclusive
// range: 0x5de26c-0x5de4f4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5de210 (push 0x5de4f5 followed by fs-segment stack chaining); handler 0x5de4f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005de1f8(int param_1)

{
  char cVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_20 = &LAB_005de4f5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = 0;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 6) == '\0') {
    FUN_004077e0(PTR_PTR_00786888,&local_c);
    FUN_00594e4c(PTR_PTR_005db2a0,1,local_c);
    FUN_00404c50();
    puVar2 = puStack_1c;
  }
  puStack_1c = puVar2;
  switch(*(undefined1 *)(param_1 + 4)) {
  case 0:
    if (*(char *)(param_1 + 6) == '\x01') {
      if (*(int *)PTR_DAT_00786bc8 != 0) {
        local_8 = (**(code **)PTR_DAT_00786bc8)();
      }
    }
    else if (*(char *)(param_1 + 6) == '\x02') {
      if (*(int *)PTR_DAT_007876dc != 0) {
        local_8 = (**(code **)PTR_DAT_007876dc)();
      }
    }
    else if (*(int *)PTR_DAT_00786ba8 != 0) {
      local_8 = (**(code **)PTR_DAT_00786ba8)();
    }
    break;
  case 1:
    if (*(char *)(param_1 + 6) == '\x01') {
      if (*(int *)PTR_DAT_007874f4 != 0) {
        local_8 = (**(code **)PTR_DAT_007874f4)();
      }
    }
    else if (*(char *)(param_1 + 6) == '\x02') {
      if (*(int *)PTR_DAT_00786cec != 0) {
        local_8 = (**(code **)PTR_DAT_00786cec)();
      }
    }
    else if (*(int *)PTR_DAT_007874c4 != 0) {
      local_8 = (**(code **)PTR_DAT_007874c4)();
    }
    break;
  case 2:
    if (*(char *)(param_1 + 6) == '\x01') {
      if (*(int *)PTR_DAT_007864e0 != 0) {
        local_8 = (**(code **)PTR_DAT_007864e0)();
      }
    }
    else if (*(char *)(param_1 + 6) == '\x02') {
      if (*(int *)PTR_DAT_0078709c != 0) {
        local_8 = (**(code **)PTR_DAT_0078709c)();
      }
    }
    else if (*(int *)PTR_DAT_007864b4 != 0) {
      local_8 = (**(code **)PTR_DAT_007864b4)();
    }
    break;
  case 3:
    local_8 = FUN_005de19c(*(undefined1 *)(param_1 + 6));
    break;
  case 4:
    cVar1 = *(char *)(param_1 + 6);
    if (cVar1 == '\x01') {
      if (*(int *)PTR_DAT_00787088 == 0) {
        local_8 = FUN_005de19c(1);
      }
      else {
        local_8 = (**(code **)PTR_DAT_00787088)();
      }
    }
    else if (cVar1 == '\x02') {
      if (*(int *)PTR_DAT_00786800 == 0) {
        local_8 = FUN_005de19c(2);
      }
      else {
        local_8 = (**(code **)PTR_DAT_00786800)();
      }
    }
    else if (*(int *)PTR_DAT_0078703c == 0) {
      local_8 = FUN_005de19c(cVar1);
    }
    else {
      local_8 = (**(code **)PTR_DAT_0078703c)();
    }
    break;
  case 5:
    cVar1 = *(char *)(param_1 + 6);
    if (cVar1 == '\x01') {
      if (*(int *)PTR_DAT_00787140 == 0) {
        local_8 = FUN_005de19c(1);
      }
      else {
        local_8 = (**(code **)PTR_DAT_00787140)();
      }
    }
    else if (cVar1 == '\x02') {
      if (*(int *)PTR_DAT_007868a0 == 0) {
        local_8 = FUN_005de19c(2);
      }
      else {
        local_8 = (**(code **)PTR_DAT_007868a0)();
      }
    }
    else if (*(int *)PTR_DAT_007870fc == 0) {
      local_8 = FUN_005de19c(cVar1);
    }
    else {
      local_8 = (**(code **)PTR_DAT_007870fc)();
    }
  }
  if (local_8 == 0) {
    FUN_004077e0(PTR_PTR_007872d4,&local_10);
    FUN_00594e4c(PTR_PTR_005db304,1,local_10);
    FUN_00404c50();
  }
  puVar2 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005de4fc;
  puStack_20 = (undefined1 *)0x5de4f4;
  FUN_00405300(&local_10,2,puVar2);
  return;
}

