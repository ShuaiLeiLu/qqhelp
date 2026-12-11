// rea decompile_all
// name: FUN_00640238
// address: 0x640238
// body: available
// range: 0x640238-0x640344 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64026b (push 0x640345 followed by fs-segment stack chaining); handler 0x640345 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00640238(undefined4 param_1,int *param_2,undefined4 param_3,char param_4)

{
  undefined1 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 local_2015 [4057];
  undefined4 uStack_103c;
  undefined4 uStack_1038;
  undefined4 uStack_1034;
  undefined4 uStack_1030;
  undefined1 *puStack_102c;
  undefined1 *puStack_1028;
  undefined4 local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_1028 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = (int *)0x2;
  do {
    piVar3 = piVar2;
    piVar2 = (int *)((int)piVar3 + -1);
  } while ((int *)((int)piVar3 + -1) != (int *)0x0);
  local_10 = 0;
  puStack_102c = &LAB_00640345;
  uStack_1030 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1030;
  local_8 = param_3;
  if (param_4 == '\0') {
    uStack_1034 = 0x640292;
    iVar4 = (**(code **)(*param_2 + 0x70))();
    if (iVar4 < 0x2001) {
      uStack_1034 = 0x64030e;
      local_9 = (**(code **)(*piVar3 + 0x230))(piVar3,param_2,local_2015);
      if (local_9 != '\0') {
        uStack_1034 = local_8;
        uStack_1038 = 0;
        uStack_103c = 0x64032f;
        (**(code **)(*piVar3 + 0xa8))(piVar3,param_2,local_2015);
      }
    }
    else {
      uStack_1034 = 0x6402a0;
      uVar5 = (**(code **)(*param_2 + 0x70))();
      uStack_1034 = 0x6402aa;
      FUN_00405928(&local_10,uVar5);
      uStack_1034 = 0x6402b2;
      uVar5 = FUN_0040579c(local_10);
      uStack_1034 = 0x6402c4;
      local_9 = (**(code **)(*piVar3 + 0x230))(piVar3,param_2,uVar5);
      if ((char)param_2[0x10] == '\x01') {
        uStack_1034 = 0x6402d5;
        uVar6 = FUN_0040ddbc(uVar5);
        uStack_1034 = 0x6402df;
        FUN_00405928(&local_10,uVar6);
      }
      if (local_9 != '\0') {
        uStack_1034 = local_8;
        uStack_1038 = 0;
        uStack_103c = 0x6402fa;
        (**(code **)(*piVar3 + 0xa8))(piVar3,param_2,uVar5);
      }
    }
  }
  else {
    uStack_1034 = 0x640283;
    puStack_1028 = (undefined1 *)((int)register0x00000010 + -4);
    local_9 = (**(code **)(*piVar3 + 0x230))(piVar3,param_2,param_3);
  }
  puVar1 = puStack_1028;
  *in_FS_OFFSET = uStack_1030;
  puStack_1028 = &LAB_0064034c;
  puStack_102c = (undefined1 *)0x640344;
  FUN_004052dc(&local_10,uStack_1030,puVar1);
  return;
}

