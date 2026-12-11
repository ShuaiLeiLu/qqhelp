// rea decompile_all
// name: FUN_00601bcc
// address: 0x601bcc
// body: available
// range: 0x601bcc-0x601d62 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00601bcc(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  byte bVar7;
  
  bVar7 = 0;
  if (((param_2 == (undefined4 *)0x0) || (param_1 == (undefined4 *)0x0)) || (param_2[7] == 0)) {
    uVar2 = 0xfffffffe;
  }
  else {
    puVar1 = (undefined4 *)param_2[7];
    puVar3 = param_1;
    for (iVar4 = 0xe; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar3 = *param_2;
      param_2 = param_2 + 1;
      puVar3 = puVar3 + 1;
    }
    puVar3 = (undefined4 *)(*(code *)param_1[8])(param_1[10],1,0x16b8);
    if (puVar3 == (undefined4 *)0x0) {
      uVar2 = 0xfffffffc;
    }
    else {
      param_1[7] = puVar3;
      puVar5 = puVar1;
      puVar6 = puVar3;
      for (iVar4 = 0x5ae; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
        puVar6 = puVar6 + (uint)bVar7 * -2 + 1;
      }
      *puVar3 = param_1;
      uVar2 = (*(code *)param_1[8])(param_1[10],puVar3[9],2);
      puVar3[0xc] = uVar2;
      uVar2 = (*(code *)param_1[8])(param_1[10],puVar3[9],2);
      puVar3[0xe] = uVar2;
      uVar2 = (*(code *)param_1[8])(param_1[10],puVar3[0x11],2);
      puVar3[0xf] = uVar2;
      iVar4 = (*(code *)param_1[8])(param_1[10],puVar3[0x5a5],4);
      puVar3[2] = iVar4;
      if (((puVar3[0xc] == 0) || (puVar3[0xe] == 0)) || ((puVar3[0xf] == 0 || (puVar3[2] == 0)))) {
        FUN_00601b30(param_1);
        uVar2 = 0xfffffffc;
      }
      else {
        FUN_006013c4();
        FUN_006013c4();
        FUN_006013c4();
        FUN_006013c4();
        puVar3[4] = (puVar1[4] - puVar1[2]) + puVar3[2];
        puVar3[0x5a7] = iVar4 + (puVar3[0x5a5] & 0xfffffffe);
        puVar3[0x5a4] = puVar3[0x5a5] * 3 + puVar3[2];
        puVar3[0x2c4] = puVar3 + 0x23;
        puVar3[0x2c7] = puVar3 + 0x260;
        puVar3[0x2ca] = puVar3 + 0x29d;
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

