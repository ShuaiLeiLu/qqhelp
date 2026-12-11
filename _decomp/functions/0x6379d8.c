// rea decompile_all
// name: FUN_006379d8
// address: 0x6379d8
// body: available
// range: 0x6379d8-0x637ade inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x637a08 (push 0x637adf followed by fs-segment stack chaining); handler 0x637adf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006379d8(undefined4 param_1,int *param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 local_200d [4057];
  undefined4 uStack_1034;
  undefined4 uStack_1030;
  undefined4 uStack_102c;
  undefined4 uStack_1028;
  undefined1 *puStack_1024;
  undefined1 *puStack_1020;
  undefined4 local_8;
  
  puStack_1020 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = (int *)0x2;
  do {
    piVar4 = piVar2;
    piVar2 = (int *)((int)piVar4 + -1);
  } while ((int *)((int)piVar4 + -1) != (int *)0x0);
  local_8 = 0;
  puStack_1024 = &LAB_00637adf;
  uStack_1028 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1028;
  uStack_102c = 0x637a12;
  iVar5 = (**(code **)(*piVar4 + 0x70))();
  if (iVar5 < 0x2001) {
    uStack_102c = 0x637a6a;
    cVar3 = FUN_00636624(piVar4,local_200d,1);
  }
  else {
    uStack_102c = 0x637a20;
    uVar6 = (**(code **)(*piVar4 + 0x70))();
    uStack_102c = 0x637a2a;
    FUN_00405928(&local_8,uVar6);
    uStack_102c = 0x637a32;
    uVar6 = FUN_0040579c(local_8);
    uStack_102c = 0x637a41;
    cVar3 = FUN_00636624(piVar4,uVar6,1);
    if (cVar3 != '\0') {
      uStack_102c = 0x637a4f;
      uVar6 = FUN_0040ddbc(uVar6);
      uStack_102c = 0x637a59;
      FUN_00405928(&local_8,uVar6);
    }
  }
  if (cVar3 != '\0') {
    uStack_102c = 0x637a77;
    iVar5 = (**(code **)(*piVar4 + 0x70))();
    if (iVar5 < 0x2001) {
      uStack_102c = 0x637a9c;
      FUN_0040554c(param_2,local_200d,0x2001);
    }
    else {
      uStack_102c = 0x637a88;
      FUN_00405330(param_2,local_8);
    }
    if ((*(char *)((int)piVar4 + 0xe1) != '\0') && (*param_2 != 0)) {
      uStack_102c = 0;
      uStack_1030 = 0x637ab3;
      uStack_1030 = FUN_0040579c(*param_2);
      uStack_1034 = 0x637abb;
      uVar7 = FUN_0040579c(*param_2);
      uVar6 = uStack_1030;
      uStack_1030 = 0x637ac9;
      (**(code **)(*(int *)piVar4[0xd] + 0x254))((int *)piVar4[0xd],uVar7,uVar6);
    }
  }
  puVar1 = puStack_1020;
  *in_FS_OFFSET = uStack_1028;
  puStack_1020 = &LAB_00637ae6;
  puStack_1024 = (undefined1 *)0x637ade;
  FUN_004052dc(&local_8,uStack_1028,puVar1);
  return;
}

