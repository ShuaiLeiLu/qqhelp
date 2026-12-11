// rea decompile_all
// name: FUN_00430ec0
// address: 0x430ec0
// body: available
// range: 0x430ec0-0x431034 inclusive
// range: 0x431099-0x4310b3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x430ed5 (push 0x4310b4 followed by fs-segment stack chaining); handler 0x4310b4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x430f9e (push 0x431035 followed by fs-segment stack chaining); handler 0x431035 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00430ec0(void)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar4;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_20 = &LAB_004310b4;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_28 = (undefined1 *)0x430ee9;
  local_8 = FUN_004247ec(*(undefined4 *)(in_stack_00000004 + -0x10),
                         *(undefined4 *)(in_stack_00000004 + -8));
  if (local_8 == 0) {
    puStack_28 = (undefined1 *)in_stack_00000004;
    puStack_2c = (undefined1 *)0x430efb;
    FUN_004309e4();
    puVar1 = puStack_28;
    puStack_28 = (undefined1 *)0x430f09;
    FUN_00431a48(*(undefined4 *)(in_stack_00000004 + -4),0xd,puVar1);
  }
  else {
    puStack_28 = (undefined1 *)0x430f1c;
    cVar2 = FUN_00404544(local_8,PTR_PTR_004261f0);
    if (cVar2 != '\0') {
      puStack_28 = (undefined1 *)0x430f32;
      cVar2 = FUN_00404544(local_8,PTR_PTR_0042712c);
      if ((cVar2 == '\0') || ((*(byte *)(local_8 + 0x24) & 4) != 0)) {
        local_c = *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x20);
        puStack_28 = (undefined1 *)0x430f93;
        FUN_00405374(&local_10,*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x2c));
        puStack_2c = &LAB_00431035;
        uStack_30 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_30;
        uVar4 = *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x2c);
        puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00405540(&local_18,*(int *)(in_stack_00000004 + -8) + 0x1a);
        FUN_0040565c(*(int *)(in_stack_00000004 + -4) + 0x2c,3);
        if (*(char *)(in_stack_00000004 + -0x11) != '\0') {
          uVar3 = FUN_004247ec(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x20),
                               *(undefined4 *)(in_stack_00000004 + -8));
          *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x20) = uVar3;
        }
        FUN_00430208(*(undefined4 *)(in_stack_00000004 + -4),local_8);
        *in_FS_OFFSET = &DAT_004310c8;
        *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x20) = local_c;
        FUN_00405330(*(int *)(in_stack_00000004 + -4) + 0x2c,local_10,uVar4,&DAT_0043103c);
        return;
      }
      puStack_28 = (undefined1 *)in_stack_00000004;
      puStack_2c = (undefined1 *)0x430f4e;
      FUN_00430d98(local_8,&local_14);
      if (local_14 != 0) {
        puStack_28 = (undefined1 *)in_stack_00000004;
        puStack_2c = (undefined1 *)0x430f62;
        FUN_004309e4();
        puVar1 = puStack_28;
        puStack_28 = (undefined1 *)0x430f71;
        FUN_00430024(*(undefined4 *)(in_stack_00000004 + -4),local_14,puVar1);
      }
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004310bb;
  puStack_20 = (undefined1 *)0x4310b3;
  FUN_00405300(&local_18,3,puVar1);
  return;
}

