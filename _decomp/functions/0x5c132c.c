// rea decompile_all
// name: FUN_005c132c
// address: 0x5c132c
// body: available
// range: 0x5c132c-0x5c13e0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c1347 (push 0x5c13e1 followed by fs-segment stack chaining); handler 0x5c13e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c132c(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 *puVar2;
  int *in_FS_OFFSET;
  int iStack_24;
  undefined1 *puStack_20;
  int iStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_1c = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  puStack_20 = &LAB_005c13e1;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  puVar2 = (undefined4 *)(param_3 >> 0x1f);
  iVar1 = FUN_00598a68(param_2,puVar2,param_3,param_3,puVar2);
  if (0 < iVar1) {
    FUN_00406a34(&local_8,PTR_DAT_005952f4,1,iVar1);
    FUN_00594f1c(PTR_DAT_00594ebc,param_2,&local_8,0,iVar1);
    puVar2 = &local_c;
    FUN_005c13f0(param_1,local_8,0);
    FUN_00406b9c(&local_8,local_c,PTR_DAT_005952f4);
    if (*(int *)(param_1 + 0x30) != 0) {
      FUN_00594fb4(PTR_DAT_00594ebc,*(int *)(param_1 + 0x30),local_8,0,0xffffffff);
    }
  }
  *in_FS_OFFSET = (int)puVar2;
  puStack_20 = &LAB_005c13e8;
  iStack_24 = 0x5c13e0;
  FUN_00405f54(&local_c,PTR_DAT_005952f4,2);
  return;
}

