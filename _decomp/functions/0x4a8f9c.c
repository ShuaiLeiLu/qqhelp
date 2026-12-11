// rea decompile_all
// name: FUN_004a8f9c
// address: 0x4a8f9c
// body: available
// range: 0x4a8f9c-0x4a910e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a8fc0 (push 0x4a910f followed by fs-segment stack chaining); handler 0x4a910f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a8f9c(int param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 4;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_004a910f;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (ram0x00777a58 == (int *)0x0) {
    local_28 = (undefined4 *)0x4a8fdc;
    register0x00000000 = (int *)FUN_00472e74(PTR_PTR_004a8d28,1,*(undefined4 *)PTR_DAT_007870d0);
    puVar2 = local_1c;
  }
  local_1c = puVar2;
  ram0x00777a58[199] = param_1;
  local_28 = &local_8;
  FUN_00483148(param_1,(int)register0x00000010 + -0x14);
  local_c = 0xb;
  FUN_004aaed8(0x1d,&local_10,0);
  local_28 = (undefined4 *)0x4a9021;
  FUN_0045a1e0(ram0x00777a58[0xbe],local_8);
  local_28 = (undefined4 *)0x4a902e;
  FUN_004aaebc(0xb,(int)register0x00000010 + -0x18);
  local_28 = (undefined4 *)0x4a9038;
  FUN_0045a1e0(ram0x00777a58,unaff_ESI);
  local_28 = (undefined4 *)0x4a9045;
  FUN_004aaebc(0xc,&local_1c);
  local_28 = (undefined4 *)0x4a9055;
  FUN_0045a1e0(ram0x00777a58[0xc1],local_1c);
  local_28 = (undefined4 *)0x4a9065;
  FUN_0045a1e0(ram0x00777a58[0xc3],*(undefined4 *)(param_1 + 0x30));
  local_28 = (undefined4 *)0x4a9072;
  FUN_004aaebc(0xd,&local_20);
  local_28 = (undefined4 *)0x4a9082;
  FUN_0045a1e0(ram0x00777a58[0xc2],local_20);
  local_28 = (undefined4 *)0x4a908f;
  FUN_004aaebc(0x10,&local_24);
  local_28 = (undefined4 *)0x4a909f;
  FUN_0045a1e0(ram0x00777a58[0xc5],local_24);
  local_28 = (undefined4 *)0x4a90ac;
  FUN_004aaebc(0x11,&local_28);
  puVar1 = local_28;
  local_28 = (undefined4 *)0x4a90bc;
  FUN_0045a1e0(ram0x00777a58[0xc6],puVar1);
  local_28 = (undefined4 *)0x4a90dc;
  FUN_00473c98(ram0x00777a58,
               *(int *)(ram0x00777a58[0xbe] + 0x44) + *(int *)(ram0x00777a58[0xbe] + 0x4c) +
               *(int *)(ram0x00777a58[0xc0] + 0x4c));
  local_28 = (undefined4 *)0x4a90e6;
  (**(code **)(*ram0x00777a58 + 0xec))();
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_004a9116;
  local_20 = (undefined1 *)0x4a9106;
  FUN_00405300(&local_28,6,puVar2);
  local_20 = (undefined1 *)0x4a910e;
  FUN_004052dc(&local_8);
  return;
}

