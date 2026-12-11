// rea decompile_all
// name: FUN_00464510
// address: 0x464510
// body: available
// range: 0x464510-0x4645eb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00464510(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  byte bVar5;
  int aiStack_17f8 [1531];
  
  bVar5 = 0;
  if (((*(byte *)(*(int *)(param_1 + 0x14) + 0x1c) & 1) == 0) && (*(int *)(param_1 + 100) != 0)) {
    iVar2 = FUN_0045f614(*(int *)(param_1 + 0x14));
    if (0 < iVar2) {
      (**(code **)(**(int **)(param_1 + 0x14) + 0x44))
                (*(int **)(param_1 + 0x14),aiStack_17f8 + 0x5f7);
      (**(code **)(**(int **)(param_1 + 0x14) + 0x8c))
                (*(int **)(param_1 + 0x14),aiStack_17f8 + 0x5f7);
      if ((param_2 != '\0') ||
         (cVar1 = FUN_0040c8e0(aiStack_17f8 + 0x5f7,param_1 + 0x1d,0x10), cVar1 == '\0')) {
        piVar3 = (int *)(param_1 + 0x21 + (uint)bVar5 * -8);
        *(int *)(param_1 + 0x1d) = aiStack_17f8[0x5f7];
        piVar4 = piVar3 + (uint)bVar5 * -2 + 1;
        *piVar3 = aiStack_17f8[(uint)bVar5 * -2 + 0x5f8];
        *piVar4 = aiStack_17f8[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
        piVar4[(uint)bVar5 * -2 + 1] =
             (aiStack_17f8 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
        iVar2 = *(int *)(param_1 + 100);
        if (*(char *)(iVar2 + 0x10) == '\x01') {
          FUN_00462f1c(iVar2,aiStack_17f8[0x5f9] - aiStack_17f8[0x5f7]);
          *(int *)(param_1 + 0x68) = aiStack_17f8[0x5fa] - aiStack_17f8[0x5f8];
        }
        else if (*(char *)(iVar2 + 0x10) == '\x02') {
          FUN_00462f1c(iVar2,aiStack_17f8[0x5fa] - aiStack_17f8[0x5f8]);
          *(int *)(param_1 + 0x68) = aiStack_17f8[0x5f9] - aiStack_17f8[0x5f7];
        }
        iVar2 = FUN_0045f580(*(undefined4 *)(param_1 + 0x14));
        if ((0 < iVar2) && (FUN_0046492c(param_1,0), *(int *)(param_1 + 0x6c) == 0)) {
          FUN_004632ac(param_1,0);
        }
      }
    }
  }
  return;
}

