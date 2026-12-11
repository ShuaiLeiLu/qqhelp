// rea decompile_all
// name: FUN_005737d0
// address: 0x5737d0
// body: available
// range: 0x5737d0-0x57387d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005737d0(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,
                 undefined1 param_5,char param_6)

{
  undefined4 uVar1;
  undefined4 uVar2;
  byte bVar3;
  undefined4 auStackY_1804 [1521];
  undefined4 local_28 [4];
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  bVar3 = 0;
  local_18 = *param_2;
  uStack_14 = param_2[1];
  uStack_10 = param_2[2];
  uStack_c = param_2[3];
  local_8 = param_1;
  if (param_6 == '\0') {
    uVar1 = FUN_00573160(param_3,100);
    uVar2 = FUN_00573124(param_3,100);
  }
  else {
    uVar1 = FUN_00573124(param_3,100);
    uVar2 = uVar1;
  }
  FUN_00573508(local_8,&local_18,uVar1,local_28,param_5,uVar2);
  local_18 = local_28[0];
  auStackY_1804[(uint)bVar3 * -2 + 0x5fc] = auStackY_1804[(uint)bVar3 * -2 + 0x5f8];
  auStackY_1804[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5fd] =
       auStackY_1804[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5f9];
  (auStackY_1804 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5fd)[(uint)bVar3 * -2 + 1] =
       (auStackY_1804 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5f9)[(uint)bVar3 * -2 + 1];
  if (param_6 == '\0') {
    uVar1 = FUN_00573160(param_3,0x28);
    uVar2 = FUN_00573124(param_3,0x32);
  }
  else {
    uVar1 = FUN_00573124(param_3,0x32);
    uVar2 = uVar1;
  }
  FUN_00573508(local_8,&local_18,uVar1,param_4,param_5,uVar2);
  return;
}

