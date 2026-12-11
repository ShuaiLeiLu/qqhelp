// rea decompile_all
// name: FUN_005aa1a0
// address: 0x5aa1a0
// body: available
// range: 0x5aa1a0-0x5aa2d8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5aa1c4 (push 0x5aa2d9 followed by fs-segment stack chaining); handler 0x5aa2d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005aa1a0(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_30 = &LAB_005aa2d9;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_c = param_3;
  local_8 = param_2;
  (**(code **)(*param_1 + 0x74))(param_1,1,1);
  piVar1 = (int *)param_1[0x27];
  if (piVar1 == (int *)0x0) {
    FUN_00406b9c(&local_10,local_8,PTR_DAT_005952f4);
    iVar3 = FUN_00598a40(local_10,local_c,param_4);
    puVar2 = puStack_2c;
    local_14 = param_4;
  }
  else {
    FUN_0059998c(local_8,local_c,param_4,&local_10);
    (**(code **)(*piVar1 + 0x40))(piVar1,&local_10);
    iVar3 = FUN_00406858(local_10);
    local_14 = 0;
    puVar2 = puStack_2c;
  }
  for (; 0 < iVar3; iVar3 = iVar3 - iVar4) {
    puStack_2c = puVar2;
    iVar4 = (**(code **)(*param_1 + 0x5c))(param_1,local_10,local_14,iVar3);
    if (iVar4 < 0) {
      iVar5 = (**(code **)(*param_1 + 100))(param_1,iVar4);
      if (iVar5 != 0x274c) {
        *(undefined1 *)((int)param_1 + 0x89) = 1;
        (**(code **)(*param_1 + 0x7c))();
      }
      (**(code **)(*param_1 + 0x68))(param_1,iVar5);
    }
    FUN_005a472c(PTR_PTR_005a458c,0,0);
    if (iVar4 == 0) {
      *(undefined1 *)((int)param_1 + 0x89) = 1;
    }
    (**(code **)(*param_1 + 0x74))(param_1,1,0);
    (**(code **)(*param_1 + 0x38))
              (param_1,CONCAT31((int3)(iVar4 >> 0x1f),1),*param_1,iVar4,iVar4 >> 0x1f);
    local_14 = local_14 + iVar4;
    puVar2 = puStack_2c;
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_005aa2e0;
  puStack_30 = (undefined1 *)0x5aa2d8;
  FUN_00406b60(&local_10,PTR_DAT_005952f4,puVar2);
  return;
}

