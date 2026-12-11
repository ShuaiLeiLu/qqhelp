// rea decompile_all
// name: FUN_00648524
// address: 0x648524
// body: available
// range: 0x648524-0x6485a6 inclusive
// range: 0x6485ac-0x6485b5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64853c (push 0x6485a7 followed by fs-segment stack chaining); handler 0x6485a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_00648524(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,undefined4 param_5,
            undefined4 param_6,undefined4 *param_7,undefined4 param_8,undefined4 param_9)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined *puStack_20;
  undefined1 *puStack_1c;
  int iStack_18;
  undefined4 uStack_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iStack_18 = param_4;
  puStack_20 = &DAT_006485a7;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = param_3;
  if (*(short *)(param_4 + 0xca) != 0) {
    uVar2 = FUN_00647868(&DAT_00785c24,4,*param_7);
    uStack_8 = CONCAT13(uVar2,(undefined3)uStack_8);
    (**(code **)(param_4 + 200))
              (*(undefined4 *)(param_4 + 0xcc),param_4,param_5,param_9,param_8,(int)&uStack_8 + 3,
               param_6);
    *param_7 = *(undefined4 *)(&DAT_00785c24 + (uStack_8 >> 0x18) * 4);
    puVar1 = puStack_1c;
  }
  puStack_1c = puVar1;
  FUN_00648470();
  *in_FS_OFFSET = uStack_24;
  return 0;
}

