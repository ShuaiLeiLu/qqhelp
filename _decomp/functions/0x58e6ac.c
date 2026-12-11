// rea decompile_all
// name: FUN_0058e6ac
// address: 0x58e6ac
// body: available
// range: 0x58e6ac-0x58e7ee inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58e6c8 (push 0x58e7ef followed by fs-segment stack chaining); handler 0x58e7ef lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058e6ac(int *param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined *puVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = &LAB_0058e7ef;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  cVar1 = (**(code **)(*param_1 + 0x7c))();
  if (cVar1 == '\t') {
    FUN_00405374(&local_8,s_ELEMENT_0058e804);
  }
  else if (cVar1 == '\n') {
    FUN_00405374(&local_8,s_ATTLIST_0058e814);
  }
  else if (cVar1 == '\v') {
    FUN_00405374(&local_8,s_ENTITY_0058e824);
  }
  else if (cVar1 == '\f') {
    FUN_00405374(&local_8,s_NOTATION_0058e834);
  }
  else {
    FUN_004077e0(&PTR_DAT_00588ffc,&local_c);
    FUN_004124e0(PTR_DAT_00425cf8,1,local_c);
    FUN_00404c50();
  }
  puVar4 = &DAT_0058e854;
  (**(code **)(*param_1 + 0x14))(param_1,&local_14,*param_1,&DAT_0058e854,local_8,&DAT_0058e848);
  puVar2 = &DAT_0058e854;
  uVar3 = local_14;
  FUN_0040565c(&local_10,5);
  FUN_00584e84(param_2,local_10);
  (**(code **)(*param_1 + 0x5c))(param_1,param_2,*param_1,puVar2,uVar3);
  (**(code **)(*param_1 + 0x4c))(param_1,&local_1c);
  FUN_004055e8(&local_18,&DAT_0058e860,local_1c);
  FUN_00584e84(param_2,local_18);
  FUN_0042bac8(param_2);
  FUN_0058ad98(param_1);
  *in_FS_OFFSET = puVar2;
  FUN_004052dc(&local_1c,puVar2,puVar4,&LAB_0058e7f6);
  FUN_004052dc(&local_18);
  FUN_004052dc(&local_14);
  FUN_00405300(&local_10,2);
  FUN_004052dc(&local_8);
  return;
}

