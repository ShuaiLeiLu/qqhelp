// rea decompile_all
// name: FUN_00481768
// address: 0x481768
// body: available
// range: 0x481768-0x4817f5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00481768(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte bVar7;
  undefined1 local_184;
  byte abStack_183 [127];
  byte local_104 [128];
  byte local_84;
  byte local_83 [127];
  
  bVar7 = 0;
  (**(code **)(*param_1 + 0xc))(param_1,&local_84,1);
  (**(code **)(*param_1 + 0xc))(param_1,local_83,local_84);
  pbVar5 = local_83 + (uint)bVar7 * -2;
  uVar2 = (uint)local_84;
  pbVar4 = pbVar5;
  pbVar6 = pbVar5;
  do {
    *pbVar6 = *pbVar4 ^ local_84 ^ 0xeb;
    uVar2 = uVar2 - 1;
    pbVar4 = pbVar4 + (uint)bVar7 * -2 + 1;
    pbVar6 = pbVar6 + (uint)bVar7 * -2 + 1;
  } while (uVar2 != 0);
  iVar3 = *pbVar5 + 1;
  iVar1 = (uint)local_84 - iVar3;
  pbVar4 = local_104;
  for (; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pbVar4 = *pbVar5;
    pbVar5 = pbVar5 + (uint)bVar7 * -2 + 1;
    pbVar4 = pbVar4 + (uint)bVar7 * -2 + 1;
  }
  local_184 = (undefined1)iVar1;
  pbVar4 = abStack_183 + (uint)bVar7 * -2;
  for (; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pbVar4 = *pbVar5;
    pbVar5 = pbVar5 + (uint)bVar7 * -2 + 1;
    pbVar4 = pbVar4 + (uint)bVar7 * -2 + 1;
  }
  FUN_00405540(param_2,local_104);
  FUN_00405540(param_3,&local_184);
  return;
}

