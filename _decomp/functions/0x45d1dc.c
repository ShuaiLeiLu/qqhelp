// rea decompile_all
// name: FUN_0045d1dc
// address: 0x45d1dc
// body: available
// range: 0x45d1dc-0x45d2ba inclusive
// range: 0x45d2c2-0x45d2de inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45d257 (push 0x45d2bb followed by fs-segment stack chaining); handler 0x45d2bb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d1dc(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  if ((((char)param_1[0x6a] != '\0') && (*(char *)((int)param_1 + 0x1a7) != '\0')) &&
     (param_1[0x5f] != 0)) {
    puStack_1c = (undefined1 *)0x45d220;
    (**(code **)(*(int *)param_1[0x5f] + 0x2c))((int *)param_1[0x5f],0);
  }
  puStack_20 = (undefined1 *)0x45d226;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_0045d188();
  if (cVar2 != '\0') {
    puStack_1c = (undefined1 *)0x45d23d;
    (**(code **)(*param_1 + 0x8c))(param_1,param_3);
    puStack_1c = (undefined1 *)0x45d249;
    uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
    puStack_20 = &LAB_0045d2bb;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0045d018(1);
    FUN_0045d018(2);
    FUN_0045d018(3);
    FUN_0045d018(4);
    FUN_0045d018(5);
    FUN_0045d018(6);
    FUN_0045d018(0);
    FUN_004045b4(param_1);
    puVar1 = puStack_1c;
    *in_FS_OFFSET = uStack_24;
    puStack_1c = (undefined1 *)0x45d2c2;
    puStack_20 = (undefined1 *)0x45d2ba;
    FUN_004043ac(uVar3,uStack_24,puVar1);
    return;
  }
  if (*(char *)((int)param_1 + 0x1a6) != '\0') {
    puStack_1c = (undefined1 *)0x45d2da;
    FUN_004045b4(param_1);
  }
  return;
}

