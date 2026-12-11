// rea decompile_all
// name: FUN_007073f0
// address: 0x7073f0
// body: available
// range: 0x7073f0-0x7074bc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x707405 (push 0x7074bd followed by fs-segment stack chaining); handler 0x7074bd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007073f0(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_20 = &LAB_007074bd;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xa0));
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xa0));
  iVar3 = iVar3 + -1;
  if (-1 < iVar3) {
    do {
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xa0) + iVar3 * 0x68)
                   ,&local_c);
      FUN_004055a4(&local_c,s__AutoPlant_007074d8);
      FUN_00405b74(&local_8,local_c);
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_8);
      if ((cVar2 != '\0') &&
         (*(char *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xa0) + 0x18 + iVar3 * 0x68) == '\0'
         )) break;
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_007074c4;
  puStack_20 = (undefined1 *)0x7074b4;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x7074bc;
  FUN_004059e8(&local_8);
  return;
}

