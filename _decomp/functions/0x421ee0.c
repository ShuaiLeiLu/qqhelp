// rea decompile_all
// name: FUN_00421ee0
// address: 0x421ee0
// body: available
// range: 0x421ee0-0x421f9f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x421f2c (push 0x421fa0 followed by fs-segment stack chaining); handler 0x421fa0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_00421ee0(void)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  uint in_stack_0000000c;
  LONG LStack00000010;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puVar2;
  undefined1 *puVar3;
  void *local_20;
  SAFEARRAY *local_1c;
  ushort local_16;
  _union_2683 local_14;
  
  puVar3 = (undefined1 *)((int)register0x00000010 + 0xfffffffc);
  puVar2 = (undefined1 *)((int)register0x00000010 + 0xfffffffc);
  cVar1 = FUN_00421be4(in_stack_00000008,&local_16,&local_1c);
  if (cVar1 == '\0') {
    FUN_0041b084(0x80070057);
  }
  if (local_1c->cDims != in_stack_0000000c) {
    FUN_0041b084(0x8002000b);
  }
  puStack_2c = (undefined1 *)0x421f21;
  VariantInit((VARIANTARG *)&local_14);
  puStack_2c = &LAB_00421fa0;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if ((local_16 & 0xfff) == 0xc) {
    SafeArrayPtrOfIndex(local_1c,&LStack00000010,&local_20);
    FUN_0041b084();
    FUN_0041b874(&local_14,local_20);
    puVar3 = puVar2;
  }
  else {
    SafeArrayGetElement(local_1c,&LStack00000010,(void *)((int)&local_14.n2 + 8));
    FUN_0041b084();
    local_14.n2.vt = local_16 & 0xfff;
  }
  FUN_0041b874(in_stack_00000004,&local_14);
  *in_FS_OFFSET = uStack_30;
  puStack_2c = (undefined1 *)0x421f9f;
  FUN_0041b434(&local_14,uStack_30,puVar3);
  return;
}

