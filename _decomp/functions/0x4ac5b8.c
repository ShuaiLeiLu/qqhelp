// rea decompile_all
// name: FUN_004ac5b8
// address: 0x4ac5b8
// body: available
// range: 0x4ac5b8-0x4ac785 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ac5d8 (push 0x4ac786 followed by fs-segment stack chaining); handler 0x4ac786 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ac5b8(int param_1,char param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
  int local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_c = 0;
  local_8 = 0;
  puStack_30 = &LAB_004ac786;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (param_2 == '\0') {
    *(int *)(param_1 + 0x230) = *(int *)(param_1 + 0x230) + 1;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    FUN_004ab504(param_1,0);
    *(undefined4 *)(param_1 + 0x230) = 0;
    if (*(char *)(*(int *)(param_1 + 0x198) + 4) != '\0') {
      FUN_004a9560(param_1);
    }
  }
  iVar2 = (**(code **)(**(int **)(param_1 + 0x21c) + 0x14))();
  if (*(int *)(param_1 + 0x230) < iVar2) {
    (**(code **)(**(int **)(param_1 + 0x21c) + 0xc))
              (*(int **)(param_1 + 0x21c),*(undefined4 *)(param_1 + 0x230),&local_8);
    FUN_00405330(param_1 + 0x224,local_8);
    if (*(int *)PTR_DAT_007864fc != 0) {
      FUN_0045a1e0(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 0x338),
                   *(undefined4 *)(param_1 + 0x224));
      puVar3 = &local_c;
      local_1c = *(int *)(param_1 + 0x230) + 1;
      local_18 = 0;
      local_14 = (**(code **)(**(int **)(param_1 + 0x21c) + 0x14))();
      local_10 = 0;
      FUN_004aaed8(9,&local_1c,1,puVar3);
      FUN_0045a1e0(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 0x32c),local_c);
    }
    FUN_00405330(param_1 + 0x4c,*(undefined4 *)(param_1 + 0x224));
    FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_20);
    FUN_004055e8(param_1 + 0x224,local_20,s__uTMP_004ac79c);
    FUN_00405330(param_1 + 0x44,*(undefined4 *)(param_1 + 0x224));
    FUN_00481aac(param_1);
  }
  else {
    if (*(int *)PTR_DAT_007864fc != 0) {
      FUN_004a9890(*(undefined4 *)PTR_DAT_007864fc);
      while (*(int *)PTR_DAT_007864fc != 0) {
        (**(code **)(**(int **)PTR_DAT_007864fc + 0xc4))();
        FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      }
      if (*(char *)(param_1 + 0x214) != '\0') goto LAB_004ac763;
    }
    if (*(short *)(param_1 + 0x1aa) != 0) {
      (**(code **)(param_1 + 0x1a8))(*(undefined4 *)(param_1 + 0x1ac),param_1);
    }
    FUN_004ac7e8(param_1,*(undefined4 *)(param_1 + 400));
  }
LAB_004ac763:
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004ac78d;
  puStack_30 = (undefined1 *)0x4ac778;
  FUN_004052dc(&local_20,uStack_34,puVar1);
  puStack_30 = (undefined1 *)0x4ac785;
  FUN_00405300(&local_c,2);
  return;
}

