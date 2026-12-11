// rea decompile_all
// name: FUN_00407508
// address: 0x407508
// body: available
// range: 0x407508-0x40763c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00407508(int param_1,uint param_2,int param_3,uint param_4)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  int local_14;
  
  if (param_3 == 0) {
    local_14 = 0;
  }
  else {
    uVar3 = 0;
    uVar5 = 0;
    if (param_1 == 0) {
      if (param_4 != 0) {
        do {
          uVar6 = uVar5 + 1;
          if ((*(byte *)(param_3 + uVar5) & 0x80) != 0) {
            if (param_4 <= uVar6) {
              return -1;
            }
            if ((*(byte *)(param_3 + uVar5) & 0x20) != 0) {
              pbVar1 = (byte *)(param_3 + uVar6);
              uVar6 = uVar5 + 2;
              if ((*pbVar1 & 0xc0) != 0x80) {
                return -1;
              }
              if (param_4 <= uVar6) {
                return -1;
              }
            }
            pbVar1 = (byte *)(param_3 + uVar6);
            uVar6 = uVar6 + 1;
            if ((*pbVar1 & 0xc0) != 0x80) {
              return -1;
            }
          }
          uVar3 = uVar3 + 1;
          uVar5 = uVar6;
        } while (uVar6 < param_4);
      }
    }
    else {
      for (; (uVar5 < param_4 && (uVar3 < param_2)); uVar3 = uVar3 + 1) {
        bVar2 = *(byte *)(param_3 + uVar5);
        uVar6 = uVar5 + 1;
        if ((bVar2 & 0x80) == 0) {
          *(ushort *)(param_1 + uVar3 * 2) = (ushort)bVar2;
        }
        else {
          if (param_4 <= uVar6) {
            return -1;
          }
          uVar4 = bVar2 & 0x3f;
          if ((bVar2 & 0x20) != 0) {
            pbVar1 = (byte *)(param_3 + uVar6);
            uVar6 = uVar5 + 2;
            if ((*pbVar1 & 0xc0) != 0x80) {
              return -1;
            }
            if (param_4 <= uVar6) {
              return -1;
            }
            uVar4 = (ushort)(*pbVar1 & 0x3f) | uVar4 << 6;
          }
          pbVar1 = (byte *)(param_3 + uVar6);
          uVar6 = uVar6 + 1;
          if ((*pbVar1 & 0xc0) != 0x80) {
            return -1;
          }
          *(ushort *)(param_1 + uVar3 * 2) = (ushort)(*pbVar1 & 0x3f) | uVar4 << 6;
        }
        uVar5 = uVar6;
      }
      if (param_2 <= uVar3) {
        uVar3 = param_2 - 1;
      }
      *(undefined2 *)(param_1 + uVar3 * 2) = 0;
    }
    local_14 = uVar3 + 1;
  }
  return local_14;
}

