// rea decompile_all
// name: FUN_0059a5c0
// address: 0x59a5c0
// body: available
// range: 0x59a5c0-0x59a67e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59a5ef (push 0x59a67f followed by fs-segment stack chaining); handler 0x59a67f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059a5c0(undefined4 param_1,undefined4 param_2,byte param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  undefined1 *puVar1;
  byte bVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  char **ppcVar4;
  undefined4 uVar5;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c [2];
  char *local_14;
  undefined1 local_10;
  undefined4 *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  local_20 = 0;
  puStack_30 = (undefined1 *)0x59a5dc;
  FUN_00407374(param_6);
  puStack_30 = (undefined1 *)0x59a5e4;
  FUN_00407374(param_5);
  puStack_34 = &LAB_0059a67f;
  puStack_38 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_38;
  uVar5 = param_5;
  puStack_30 = auStack_7 + 3;
  bVar2 = FUN_0059a700(param_1,param_4,param_2,param_5,param_6);
  if (((bVar2 ^ 1) & param_3) != 0) {
    local_14 = s_ReadLnFromStream_0059a698;
    local_10 = 0xb;
    local_1c[0] = FUN_0042bac8(param_1);
    local_c = local_1c;
    local_8 = 0x10;
    ppcVar4 = &local_14;
    uVar3 = 1;
    FUN_004077e0(PTR_LAB_00786b68,&local_20);
    FUN_0041251c(PTR_PTR_0059546c,1,local_20,uVar3,ppcVar4);
    FUN_00404c50();
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = uVar5;
  puStack_38 = &LAB_0059a686;
  FUN_004052dc(&local_20,uVar5,puVar1);
  FUN_00405f54(&param_5,PTR_DAT_00595348,2);
  return;
}

