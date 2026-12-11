// rea decompile_all
// name: FUN_0063f350
// address: 0x63f350
// body: available
// range: 0x63f350-0x63f488 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63f375 (push 0x63f489 followed by fs-segment stack chaining); handler 0x63f489 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063f350(undefined4 *param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar4;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined4 local_114;
  undefined1 local_110 [256];
  undefined1 *local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_120 = local_110 + 0x10c;
  local_114 = 0;
  local_8 = 0;
  puStack_124 = &LAB_0063f489;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  puVar1 = local_110 + 0x10c;
  if (param_2 == param_1[0x21]) goto LAB_0063f468;
  puVar1 = local_110 + 0x10c;
  if (param_2 != 0) {
    puVar1 = local_110 + 0x10c;
    if (param_1 == *(undefined4 **)(param_2 + 0x34)) {
LAB_0063f3ac:
      puStack_120 = puVar1;
      FUN_004077e0(PTR_PTR_00786ea0,&local_8);
      FUN_00634134(local_8,param_1);
      puVar1 = puStack_120;
    }
    else {
      iVar3 = (**(code **)(**(int **)(param_2 + 0x34) + 0x128))();
      puVar1 = puStack_120;
      if (iVar3 != 0) {
        iVar3 = (**(code **)(**(int **)(param_2 + 0x34) + 0x128))();
        puVar1 = puStack_120;
        if (param_1 == *(undefined4 **)(iVar3 + 0x30)) goto LAB_0063f3ac;
      }
    }
  }
  puStack_120 = puVar1;
  if (param_2 != 0) {
    cVar2 = thunk_FUN_004045e8(*param_1,*(undefined4 *)(*(int *)(param_2 + 0x34) + 0x90));
    if (cVar2 == '\0') {
      puVar4 = param_1;
      FUN_004042fc(*(undefined4 *)(*(int *)(param_2 + 0x34) + 0x90),local_110);
      local_10 = local_110;
      local_c = 4;
      FUN_004077e0(PTR_PTR_007872a8,&local_114);
      FUN_006341e0(local_114,&local_10,0,puVar4);
    }
  }
  cVar2 = FUN_0063f670(param_1);
  if (cVar2 != '\0') {
    FUN_0063f530(param_1);
  }
  if (param_1[0x21] != 0) {
    FUN_0063c0f0(param_1[0x21],0);
  }
  param_1[0x21] = param_2;
  puVar1 = puStack_120;
  if (param_2 != 0) {
    FUN_0063c0f0(param_2,param_1);
    cVar2 = FUN_0063f670(*(undefined4 *)(param_2 + 0x34));
    puVar1 = puStack_120;
    if (cVar2 != '\0') {
      FUN_0063f524(param_1);
      puVar1 = puStack_120;
    }
  }
LAB_0063f468:
  puStack_120 = puVar1;
  puVar1 = puStack_120;
  *in_FS_OFFSET = uStack_128;
  puStack_120 = &LAB_0063f490;
  puStack_124 = (undefined1 *)0x63f480;
  FUN_004052dc(&local_114,uStack_128,puVar1);
  puStack_124 = (undefined1 *)0x63f488;
  FUN_004052dc(&local_8);
  return;
}

