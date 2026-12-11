// rea decompile_all
// name: FUN_00421fd0
// address: 0x421fd0
// body: available
// range: 0x421fd0-0x422107 inclusive
// range: 0x42210f-0x422114 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42209b (push 0x422108 followed by fs-segment stack chaining); handler 0x422108 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00421fd0(void)

{
  char cVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  uint in_stack_0000000c;
  LONG LStack00000010;
  undefined1 auStackY_c8 [128];
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  _union_2685 *local_28;
  undefined1 local_24 [6];
  short local_1e;
  SAFEARRAY *local_1c;
  ushort local_16;
  _union_2685 local_14;
  _union_2685 local_c;
  
  puVar5 = local_24 + 0x20;
  puVar4 = local_24 + 0x20;
  cVar1 = FUN_00421be4(in_stack_00000004,&local_16,&local_1c);
  if (cVar1 == '\0') {
    FUN_0041b084(0x80070057);
  }
  cVar1 = FUN_00421be4(in_stack_00000008,&local_1e,local_24);
  if (cVar1 == '\0') {
    cVar1 = FUN_00421ea4(local_1e);
    if ((cVar1 == '\0') && (local_1e != 0x100)) {
      FUN_0041b084(0x80020005);
    }
  }
  if (local_1c->cDims != in_stack_0000000c) {
    FUN_0041b084(0x8002000b);
  }
  uVar2 = (uint)(local_16 & 0xfff);
  if (uVar2 == 0xc) {
    if (local_1e == 0x100) {
      cVar1 = FUN_00421a14(0x100);
      if (cVar1 == '\0') goto LAB_00422087;
    }
    SafeArrayPtrOfIndex(local_1c,&LStack00000010,&local_28);
    FUN_0041b084();
    FUN_0041b874(local_28,in_stack_00000008);
    return;
  }
LAB_00422087:
  VariantInit((VARIANTARG *)&local_14.brecVal);
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_c8 + 0x8c;
  if (uVar2 == 0xc) {
    thunk_FUN_0041bb08(&local_14,in_stack_00000008);
    local_28 = &local_14;
    puVar5 = puVar4;
  }
  else {
    FUN_0041bdc0(&local_14,in_stack_00000008,uVar2);
    if ((uVar2 - 8 < 2) || (uVar2 == 0xd)) {
      local_28 = local_c.byref;
    }
    else {
      local_28 = &local_c;
    }
  }
  SafeArrayPutElement(local_1c,&LStack00000010,local_28);
  FUN_0041b084();
  *in_FS_OFFSET = uVar3;
  FUN_0041b434(&local_14,uVar3,puVar5);
  return;
}

