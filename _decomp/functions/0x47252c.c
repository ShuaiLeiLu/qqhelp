// rea decompile_all
// name: FUN_0047252c
// address: 0x47252c
// body: available
// range: 0x47252c-0x472642 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047252c(int param_1,undefined1 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 local_26;
  undefined4 local_22;
  undefined4 local_1e;
  undefined4 local_1a;
  int local_16;
  undefined4 local_12;
  undefined4 local_e;
  undefined1 local_a;
  undefined1 local_9;
  int local_8;
  
  local_a = (undefined1)param_3;
  *(undefined4 *)(param_1 + 0x14) = 0;
  uVar3 = (uint)(*(char *)(param_1 + 0x18) == '\x01');
  local_9 = param_2;
  local_8 = param_1;
  if (*(char *)(param_1 + 0x1c) != '\0') {
    iVar1 = FUN_00471e38(param_1,param_2,param_3);
    iVar1 = *(int *)(local_8 + 0x10) - iVar1;
    *(int *)(local_8 + 0x14) = iVar1;
    if (iVar1 < 0) {
      *(undefined4 *)(local_8 + 0x14) = 0;
    }
  }
  local_26 = 0x1c;
  local_22 = 0x17;
  local_1e = 0;
  if (*(int *)(local_8 + 0x14) < 1) {
    local_1a = 0;
  }
  else {
    local_1a = *(undefined4 *)(local_8 + 0x10);
  }
  local_16 = FUN_00471e38(local_8,local_9,local_a);
  local_16 = local_16 + 1;
  local_12 = *(undefined4 *)(local_8 + 0xc);
  local_e = local_12;
  FUN_00472424(*(undefined1 *)(local_8 + 0x44));
  *(undefined1 *)(local_8 + 0x44) = 0;
  uVar5 = 0xffffffff;
  puVar4 = &local_26;
  uVar2 = FUN_00460b1c(*(undefined4 *)(local_8 + 4));
  (**(code **)PTR_DAT_00787064)();
  FUN_004722a8(local_8,*(undefined4 *)(local_8 + 0xc));
  iVar1 = FUN_00471e38(local_8,1,0,uVar2,uVar3,puVar4,uVar5);
  uVar3 = (iVar1 * 9) / 10;
  *(short *)(local_8 + 10) = (short)uVar3;
  if (*(char *)(local_8 + 0x1f) != '\0') {
    *(short *)(local_8 + 8) = (short)((uVar3 & 0xffff) / 10);
  }
  return;
}

