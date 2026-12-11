// rea decompile_all
// name: FUN_006134ec
// address: 0x6134ec
// body: available
// range: 0x6134ec-0x6135ae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x613509 (push 0x6135af followed by fs-segment stack chaining); handler 0x6135af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006134ec(int param_1,int *param_2)

{
  undefined1 *puVar1;
  byte bVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined2 local_e;
  undefined1 local_c;
  undefined2 local_b;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_24 = &LAB_006135af;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_2;
  bVar2 = FUN_0061abc8(*(undefined4 *)(param_1 + 4));
  if (bVar2 == 0) {
    FUN_004077e0(&PTR_DAT_0060eaf8,&local_14);
    FUN_0060edc0(local_14);
  }
  local_e = DAT_006135bc;
  local_c = DAT_006135be;
  local_b = *(undefined2 *)((int)&DAT_0078553c + (uint)bVar2 * 3 + 1);
  local_9 = *(undefined1 *)((int)&DAT_0078553c + (uint)bVar2 * 3 + 3);
  FUN_006134b0(param_1);
  (**(code **)(*local_8 + 0x10))(local_8,&local_e,6);
  (**(code **)(*local_8 + 0x10))(local_8,param_1 + 8,7);
  if ((*(byte *)(param_1 + 0xc) & 0x80) == 0x80) {
    FUN_00612574(*(undefined4 *)(param_1 + 0x10),local_8);
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_006135b6;
  puStack_24 = (undefined1 *)0x6135ae;
  FUN_004052dc(&local_14,uStack_28,puVar1);
  return;
}

