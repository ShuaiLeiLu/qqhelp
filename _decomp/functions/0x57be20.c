// rea decompile_all
// name: FUN_0057be20
// address: 0x57be20
// body: available
// range: 0x57be20-0x57bf94 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0057be20(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  char *pcVar8;
  uint local_28;
  uint local_24;
  uint local_20;
  char local_10;
  char local_f;
  
  local_24 = *(uint *)(param_1 + 0x7c);
  uVar2 = *(uint *)(param_1 + 0x78);
  pcVar3 = (char *)(*(int *)(param_1 + 0x38) + *(uint *)(param_1 + 0x6c));
  if (*(int *)(param_1 + 0x2c) - 0x106U < *(uint *)(param_1 + 0x6c)) {
    uVar6 = *(int *)(param_1 + 0x6c) - (*(int *)(param_1 + 0x2c) + -0x106);
  }
  else {
    uVar6 = 0;
  }
  local_10 = pcVar3[uVar2 - 1];
  pcVar5 = (char *)(*(int *)(param_1 + 0x38) + *(int *)(param_1 + 0x6c));
  local_f = pcVar3[uVar2];
  if (*(uint *)(param_1 + 0x8c) <= *(uint *)(param_1 + 0x78)) {
    local_24 = local_24 >> 2;
  }
  local_28 = param_2;
  local_20 = *(uint *)(param_1 + 0x90);
  if (*(uint *)(param_1 + 0x74) < *(uint *)(param_1 + 0x90)) {
    local_20 = *(uint *)(param_1 + 0x74);
  }
  do {
    pcVar8 = (char *)(*(int *)(param_1 + 0x38) + local_28);
    if (pcVar8[uVar2] == local_f) {
      if (pcVar8[uVar2 - 1] == local_10) {
        if (*pcVar8 == *pcVar3) {
          if (pcVar8[1] == pcVar3[1]) {
            pcVar8 = pcVar8 + 2;
            pcVar3 = pcVar3 + 2;
            while (((((pcVar4 = pcVar3 + 1, *pcVar4 == pcVar8[1] &&
                      (pcVar4 = pcVar3 + 2, *pcVar4 == pcVar8[2])) &&
                     (pcVar4 = pcVar3 + 3, *pcVar4 == pcVar8[3])) &&
                    ((pcVar4 = pcVar3 + 4, *pcVar4 == pcVar8[4] &&
                     (pcVar4 = pcVar3 + 5, *pcVar4 == pcVar8[5])))) &&
                   ((pcVar4 = pcVar3 + 6, *pcVar4 == pcVar8[6] &&
                    (pcVar4 = pcVar3 + 7, *pcVar4 == pcVar8[7]))))) {
              pcVar4 = pcVar3 + 8;
              pcVar8 = pcVar8 + 8;
              if ((*pcVar4 != *pcVar8) || (pcVar3 = pcVar4, pcVar5 + 0x102 <= pcVar4)) break;
            }
            iVar1 = -((int)(pcVar5 + 0x102) - (int)pcVar4);
            uVar7 = iVar1 + 0x102;
            pcVar3 = pcVar5;
            if ((int)uVar2 < (int)uVar7) {
              *(uint *)(param_1 + 0x70) = local_28;
              if ((int)local_20 <= (int)uVar7) break;
              local_10 = pcVar5[iVar1 + 0x101];
              local_f = pcVar5[uVar7];
              uVar2 = uVar7;
            }
          }
        }
      }
    }
    uVar7 = uVar2;
    local_28 = (uint)*(ushort *)
                      (*(int *)(param_1 + 0x40) + (local_28 & *(uint *)(param_1 + 0x34)) * 2);
    if (local_28 <= uVar6) break;
    local_24 = local_24 - 1;
    uVar2 = uVar7;
  } while (local_24 != 0);
  uVar2 = *(uint *)(param_1 + 0x74);
  if (uVar7 <= uVar2) {
    uVar2 = uVar7;
  }
  return uVar2;
}

