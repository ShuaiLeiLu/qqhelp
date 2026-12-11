// rea decompile_all
// name: FUN_0062c610
// address: 0x62c610
// body: available
// range: 0x62c610-0x62c740 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062c610(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar8;
  byte *pbVar9;
  byte bVar10;
  undefined4 local_70 [9];
  byte local_4c [34];
  byte local_2a [34];
  undefined4 local_8;
  
  bVar10 = 0;
  local_8 = param_3;
  FUN_0062c590(param_1,local_2a);
  FUN_0062c590(param_2,local_4c);
  if ((0x20 < local_2a[0]) || (0x20 < local_4c[0])) {
    uVar3 = FUN_0062c4d8(param_2);
    uVar4 = FUN_0062c4d8(param_1);
    uVar1 = FUN_0043db50(uVar4,uVar3);
    if (uVar1 < local_2a[0]) {
      uVar1 = (ushort)local_2a[0];
    }
    if (uVar1 < local_4c[0]) {
      uVar1 = (ushort)local_4c[0];
    }
    FUN_0062c4fc(local_2a,uVar1,local_70);
    puVar8 = local_70;
    pbVar9 = local_2a;
    for (iVar7 = 8; iVar7 != 0; iVar7 = iVar7 + -1) {
      *(undefined4 *)pbVar9 = *puVar8;
      puVar8 = puVar8 + (uint)bVar10 * -2 + 1;
      pbVar9 = pbVar9 + ((uint)bVar10 * -2 + 1) * 4;
    }
    *(undefined2 *)pbVar9 = *(undefined2 *)puVar8;
    FUN_0062c4fc(local_4c,uVar1,local_70);
    puVar8 = local_70;
    pbVar9 = local_4c;
    for (iVar7 = 8; iVar7 != 0; iVar7 = iVar7 + -1) {
      *(undefined4 *)pbVar9 = *puVar8;
      puVar8 = puVar8 + (uint)bVar10 * -2 + 1;
      pbVar9 = pbVar9 + ((uint)bVar10 * -2 + 1) * 4;
    }
    *(undefined2 *)pbVar9 = *(undefined2 *)puVar8;
  }
  uVar1 = FUN_0043db50(local_2a[0],local_4c[0]);
  uVar5 = FUN_0062d00c(local_4c);
  uVar5 = uVar5 & 0xffff;
  uVar2 = FUN_0062d00c(local_2a);
  uVar5 = FUN_0043db50(uVar2,uVar5);
  for (; uVar1 < 0x40; uVar1 = uVar1 + 2) {
    uVar6 = FUN_0062d00c(local_2a);
    iVar7 = (uint)uVar1 - (uVar5 & 0xffff);
    if ((int)((uint)local_2a[0] - (uVar6 & 0xffff)) <= iVar7) {
      uVar6 = FUN_0062d00c(local_4c);
      if ((int)((uint)local_4c[0] - (uVar6 & 0xffff)) <= iVar7) break;
    }
  }
  FUN_0062c398(local_2a,local_8,uVar1,uVar5);
  FUN_0062c398(local_4c,param_5,uVar1,uVar5);
  return;
}

