// rea decompile_all
// name: FUN_00475694
// address: 0x475694
// body: available
// range: 0x475694-0x47573b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4756ab (push 0x47573c followed by fs-segment stack chaining); handler 0x47573c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00475694(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_0047573c;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == *(int *)(param_1 + 0x220)) goto LAB_00475726;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == 0) goto LAB_004756ff;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_1 == param_2) {
LAB_004756de:
    puStack_18 = puVar1;
    FUN_004077e0(PTR_PTR_007874a4,&local_8);
    FUN_004124e0(PTR_DAT_00426080,1,local_8);
    FUN_00404c50();
    puVar1 = puStack_18;
  }
  else {
    iVar3 = FUN_00471a10(param_2);
    puVar1 = puStack_18;
    if (param_1 != iVar3) goto LAB_004756de;
    if ((*(byte *)(param_1 + 0x1c) & 1) == 0) {
      cVar2 = FUN_004045b4(param_2);
      puVar1 = puStack_18;
      if (cVar2 == '\0') goto LAB_004756de;
    }
  }
LAB_004756ff:
  puStack_18 = puVar1;
  *(int *)(param_1 + 0x220) = param_2;
  puVar1 = puStack_18;
  if ((*(byte *)(param_1 + 0x1c) & 1) == 0) {
    if (*(char *)(param_1 + 0x22e) != '\0') {
      FUN_00475a54(param_1);
    }
    FUN_004045b4(param_1);
    puVar1 = puStack_18;
  }
LAB_00475726:
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00475743;
  puStack_1c = (undefined1 *)0x47573b;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

