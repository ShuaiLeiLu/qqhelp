// rea decompile_all
// name: FUN_00594770
// address: 0x594770
// body: available
// range: 0x594770-0x59485a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59478a (push 0x59485b followed by fs-segment stack chaining); handler 0x59485b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00594770(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_1c = &LAB_0059485b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_004052dc(&DAT_0078ceb8);
  DAT_0078ceb0 = 0;
  DAT_0078ceb1 = 0;
  DAT_0078ceb2 = 0x2c;
  DAT_0078ceb3 = 0x2e;
  DAT_0078ceb4 = 0;
  DAT_0078ceb5 = 0x2f;
  FUN_00405330(&DAT_0078cebc,s_m_d_yy_00594870);
  FUN_00405330(&DAT_0078cec0,s_mmmm_d__yyyy_00594880);
  DAT_0078ceb6 = 0x3a;
  FUN_00405330(&DAT_0078cec4,&DAT_00594898);
  FUN_00405330(&DAT_0078cec8,&DAT_005948a4);
  FUN_004052dc(&local_8);
  FUN_00405374(&local_10,&DAT_005948b0);
  FUN_00405374(&local_c,s_AMPM_005948bc);
  puVar5 = &DAT_005948cc;
  uVar4 = local_c;
  uVar6 = local_10;
  uVar7 = local_8;
  FUN_0040565c(&DAT_0078cecc,4);
  uVar1 = local_c;
  uVar2 = local_10;
  uVar3 = local_8;
  FUN_0040565c(&DAT_0078ced0,4);
  DAT_0078ceb7 = 0x2c;
  *in_FS_OFFSET = uVar1;
  FUN_00405300(&local_10,3,uVar2,&LAB_00594862,uVar3,uVar4,puVar5,uVar6,uVar7);
  return;
}

