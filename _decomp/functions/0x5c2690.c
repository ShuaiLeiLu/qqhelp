// rea decompile_all
// name: FUN_005c2690
// address: 0x5c2690
// body: available
// range: 0x5c2690-0x5c2710 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c2690(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int extraout_EDX;
  int iVar6;
  
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x30));
  if (0 < iVar2) {
    iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x30));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        FUN_005c2ba0(*(undefined4 *)(param_1 + 0x30),iVar6);
        uVar3 = FUN_005c2f2c();
        uVar1 = *(uint *)(param_1 + 0x28);
        *(uint *)(param_1 + 0x28) = uVar3 + *(uint *)(param_1 + 0x28);
        *(uint *)(param_1 + 0x2c) =
             extraout_EDX + *(int *)(param_1 + 0x2c) + (uint)CARRY4(uVar3,uVar1);
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    uVar3 = FUN_0040559c(*(undefined4 *)(param_1 + 0xc));
    uVar1 = *(uint *)(param_1 + 0x28);
    uVar4 = uVar1 + 2;
    uVar5 = uVar4 + uVar3;
    *(uint *)(param_1 + 0x28) = uVar5 + 4;
    *(uint *)(param_1 + 0x2c) =
         *(int *)(param_1 + 0x2c) + (uint)(0xfffffffd < uVar1) + ((int)uVar3 >> 0x1f) +
         (uint)CARRY4(uVar4,uVar3) + (uint)(0xfffffffb < uVar5);
  }
  return;
}

