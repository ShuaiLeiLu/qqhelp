// rea decompile_all
// name: FUN_00635440
// address: 0x635440
// body: available
// range: 0x635440-0x6354d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x635460 (push 0x6354d8 followed by fs-segment stack chaining); handler 0x6354d8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00635440(int *param_1,undefined4 param_2,char param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_28 = &LAB_006354d8;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_5 = param_3;
  cVar2 = (**(code **)(*param_1 + 0x98))();
  if (cVar2 == '\0') {
    FUN_00635568(param_1);
  }
  iVar3 = (**(code **)(*param_1 + 0x54))(param_1,param_2);
  if (iVar3 < 0) {
    if (local_5 != '\0') {
      iVar3 = param_1[0xc];
      FUN_004077e0(PTR_PTR_007873e4,&local_c);
      local_10 = 0xb;
      local_14 = param_2;
      FUN_006341e0(local_c,&local_14,0,iVar3);
    }
  }
  else {
    (**(code **)(*param_1 + 0x18))(param_1,iVar3);
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_006354df;
  puStack_28 = (undefined1 *)0x6354d7;
  FUN_004052dc(&local_c,uStack_2c,puVar1);
  return;
}

