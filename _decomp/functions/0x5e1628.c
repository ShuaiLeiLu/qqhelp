// rea decompile_all
// name: FUN_005e1628
// address: 0x5e1628
// body: available
// range: 0x5e1628-0x5e17ac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e163a (push 0x5e17ad followed by fs-segment stack chaining); handler 0x5e17ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e1628(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  int in_stack_00000004;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_005e17ad;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0040c860(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x80),&local_8);
  iVar3 = (**(code **)PTR_DAT_0078665c)(s_chunked_005e17c4,local_8);
  if (iVar3 < 1) {
    if (*(char *)(*(int *)(in_stack_00000004 + -8) + 0x7c) == '\0') {
      cVar2 = FUN_005beb34(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x4c),
                           s_multipart_005e17d4);
      if (cVar2 == '\0') {
        bVar4 = true;
      }
      else {
        bVar4 = (*(byte *)(*(int *)(in_stack_00000004 + -4) + 0x13a) & 1) == 0;
      }
    }
    else {
      iVar3 = *(int *)(*(int *)(in_stack_00000004 + -8) + 0x2c);
      if (iVar3 == 0) {
        bVar4 = *(int *)(*(int *)(in_stack_00000004 + -8) + 0x28) != 0;
      }
      else {
        bVar4 = 0 < iVar3;
      }
    }
  }
  else {
    bVar4 = (*(byte *)(*(int *)(in_stack_00000004 + -4) + 0x13a) & 8) == 0;
  }
  if (bVar4) {
    cVar2 = FUN_0059a348(*(undefined4 *)(*(int *)(in_stack_00000004 + -0xc) + 0xd0),&DAT_005e17e8);
    if ((cVar2 == '\0') &&
       (cVar2 = FUN_0059a348(*(undefined4 *)(*(int *)(in_stack_00000004 + -0xc) + 0xc4),
                             &DAT_005e17e8), cVar2 == '\0')) {
      iVar3 = FUN_005e3a90(*(undefined4 *)(in_stack_00000004 + -8));
      if ((iVar3 / 100 != 1) &&
         ((iVar3 = FUN_005e3a90(*(undefined4 *)(in_stack_00000004 + -8),iVar3 % 100), iVar3 != 0xcc
          && (iVar3 = FUN_005e3a90(*(undefined4 *)(in_stack_00000004 + -8)), iVar3 != 0x130)))) {
        iVar3 = FUN_005e3a90(*(undefined4 *)(in_stack_00000004 + -8));
        if (iVar3 / 100 == 3) {
          FUN_005e15e0(5000,iVar3 % 100,100,in_stack_00000004);
        }
        goto LAB_005e1797;
      }
    }
    if ((*(byte *)(*(int *)(in_stack_00000004 + -4) + 0x139) & 0x20) != 0) {
      FUN_005e15e0(100);
    }
  }
LAB_005e1797:
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_005e17b4;
  puStack_18 = (undefined1 *)0x5e17ac;
  FUN_004052dc(&local_8,uStack_1c,puVar1);
  return;
}

