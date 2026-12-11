// rea decompile_all
// name: FUN_0057c928
// address: 0x57c928
// body: available
// range: 0x57c928-0x57cb3e inclusive
// range: 0x57cb44-0x57cba4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0057ca67) */

undefined4 FUN_0057c928(int *param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  bool bVar8;
  
  do {
    if ((uint)param_1[0x1d] < 0x102) {
      FUN_0057bf98(param_1);
      if (((uint)param_1[0x1d] < 0x102) && (param_2 == 0)) {
        return 0;
      }
      if (param_1[0x1d] == 0) {
        if (param_1[0x17] < 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = param_1[0xe] + param_1[0x17];
        }
        FUN_00580878(param_1,iVar7,param_1[0x1b] - param_1[0x17],param_2 == 4);
        param_1[0x17] = param_1[0x1b];
        FUN_0057b1b8(*param_1);
        if (*(int *)(*param_1 + 0x10) == 0) {
          if (param_2 == 4) {
            return 2;
          }
          return 0;
        }
        if (param_2 == 4) {
          return 3;
        }
        return 1;
      }
    }
    param_1[0x18] = 0;
    if ((2 < (uint)param_1[0x1d]) && (param_1[0x1b] != 0)) {
      pcVar2 = (char *)(param_1[0xe] + param_1[0x1b]);
      cVar1 = pcVar2[-1];
      if ((cVar1 == *pcVar2) && ((cVar1 == pcVar2[1] && (cVar1 == pcVar2[2])))) {
        pcVar4 = (char *)(param_1[0xe] + param_1[0x1b] + 0x102);
        pcVar2 = pcVar2 + 2;
        do {
          pcVar3 = pcVar2 + 1;
          if (((((cVar1 != *pcVar3) || (pcVar3 = pcVar2 + 2, cVar1 != *pcVar3)) ||
               (pcVar3 = pcVar2 + 3, cVar1 != *pcVar3)) ||
              ((pcVar3 = pcVar2 + 4, cVar1 != *pcVar3 || (pcVar3 = pcVar2 + 5, cVar1 != *pcVar3))))
             || ((pcVar3 = pcVar2 + 6, cVar1 != *pcVar3 ||
                 ((pcVar3 = pcVar2 + 7, cVar1 != *pcVar3 || (pcVar3 = pcVar2 + 8, cVar1 != *pcVar3))
                 )))) break;
          pcVar2 = pcVar3;
        } while (pcVar3 < pcVar4);
        uVar6 = 0x102 - ((int)pcVar4 - (int)pcVar3);
        param_1[0x18] = uVar6;
        if ((uint)param_1[0x1d] < uVar6) {
          param_1[0x18] = param_1[0x1d];
        }
      }
    }
    if ((uint)param_1[0x18] < 3) {
      bVar5 = *(byte *)(param_1[0xe] + param_1[0x1b]);
      *(undefined2 *)(param_1[0x5a9] + param_1[0x5a8] * 2) = 0;
      iVar7 = param_1[0x5a8];
      param_1[0x5a8] = param_1[0x5a8] + 1;
      *(byte *)(param_1[0x5a6] + iVar7) = bVar5;
      *(short *)(param_1 + bVar5 + 0x25) = (short)param_1[bVar5 + 0x25] + 1;
      bVar8 = param_1[0x5a7] + -1 == param_1[0x5a8];
      param_1[0x1d] = param_1[0x1d] + -1;
      param_1[0x1b] = param_1[0x1b] + 1;
    }
    else {
      bVar5 = (char)param_1[0x18] - 3;
      *(undefined2 *)(param_1[0x5a9] + param_1[0x5a8] * 2) = 1;
      iVar7 = param_1[0x5a8];
      param_1[0x5a8] = param_1[0x5a8] + 1;
      *(byte *)(param_1[0x5a6] + iVar7) = bVar5;
      *(short *)(param_1 + (byte)(&DAT_0077cb3b)[bVar5] + 0x126) =
           (short)param_1[(byte)(&DAT_0077cb3b)[bVar5] + 0x126] + 1;
      *(short *)(param_1 + DAT_0077c93b + 0x262) = (short)param_1[DAT_0077c93b + 0x262] + 1;
      bVar8 = param_1[0x5a7] + -1 == param_1[0x5a8];
      param_1[0x1d] = param_1[0x1d] - param_1[0x18];
      param_1[0x1b] = param_1[0x1b] + param_1[0x18];
      param_1[0x18] = 0;
    }
    if (bVar8) {
      if (param_1[0x17] < 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = param_1[0xe] + param_1[0x17];
      }
      FUN_00580878(param_1,iVar7,param_1[0x1b] - param_1[0x17],0);
      param_1[0x17] = param_1[0x1b];
      FUN_0057b1b8(*param_1);
      if (*(int *)(*param_1 + 0x10) == 0) {
        return 0;
      }
    }
  } while( true );
}

