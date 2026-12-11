// rea decompile_all
// name: FUN_005a58f8
// address: 0x5a58f8
// body: available
// range: 0x5a58f8-0x5a59d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a5918 (push 0x5a59d4 followed by fs-segment stack chaining); handler 0x5a59d4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a58f8(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_24 = auStack_7 + 3;
  local_14 = 0;
  local_10 = 0;
  bVar5 = true;
  puStack_28 = &LAB_005a59d4;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  FUN_004056e8(param_1[3],param_2);
  if (!bVar5) {
    cVar3 = (**(code **)(*param_1 + 0x24))(param_1,param_2);
    if (cVar3 == '\0') {
      local_8 = 0xb;
      puVar7 = &local_c;
      uVar6 = 0;
      local_c = param_2;
      FUN_004077e0(PTR_PTR_00787250,&local_10);
      FUN_0041251c(PTR_PTR_00594a40,1,local_10,uVar6,puVar7);
      FUN_00404c50();
    }
    piVar1 = (int *)param_1[1];
    if (piVar1 != (int *)0x0) {
      iVar4 = (**(code **)(*piVar1 + 0x2c))(piVar1,param_2,0);
      if (iVar4 != 0) {
        local_8 = 0xb;
        puVar7 = &local_c;
        uVar6 = 0;
        local_c = param_2;
        FUN_004077e0(PTR_LAB_0078738c,&local_14);
        FUN_0041251c(PTR_PTR_00594a40,1,local_14,uVar6,puVar7);
        FUN_00404c50();
      }
    }
    (**(code **)(*param_1 + 0x30))();
    FUN_00405330(param_1 + 3,param_2);
  }
  puVar2 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005a59db;
  puStack_28 = (undefined1 *)0x5a59d3;
  FUN_00405300(&local_14,2,puVar2);
  return;
}

