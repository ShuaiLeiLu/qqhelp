// rea decompile_all
// name: FUN_005cf808
// address: 0x5cf808
// body: available
// range: 0x5cf808-0x5cf92f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cf820 (push 0x5cf930 followed by fs-segment stack chaining); handler 0x5cf930 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cf808(void)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  code *pcVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  piVar6 = (int *)(in_stack_00000004 + -4);
  puStack_18 = &LAB_005cf930;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  *(undefined1 *)(*piVar6 + 5) = 0;
  iVar3 = FUN_0059ab04();
  if (iVar3 == 1) {
    FUN_00405374(&local_8,s_secur32_dll_005cf944);
  }
  else {
    FUN_00405374(&local_8,s_security_dll_005cf958);
  }
  iVar3 = FUN_0041440c(local_8,0x8000);
  *(int *)(*piVar6 + 0xc) = iVar3;
  if (iVar3 != 0) {
    pcVar4 = (code *)FUN_00597548(iVar3,s_InitSecurityInterfaceA_005cf970);
    uVar5 = (*pcVar4)();
    *(undefined4 *)(*piVar6 + 8) = uVar5;
    iVar3 = *(int *)(*piVar6 + 8);
    if (((((*(int *)(iVar3 + 0x44) == 0) || (*(int *)(iVar3 + 0x40) == 0)) ||
         (*(int *)(iVar3 + 0x24) == 0)) ||
        ((((*(int *)(iVar3 + 0x10) == 0 || (*(int *)(iVar3 + 0xc) == 0)) ||
          ((*(int *)(iVar3 + 0x18) == 0 ||
           ((*(int *)(iVar3 + 0x1c) == 0 || (*(int *)(iVar3 + 0x30) == 0)))))) ||
         (*(int *)(iVar3 + 0x34) == 0)))) ||
       (((*(int *)(iVar3 + 0x2c) == 0 || (*(int *)(iVar3 + 0x38) == 0)) ||
        (*(int *)(iVar3 + 0x3c) == 0)))) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
    *(undefined1 *)(*piVar6 + 5) = uVar2;
    if (*(int *)(*(int *)(*piVar6 + 8) + 100) == 0) {
      uVar5 = FUN_00597548(*(undefined4 *)(*piVar6 + 0xc),s_EncryptMessage_005cf990);
      *(undefined4 *)(*(int *)(*piVar6 + 8) + 100) = uVar5;
    }
    if (*(int *)(*(int *)(*piVar6 + 8) + 0x68) == 0) {
      uVar5 = FUN_00597548(*(undefined4 *)(*piVar6 + 0xc),s_DecryptMessage_005cf9a8);
      *(undefined4 *)(*(int *)(*piVar6 + 8) + 0x68) = uVar5;
    }
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_005cf937;
  puStack_18 = (undefined1 *)0x5cf92f;
  FUN_004052dc(&local_8,uStack_1c,puVar1);
  return;
}

