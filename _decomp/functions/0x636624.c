// rea decompile_all
// name: FUN_00636624
// address: 0x636624
// body: available
// range: 0x636624-0x6366d0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x636646 (push 0x6366d1 followed by fs-segment stack chaining); handler 0x6366d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00636624(int *param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar2;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_24 = auStack_7 + 3;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_006366d1;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = auStack_7 + 3;
  if (param_1[0xd] == 0) {
    uStack_30 = 0;
    FUN_00636704(param_1,&local_10);
    local_c = local_10;
    local_8 = 0xb;
    puVar2 = &local_c;
    FUN_004077e0(PTR_PTR_0078754c,&local_14);
    FUN_006341e0(local_14,puVar2,0);
    puVar1 = puStack_24;
  }
  puStack_24 = puVar1;
  if (*(char *)((int)param_1 + 0x46) == '\0') {
    (**(code **)(*(int *)param_1[0xd] + 0x238))((int *)param_1[0xd],param_1,param_2,param_3);
  }
  else if ((param_1[0x18] != 0) && (param_2 != 0)) {
    (**(code **)(*param_1 + 0x74))(param_1,param_1[0x18],param_2);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_006366d8;
  uStack_2c = 0x6366d0;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

