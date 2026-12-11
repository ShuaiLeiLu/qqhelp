// rea decompile_all
// name: FUN_00472d74
// address: 0x472d74
// body: available
// range: 0x472d74-0x472de2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00472d74(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  byte bVar5;
  undefined4 auStackY_17f8 [1525];
  undefined1 *puVar6;
  undefined4 local_1c [4];
  
  bVar5 = 0;
  uVar2 = FUN_00459bf8(param_1);
  uVar2 = FUN_0043db50(uVar2,*(undefined4 *)(*(int *)(param_1 + 0x20c) + 0x10));
  puVar6 = (undefined1 *)local_1c;
  uVar3 = FUN_00459bb4(param_1);
  iVar1 = *(int *)(param_1 + 0x208);
  uVar3 = FUN_0043db50(*(undefined4 *)(iVar1 + 0x10),uVar3);
  FUN_00427454(-*(int *)(iVar1 + 0xc),-*(int *)(*(int *)(param_1 + 0x20c) + 0xc),uVar3,puVar6,uVar2)
  ;
  puVar4 = param_2 + (uint)bVar5 * -2 + 1;
  *param_2 = local_1c[0];
  *puVar4 = auStackY_17f8[(uint)bVar5 * -2 + 0x5f8];
  puVar4[(uint)bVar5 * -2 + 1] = auStackY_17f8[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
  (puVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
       (auStackY_17f8 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
  FUN_0045cb48(param_1,param_2);
  return;
}

