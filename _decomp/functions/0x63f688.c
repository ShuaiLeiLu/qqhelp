// rea decompile_all
// name: FUN_0063f688
// address: 0x63f688
// body: available
// range: 0x63f688-0x63f704 inclusive
// range: 0x63f70c-0x63f74c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63f6d3 (push 0x63f705 followed by fs-segment stack chaining); handler 0x63f705 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063f688(int *param_1,char param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if ((*(byte *)(param_1 + 7) & 2) == 0) {
    puStack_10 = (undefined1 *)0x63f6b1;
    cVar2 = FUN_0063f670(param_1);
    if (param_2 != cVar2) {
      if (param_2 != '\0') {
        puStack_10 = (undefined1 *)0x63f6c8;
        (**(code **)(*param_1 + 0xf0))();
        puStack_14 = &LAB_0063f705;
        uStack_18 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_18;
        puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*param_1 + 0x16c))(param_1,0);
        puVar1 = puStack_10;
        *in_FS_OFFSET = uStack_18;
        puStack_10 = (undefined1 *)0x63f749;
        if (*(char *)((int)param_1 + 0x9d) != '\f') {
          puStack_14 = (undefined1 *)0x63f704;
          FUN_0063f788(param_1,uStack_18,puVar1);
        }
        return;
      }
      if ((*(byte *)(param_1 + 7) & 8) == 0) {
        puStack_10 = (undefined1 *)0x63f720;
        (**(code **)(*param_1 + 0xe0))();
      }
      puStack_10 = (undefined1 *)0x63f72a;
      FUN_0063f2a8(param_1,0);
      puStack_10 = (undefined1 *)0x63f735;
      (**(code **)(*param_1 + 0x9c))();
      if ((*(byte *)(param_1 + 7) & 8) == 0) {
        puStack_10 = (undefined1 *)0x63f749;
        (**(code **)(*param_1 + 0xbc))();
      }
    }
  }
  else {
    *(char *)((int)param_1 + 0xa3) = param_2;
  }
  return;
}

