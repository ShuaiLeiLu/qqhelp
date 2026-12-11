// rea decompile_all
// name: FUN_005a044c
// address: 0x5a044c
// body: available
// range: 0x5a044c-0x5a05d0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a047c (push 0x5a05d1 followed by fs-segment stack chaining); handler 0x5a05d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a044c(int *param_1,undefined4 param_2,undefined4 param_3,char param_4,undefined4 param_5
                 ,undefined4 param_6,undefined4 param_7,int param_8)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 *puVar6;
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 local_94;
  undefined4 local_90;
  undefined2 local_8c;
  undefined2 local_8a;
  undefined1 local_88 [4];
  undefined1 local_84 [120];
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_a4 = local_84 + 0x80;
  local_94 = 0;
  local_90 = 0;
  puStack_a8 = &LAB_005a05d1;
  uStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ac;
  local_c = param_3;
  local_8 = param_2;
  FUN_00403aac(&local_8c,0x80,0);
  if (param_4 == '\0') {
    local_8c = 2;
    FUN_0059f3e8(param_1,param_6,local_88,0);
    local_8a = (**(code **)PTR_DAT_00786afc)();
    uVar2 = 0x10;
  }
  else if (param_4 == '\x01') {
    local_8c = 0x17;
    FUN_0059f3e8(param_1,param_6,local_84,1);
    local_8a = (**(code **)PTR_DAT_00786afc)();
    uVar2 = 0x1c;
  }
  else {
    uVar2 = 0;
    FUN_005a2f58(param_1);
  }
  puVar6 = &local_8c;
  uVar3 = local_8;
  uVar4 = local_c;
  iVar5 = param_8;
  iVar1 = (**(code **)PTR_DAT_00786a10)();
  if (iVar1 == -1) {
    iVar1 = (**(code **)(*param_1 + 0x40))();
    if (iVar1 == 0x2738) {
      FUN_004077e0(PTR_PTR_00786d74,&local_90);
      FUN_00594e4c(PTR_PTR_00594bd4,1,local_90,uVar3,uVar4,iVar5,param_7,puVar6,uVar2);
      FUN_00404c50();
    }
    else {
      FUN_005a3500(param_1);
    }
  }
  else if (param_8 != iVar1) {
    FUN_004077e0(PTR_PTR_00787484,&local_94);
    FUN_00594e4c(PTR_PTR_00594c3c,1,local_94,uVar3,uVar4,iVar5,param_7,puVar6,uVar2);
    FUN_00404c50();
  }
  *in_FS_OFFSET = uVar3;
  FUN_00405300(&local_94,2,iVar5,&LAB_005a05d8);
  return;
}

