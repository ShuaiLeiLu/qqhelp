// rea decompile_all
// name: FUN_0062d860
// address: 0x62d860
// body: available
// range: 0x62d860-0x62d938 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62d88a (push 0x62d939 followed by fs-segment stack chaining); handler 0x62d939 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062d860(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
                 undefined4 param_5)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  uStack_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_0062d939;
  puStack_38 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_38;
  local_c = param_3;
  local_8 = param_2;
  FUN_00405374(&local_10,*(undefined4 *)PTR_DAT_00787208);
  uVar1 = *PTR_DAT_007873cc;
  puVar6 = param_4;
  uStack_14._3_1_ = *PTR_DAT_00786cc0;
  FUN_0062d208(local_8,3,local_c,param_4,param_5);
  cVar3 = FUN_0062d018(param_1);
  if (cVar3 == '\0') {
    FUN_0062d3f0(*param_4,local_10,uVar1,&local_20);
    FUN_00405330(param_4,local_20);
  }
  else {
    puVar5 = &local_18;
    iVar4 = FUN_0040579c(*param_4);
    FUN_004054d4(&local_1c,iVar4 + 1);
    FUN_0062d4d0(local_1c,local_10,uStack_14._3_1_,puVar5);
    FUN_00405330(param_4,local_18);
  }
  puVar2 = puStack_38;
  *in_FS_OFFSET = puVar6;
  puStack_38 = &LAB_0062d940;
  FUN_00405300(&local_20,3,puVar2);
  FUN_004052dc(&local_10);
  return;
}

