// rea decompile_all
// name: FUN_004977fc
// address: 0x4977fc
// body: available
// range: 0x4977fc-0x497908 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x49780e (push 0x49792c followed by fs-segment stack chaining); handler 0x49792c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x49787b (push 0x497909 followed by fs-segment stack chaining); handler 0x497909 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004977fc(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_0049792c;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_20 = (undefined1 *)0x497822;
  puStack_20 = (undefined1 *)FUN_00429bc8(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x23c))
  ;
  puStack_24 = (undefined1 *)0x497836;
  FUN_00406a34(&local_8,PTR_DAT_004977d8,1);
  puStack_20 = (undefined1 *)0x49784a;
  puStack_20 = (undefined1 *)FUN_00429bc8(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x23c))
  ;
  puStack_24 = (undefined1 *)0x497856;
  uVar2 = FUN_00460b1c(*(undefined4 *)(in_stack_00000004 + -4));
  puVar1 = puStack_20;
  puStack_20 = (undefined1 *)0x49785f;
  FUN_0043e7e8(uVar2,puVar1,local_8);
  puStack_20 = (undefined1 *)0x497870;
  (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x23c) + 0x20))();
  puStack_24 = &LAB_00497909;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_00429bc8(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x23c));
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      piVar4 = (int *)FUN_0049ac2c(*(undefined4 *)(in_stack_00000004 + -4),
                                   *(undefined4 *)(local_8 + iVar5 * 4));
      (**(code **)(*piVar4 + 0x14))(piVar4,iVar5);
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (*(short *)(*(int *)(in_stack_00000004 + -4) + 0x2da) != 0) {
    (**(code **)(*(int *)(in_stack_00000004 + -4) + 0x2d8))
              (*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x2dc),
               *(undefined4 *)(in_stack_00000004 + -4));
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00497910;
  piVar4 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x23c);
  iVar3 = *piVar4;
  puStack_24 = (undefined1 *)0x4978fb;
  (**(code **)(iVar3 + 0x24))(piVar4,iVar3,puVar1);
  *(undefined1 *)(*(int *)(in_stack_00000004 + -4) + 0x295) = 0;
  return;
}

