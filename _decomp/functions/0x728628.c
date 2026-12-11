// rea decompile_all
// name: FUN_00728628
// address: 0x728628
// body: available
// range: 0x728628-0x7286fa inclusive
// range: 0x728705-0x728722 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72863d (push 0x728723 followed by fs-segment stack chaining); handler 0x728723 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72864b (push 0x7286fb followed by fs-segment stack chaining); handler 0x7286fb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00728628(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_20 = &LAB_00728723;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_007286fb;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  *(undefined4 *)(in_stack_00000004 + -4) = 0;
  *(undefined4 *)(in_stack_00000004 + -8) = 0;
  *(undefined4 *)(in_stack_00000004 + -0xc) = 0;
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x10) + 0x334));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      iVar3 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 0x334) + 4 + iVar4 * 0x18);
      if (0 < iVar3) {
        FUN_0040d0a8(iVar3,&local_c);
        FUN_004055a4(&local_c,s__croptype_0072873c);
        FUN_00405b74(&local_8,local_c);
        iVar3 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))(*(int **)PTR_DAT_00786550,local_8);
        if (iVar3 == 1) {
          *(int *)(in_stack_00000004 + -4) = *(int *)(in_stack_00000004 + -4) + 1;
        }
        else if (iVar3 == 2) {
          *(int *)(in_stack_00000004 + -8) = *(int *)(in_stack_00000004 + -8) + 1;
        }
        else if (iVar3 == 3) {
          *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0xc) + 1;
        }
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0072872a;
  puStack_20 = (undefined1 *)0x72871a;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x728722;
  FUN_004059e8(&local_8);
  return;
}

