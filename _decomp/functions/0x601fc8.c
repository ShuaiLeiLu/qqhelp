// rea decompile_all
// name: FUN_00601fc8
// address: 0x601fc8
// body: available
// range: 0x601fc8-0x6020db inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00601fc8(int *param_1,undefined4 param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  ushort *puVar6;
  uint uVar7;
  
  uVar2 = param_1[9];
  while( true ) {
    uVar7 = (param_1[0xd] - param_1[0x1b]) - param_1[0x19];
    if (((uVar7 == 0) && (param_1[0x19] == 0)) && (param_1[0x1b] == 0)) {
      uVar7 = uVar2;
    }
    else if (uVar7 == 0xffffffff) {
      uVar7 = 0xfffffffe;
    }
    else if (param_1[9] + -0x106 + uVar2 <= (uint)param_1[0x19]) {
      FUN_006013c4();
      param_1[0x1a] = param_1[0x1a] - uVar2;
      param_1[0x19] = param_1[0x19] - uVar2;
      param_1[0x15] = param_1[0x15] - uVar2;
      iVar4 = param_1[0x11];
      puVar6 = (ushort *)(iVar4 * 2 + param_1[0xf]);
      do {
        puVar6 = puVar6 + -1;
        if (*puVar6 < uVar2) {
          uVar5 = 0;
        }
        else {
          uVar5 = *puVar6 - (short)uVar2;
        }
        *puVar6 = uVar5;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      puVar6 = (ushort *)(uVar2 * 2 + param_1[0xe]);
      uVar3 = uVar2;
      do {
        puVar6 = puVar6 + -1;
        param_3 = (uint)*puVar6;
        if (param_3 < uVar2) {
          uVar5 = 0;
        }
        else {
          uVar5 = *puVar6 - (short)uVar2;
        }
        *puVar6 = uVar5;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
      uVar7 = uVar7 + uVar2;
    }
    if (*(int *)(*param_1 + 4) == 0) break;
    iVar4 = FUN_00601d64(*param_1,param_1[0xc] + param_1[0x19] + param_1[0x1b],uVar7,param_3);
    param_1[0x1b] = param_1[0x1b] + iVar4;
    if (2 < (uint)param_1[0x1b]) {
      bVar1 = *(byte *)(param_1[0xc] + param_1[0x19]);
      param_1[0x10] = (uint)bVar1;
      param_1[0x10] =
           ((uint)bVar1 << ((byte)param_1[0x14] & 0x1f) ^
           (uint)*(byte *)(param_1[0xc] + 1 + param_1[0x19])) & param_1[0x13];
    }
    if (0x105 < (uint)param_1[0x1b]) {
      return;
    }
    if (*(int *)(*param_1 + 4) == 0) {
      return;
    }
  }
  return;
}

