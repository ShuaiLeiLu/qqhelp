// rea decompile_all
// name: FUN_0064cb04
// address: 0x64cb04
// body: available
// range: 0x64cb04-0x64cb80 inclusive
// range: 0x64cbb9-0x64cbd9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64cb23 (push 0x64cbda followed by fs-segment stack chaining); handler 0x64cbda lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64cb54 (push 0x64cb81 followed by fs-segment stack chaining); handler 0x64cb81 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064cb04(int *param_1,undefined1 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_28 = &LAB_0064cbda;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_2c;
  puVar3 = (undefined1 *)((int)register0x00000010 + -4);
  local_9 = param_2;
  local_8 = param_1;
  if (*(char *)((int)param_1 + 0x1ee) != '\0') {
    puStack_30 = (undefined1 *)0x64cb3f;
    FUN_004077e0(PTR_PTR_0078675c,&local_10);
    puStack_30 = (undefined1 *)0x64cb49;
    FUN_00634134(local_10,0);
    puVar3 = puStack_24;
  }
  puStack_24 = puVar3;
  puStack_34 = &LAB_0064cb81;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00647908(local_9);
  piVar1 = (int *)local_8[0x5e];
  (**(code **)(*piVar1 + 0xa4))();
  FUN_00407410();
  uVar2 = uStack_38;
  *in_FS_OFFSET = piVar1;
  uStack_38 = 0x64cbc4;
  (**(code **)(*local_8 + 0x25c))(local_8,*local_8,uVar2);
  puVar3 = puStack_2c;
  *in_FS_OFFSET = puStack_34;
  puStack_2c = &LAB_0064cbe1;
  puStack_30 = (undefined1 *)0x64cbd9;
  FUN_004052dc(&local_10,puStack_34,puVar3);
  return;
}

