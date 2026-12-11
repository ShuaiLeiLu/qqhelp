// rea decompile_all
// name: FUN_004632c4
// address: 0x4632c4
// body: available
// range: 0x4632c4-0x463334 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004632c4(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  byte bVar7;
  undefined4 auStackY_17f8 [1525];
  undefined1 *puVar8;
  undefined4 local_1c [4];
  
  bVar7 = 0;
  iVar1 = FUN_00463244();
  if (iVar1 == 0) {
    FUN_00403aac(param_3,0x10,0);
  }
  else {
    uVar2 = FUN_00462b24(iVar1,1);
    puVar8 = (undefined1 *)local_1c;
    uVar3 = FUN_00462b24(iVar1,2);
    uVar4 = FUN_00462aa0(iVar1,1);
    uVar5 = FUN_00462aa0(iVar1,2);
    FUN_00427454(uVar5,uVar4,uVar3,puVar8,uVar2);
    puVar6 = param_3 + (uint)bVar7 * -2 + 1;
    *param_3 = local_1c[0];
    *puVar6 = auStackY_17f8[(uint)bVar7 * -2 + 0x5f8];
    puVar6[(uint)bVar7 * -2 + 1] = auStackY_17f8[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9];
    (puVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
         (auStackY_17f8 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9)[(uint)bVar7 * -2 + 1];
  }
  return;
}

