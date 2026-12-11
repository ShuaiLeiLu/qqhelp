// rea decompile_all
// name: FUN_0062c398
// address: 0x62c398
// body: available
// range: 0x62c398-0x62c4d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_0062c398(byte *param_1,undefined4 *param_2,ushort param_3,ushort param_4)

{
  uint uVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  byte bVar8;
  undefined4 local_30 [8];
  char local_e;
  bool local_d;
  uint local_c;
  undefined1 local_5;
  
  bVar8 = 0;
  local_5 = 1;
  if ((param_3 == *param_1) && ((param_1[1] & 0x3f) == param_4)) {
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *(undefined4 *)param_1;
      param_1 = param_1 + 4;
      param_2 = param_2 + 1;
    }
    *(undefined2 *)param_2 = *(undefined2 *)param_1;
  }
  else {
    *(char *)param_2 = (char)param_3;
    *(undefined1 *)((int)param_2 + 1) = (undefined1)param_4;
    uVar1 = FUN_0062d00c(param_1);
    iVar3 = (uint)*param_1 - (uVar1 & 0xffff);
    iVar4 = (uint)param_3 - (uint)param_4;
    if (iVar3 <= iVar4) {
      local_c = iVar4 - iVar3;
    }
    else {
      local_c = iVar3 - iVar4;
    }
    local_d = iVar3 > iVar4;
    local_e = FUN_0062d018(param_1);
    if (local_c == 0) {
      pbVar5 = param_1 + 2;
      puVar6 = (undefined4 *)((int)param_2 + 2);
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = *(undefined4 *)pbVar5;
        pbVar5 = pbVar5 + (uint)bVar8 * -8 + 4;
        puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
      }
    }
    else {
      pbVar5 = param_1;
      puVar6 = local_30;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = *(undefined4 *)pbVar5;
        pbVar5 = pbVar5 + (uint)bVar8 * -8 + 4;
        puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)pbVar5;
      iVar3 = 0x20;
      puVar2 = (undefined2 *)((int)param_2 + 2);
      do {
        *(undefined1 *)puVar2 = 0;
        puVar2 = (undefined2 *)((int)puVar2 + 1);
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      iVar3 = 0;
      if (0 < (int)local_c) {
        do {
          if (local_d == false) {
            uVar1 = local_c & 0x80000001;
            if ((int)uVar1 < 0) {
              uVar1 = (uVar1 - 1 | 0xfffffffe) + 1;
            }
            if (uVar1 == 0) {
              FUN_0062c2b8(param_2,local_30);
              puVar6 = param_2;
              puVar7 = local_30;
              for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
                *puVar7 = *puVar6;
                puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
                puVar7 = puVar7 + (uint)bVar8 * -2 + 1;
              }
              *(undefined2 *)puVar7 = *(undefined2 *)puVar6;
              iVar3 = iVar3 + 1;
            }
            else {
              FUN_0062c310(param_2,local_30);
              puVar6 = param_2;
              puVar7 = local_30;
              for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
                *puVar7 = *puVar6;
                puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
                puVar7 = puVar7 + (uint)bVar8 * -2 + 1;
              }
              *(undefined2 *)puVar7 = *(undefined2 *)puVar6;
            }
          }
          else {
            FUN_0062c1d8(param_2,param_1);
          }
          iVar3 = iVar3 + 1;
        } while (iVar3 < (int)local_c);
      }
    }
    if (local_e != '\0') {
      *(byte *)((int)param_2 + 1) = *(byte *)((int)param_2 + 1) & 0x3f | 0x80;
    }
  }
  return local_5;
}

