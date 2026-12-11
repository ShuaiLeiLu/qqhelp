// rea decompile_all
// name: FUN_0041b450
// address: 0x41b450
// body: available
// range: 0x41b450-0x41b543 inclusive
// range: 0x41b54b-0x41b550 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41b4a6 (push 0x41b544 followed by fs-segment stack chaining); handler 0x41b544 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041b450(void)

{
  ushort uVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  ushort *in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined4 uStack00000010;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puVar3;
  undefined1 *puVar4;
  VARIANTARG local_1c;
  VARIANTARG *local_c;
  undefined4 local_8;
  
  puVar3 = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  if (*in_stack_00000008 == 0x400c) {
    puStack_2c = (undefined1 *)in_stack_0000000c;
    uStack_30 = *(undefined4 *)(in_stack_00000008 + 4);
    FUN_0041b450();
    return;
  }
  if (in_stack_00000004 == 0) {
    local_c = (VARIANTARG *)0x0;
  }
  else {
    puStack_2c = (undefined1 *)0x41b495;
    VariantInit(&local_1c);
    local_c = &local_1c;
  }
  puStack_2c = &LAB_0041b544;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uVar1 = *in_stack_00000008;
  if (uVar1 < 0x102) {
    if ((uVar1 == 0x101) || ((uVar1 == 9 || (uVar1 == 0xd)))) {
LAB_0041b4d0:
      puVar4 = (undefined1 *)((int)register0x00000010 + -4);
      if (DAT_0078abc0 != (code *)0x0) {
        (*DAT_0078abc0)();
        puVar4 = puVar3;
      }
      goto LAB_0041b51b;
    }
  }
  else if ((uVar1 == 0x4009) || (uVar1 == 0x400d)) goto LAB_0041b4d0;
  cVar2 = FUN_0042368c(uVar1,&local_8);
  if (cVar2 == '\0') {
    FUN_0041ac98();
  }
  else {
    (**(code **)(*local_8 + 0x10))
              (local_8,local_c,in_stack_00000008,&uStack00000010,in_stack_0000000c);
  }
LAB_0041b51b:
  *in_FS_OFFSET = uStack_30;
  if (local_c != (VARIANTARG *)0x0) {
    puStack_2c = (undefined1 *)0x41b53b;
    FUN_0041b874(in_stack_00000004,local_c,puVar4);
    puStack_2c = (undefined1 *)0x41b543;
    FUN_0041b434(&local_1c);
  }
  return;
}

