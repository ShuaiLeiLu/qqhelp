// rea decompile_all
// name: FUN_005ef9a8
// address: 0x5ef9a8
// body: available
// range: 0x5ef9a8-0x5efad6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_005ef9a8(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  
  iVar1 = param_1[1];
  if (0x3b9ac9f4 < param_3) {
    FUN_005ef994(param_1,1);
  }
  if ((param_3 & 7) != 0) {
    param_3 = param_3 + (8 - (param_3 & 7));
  }
  if ((param_2 < 0) || (1 < param_2)) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0xe;
    *(int *)(iVar2 + 0x18) = param_2;
    (**(code **)*param_1)();
  }
  puVar3 = (undefined4 *)0x0;
  for (puVar4 = *(undefined4 **)(iVar1 + 0x34 + param_2 * 4);
      (puVar4 != (undefined4 *)0x0 && ((uint)puVar4[2] < param_3)); puVar4 = (undefined4 *)*puVar4)
  {
    puVar3 = puVar4;
  }
  if (puVar4 == (undefined4 *)0x0) {
    iVar2 = param_3 + 0xc;
    if (puVar3 == (undefined4 *)0x0) {
      uVar5 = *(uint *)(&DAT_00782a1c + param_2 * 4);
    }
    else {
      uVar5 = *(uint *)(&DAT_00782a24 + param_2 * 4);
    }
    if (1000000000U - iVar2 < uVar5) {
      uVar5 = 1000000000U - iVar2;
    }
    while (puVar4 = (undefined4 *)FUN_005f05b4(param_1,iVar2 + uVar5), puVar4 == (undefined4 *)0x0)
    {
      uVar5 = uVar5 / 2;
      if (uVar5 < 0x32) {
        FUN_005ef994(param_1,2);
      }
    }
    *(uint *)(iVar1 + 0x4c) = iVar2 + uVar5 + *(int *)(iVar1 + 0x4c);
    *puVar4 = 0;
    puVar4[1] = 0;
    puVar4[2] = uVar5 + param_3;
    if (puVar3 == (undefined4 *)0x0) {
      *(undefined4 **)(iVar1 + 0x34 + param_2 * 4) = puVar4;
    }
    else {
      *puVar3 = puVar4;
    }
  }
  iVar1 = puVar4[1];
  puVar4[1] = puVar4[1] + param_3;
  puVar4[2] = puVar4[2] - param_3;
  return (int)puVar4 + iVar1 + 0xc;
}

