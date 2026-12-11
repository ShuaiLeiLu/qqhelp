// rea decompile_all
// name: FUN_004b4120
// address: 0x4b4120
// body: available
// range: 0x4b4120-0x4b4203 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4b41f4 to 0x4b4030 FUN_004b4030 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b4120(void)

{
  int iVar1;
  uint uVar2;
  undefined4 in_stack_00000000;
  int *in_stack_00000004;
  byte *in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined4 in_stack_00000018;
  undefined *puVar3;
  undefined4 uVar4;
  undefined1 **ppuVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  undefined1 local_34 [2];
  undefined1 auStack_32 [30];
  undefined1 *local_14;
  undefined1 *local_10;
  uint local_c;
  uint local_8;
  
  local_c = (uint)in_stack_00000008[1];
  for (uVar2 = local_c; uVar2 != 0; uVar2 = uVar2 - 1) {
  }
  local_14 = local_34 + -0xc;
  local_8 = (uint)in_stack_00000008[2];
  for (uVar2 = local_8; uVar2 != 0; uVar2 = uVar2 - 1) {
  }
  uVar2 = (uint)*in_stack_00000008;
  if ((uVar2 == 4) &&
     ((local_8 = local_8 + 1, in_stack_00000008[3] == 9 || (in_stack_00000008[3] == 0xd)))) {
    uVar2 = 8;
  }
  local_10 = local_34 + -0xc;
  uVar7 = 0;
  puVar6 = local_34;
  uVar4 = 0;
  FUN_004b4110();
  ppuVar5 = &local_14;
  puVar3 = &DAT_007762c8;
  iVar1 = (**(code **)(*in_stack_00000004 + 0x18))();
  if (iVar1 == 0) {
    return;
  }
  FUN_004b4030(iVar1,local_34,in_stack_00000000,in_stack_00000004,in_stack_0000000c,puVar3,uVar4,
               uVar2,ppuVar5,in_stack_00000018,puVar6,uVar7);
  return;
}

