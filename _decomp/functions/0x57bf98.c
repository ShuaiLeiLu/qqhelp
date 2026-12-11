// rea decompile_all
// name: FUN_0057bf98
// address: 0x57bf98
// body: available
// range: 0x57bf98-0x57bfac inclusive
// range: 0x57bfc7-0x57c12c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057bf98(int *param_1,undefined4 param_2,uint param_3)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  ushort *puVar5;
  uint uVar6;
  int iVar7;
  
  uVar6 = param_1[0xb];
  while( true ) {
    iVar7 = (param_1[0xf] - param_1[0x1d]) - param_1[0x1b];
    if (param_1[0xb] + -0x106 + uVar6 <= (uint)param_1[0x1b]) {
      FUN_0057ab38();
      param_1[0x1c] = param_1[0x1c] - uVar6;
      param_1[0x1b] = param_1[0x1b] - uVar6;
      param_1[0x17] = param_1[0x17] - uVar6;
      iVar2 = param_1[0x13];
      puVar5 = (ushort *)(iVar2 * 2 + param_1[0x11]);
      do {
        puVar5 = puVar5 + -1;
        if (*puVar5 < uVar6) {
          uVar4 = 0;
        }
        else {
          uVar4 = *puVar5 - (short)uVar6;
        }
        *puVar5 = uVar4;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      puVar5 = (ushort *)(uVar6 * 2 + param_1[0x10]);
      uVar3 = uVar6;
      do {
        puVar5 = puVar5 + -1;
        param_3 = (uint)*puVar5;
        if (param_3 < uVar6) {
          uVar4 = 0;
        }
        else {
          uVar4 = *puVar5 - (short)uVar6;
        }
        *puVar5 = uVar4;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
      iVar7 = iVar7 + uVar6;
    }
    if (*(int *)(*param_1 + 4) == 0) break;
    iVar7 = FUN_0057bd0c(*param_1,param_1[0xe] + param_1[0x1b] + param_1[0x1d],iVar7,param_3);
    param_1[0x1d] = param_1[0x1d] + iVar7;
    if (2 < (uint)param_1[0x1d]) {
      bVar1 = *(byte *)(param_1[0xe] + param_1[0x1b]);
      param_1[0x12] = (uint)bVar1;
      param_1[0x12] =
           ((uint)bVar1 << ((byte)param_1[0x16] & 0x1f) ^
           (uint)*(byte *)(param_1[0xe] + 1 + param_1[0x1b])) & param_1[0x15];
    }
    if ((0x105 < (uint)param_1[0x1d]) || (*(int *)(*param_1 + 4) == 0)) {
      if ((uint)param_1[0x5b0] < (uint)param_1[0xf]) {
        uVar6 = param_1[0x1b] + param_1[0x1d];
        if ((uint)param_1[0x5b0] < uVar6) {
          uVar3 = param_1[0xf] - uVar6;
          if (0x102 < uVar3) {
            uVar3 = 0x102;
          }
          FUN_0057ab20();
          param_1[0x5b0] = uVar3 + uVar6;
        }
        else {
          uVar3 = param_1[0x5b0];
          if (uVar3 < uVar6 + 0x102) {
            uVar6 = (uVar6 + 0x102) - uVar3;
            if (param_1[0xf] - uVar3 < uVar6) {
              uVar6 = param_1[0xf] - param_1[0x5b0];
            }
            FUN_0057ab20();
            param_1[0x5b0] = param_1[0x5b0] + uVar6;
          }
        }
      }
      return;
    }
  }
  return;
}

