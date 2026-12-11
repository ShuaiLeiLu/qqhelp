// rea decompile_all
// name: FUN_006c75cc
// address: 0x6c75cc
// body: available
// range: 0x6c75cc-0x6c76ce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c75ef (push 0x6c76cf followed by fs-segment stack chaining); handler 0x6c76cf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c75cc(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_20 = (undefined1 *)0x6c75e4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_24 = &LAB_006c76cf;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  if (*PTR_DAT_0078645c == '\0') {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    cVar2 = (**(code **)(**(int **)(param_1 + 0x324) + 200))();
    if (cVar2 == '\0') {
      FUN_004055e8(&local_10,local_8,&DAT_006c76e4);
      FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),local_10,&DAT_006c76fc);
    }
    else {
      FUN_004055e8(&local_c,local_8,&DAT_006c76e4);
      FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),local_c,&DAT_006c76f0);
    }
    cVar2 = (**(code **)(**(int **)(param_1 + 0x328) + 200))();
    if (cVar2 == '\0') {
      FUN_004055e8(&local_18,local_8,&DAT_006c7708);
      FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),local_18,&DAT_006c76fc);
    }
    else {
      FUN_004055e8(&local_14,local_8,&DAT_006c7708);
      FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),local_14,&DAT_006c76f0);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_006c76d6;
  puStack_24 = (undefined1 *)0x6c76ce;
  FUN_00405300(&local_18,5,puVar1);
  return;
}

