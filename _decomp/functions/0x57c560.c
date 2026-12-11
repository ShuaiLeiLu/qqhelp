// rea decompile_all
// name: FUN_0057c560
// address: 0x57c560
// body: available
// range: 0x57c560-0x57c7a3 inclusive
// range: 0x57c7a9-0x57c84c inclusive
// range: 0x57c852-0x57c924 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057c560(int *param_1,int param_2)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  byte bVar8;
  uint uVar9;
  
  do {
    if ((uint)param_1[0x1d] < 0x106) {
      FUN_0057bf98(param_1);
      if (((uint)param_1[0x1d] < 0x106) && (param_2 == 0)) {
        return 0;
      }
      if (param_1[0x1d] == 0) {
        if (param_1[0x1a] != 0) {
          bVar8 = *(byte *)(param_1[0xe] + -1 + param_1[0x1b]);
          *(undefined2 *)(param_1[0x5a9] + param_1[0x5a8] * 2) = 0;
          iVar7 = param_1[0x5a8];
          param_1[0x5a8] = param_1[0x5a8] + 1;
          *(byte *)(param_1[0x5a6] + iVar7) = bVar8;
          *(short *)(param_1 + bVar8 + 0x25) = (short)param_1[bVar8 + 0x25] + 1;
          param_1[0x1a] = 0;
        }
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
    uVar9 = 0;
    if (2 < (uint)param_1[0x1d]) {
      uVar9 = (param_1[0x12] << ((byte)param_1[0x16] & 0x1f) ^
              (uint)*(byte *)(param_1[0xe] + 2 + param_1[0x1b])) & param_1[0x15];
      param_1[0x12] = uVar9;
      uVar2 = *(ushort *)(param_1[0x11] + uVar9 * 2);
      *(ushort *)(param_1[0x10] + (param_1[0x1b] & param_1[0xd]) * 2) = uVar2;
      uVar9 = (uint)uVar2;
      *(short *)(param_1[0x11] + param_1[0x12] * 2) = (short)param_1[0x1b];
    }
    param_1[0x1e] = param_1[0x18];
    param_1[0x19] = param_1[0x1c];
    param_1[0x18] = 2;
    if (((uVar9 != 0) && ((uint)param_1[0x1e] < (uint)param_1[0x20])) &&
       (param_1[0x1b] - uVar9 <= param_1[0xb] - 0x106U)) {
      iVar7 = FUN_0057be20(param_1,uVar9);
      param_1[0x18] = iVar7;
      if (((uint)param_1[0x18] < 6) &&
         ((param_1[0x22] == 1 ||
          ((param_1[0x18] == 3 && (0x1000 < (uint)(param_1[0x1b] - param_1[0x1c]))))))) {
        param_1[0x18] = 2;
      }
    }
    if (((uint)param_1[0x1e] < 3) || ((uint)param_1[0x1e] < (uint)param_1[0x18])) {
      if (param_1[0x1a] == 0) {
        param_1[0x1a] = 1;
        param_1[0x1b] = param_1[0x1b] + 1;
        param_1[0x1d] = param_1[0x1d] + -1;
      }
      else {
        bVar8 = *(byte *)(param_1[0xe] + -1 + param_1[0x1b]);
        *(undefined2 *)(param_1[0x5a9] + param_1[0x5a8] * 2) = 0;
        iVar7 = param_1[0x5a8];
        param_1[0x5a8] = param_1[0x5a8] + 1;
        *(byte *)(param_1[0x5a6] + iVar7) = bVar8;
        *(short *)(param_1 + bVar8 + 0x25) = (short)param_1[bVar8 + 0x25] + 1;
        if (param_1[0x5a7] + -1 == param_1[0x5a8]) {
          if (param_1[0x17] < 0) {
            iVar7 = 0;
          }
          else {
            iVar7 = param_1[0xe] + param_1[0x17];
          }
          FUN_00580878(param_1,iVar7,param_1[0x1b] - param_1[0x17],0);
          param_1[0x17] = param_1[0x1b];
          FUN_0057b1b8(*param_1);
        }
        param_1[0x1b] = param_1[0x1b] + 1;
        param_1[0x1d] = param_1[0x1d] + -1;
        if (*(int *)(*param_1 + 0x10) == 0) {
          return 0;
        }
      }
    }
    else {
      iVar7 = param_1[0x1b];
      iVar3 = param_1[0x1d];
      sVar6 = ((short)param_1[0x1b] + -1) - (short)param_1[0x19];
      iVar5 = param_1[0x1e];
      *(short *)(param_1[0x5a9] + param_1[0x5a8] * 2) = sVar6;
      bVar8 = (char)iVar5 - 3;
      iVar5 = param_1[0x5a8];
      param_1[0x5a8] = param_1[0x5a8] + 1;
      *(byte *)(param_1[0x5a6] + iVar5) = bVar8;
      *(short *)(param_1 + (byte)(&DAT_0077cb3b)[bVar8] + 0x126) =
           (short)param_1[(byte)(&DAT_0077cb3b)[bVar8] + 0x126] + 1;
      if ((ushort)(sVar6 - 1U) < 0x100) {
        bVar8 = (&DAT_0077c93b)[(ushort)(sVar6 - 1U)];
      }
      else {
        bVar8 = (&DAT_0077ca3b)[(int)(uint)(ushort)(sVar6 - 1U) >> 7];
      }
      *(short *)(param_1 + bVar8 + 0x262) = (short)param_1[bVar8 + 0x262] + 1;
      iVar4 = param_1[0x5a7];
      iVar5 = param_1[0x5a8];
      param_1[0x1d] = param_1[0x1d] - (param_1[0x1e] + -1);
      param_1[0x1e] = param_1[0x1e] + -2;
      do {
        param_1[0x1b] = param_1[0x1b] + 1;
        if ((uint)param_1[0x1b] <= (iVar7 + iVar3) - 3U) {
          param_1[0x12] =
               (param_1[0x12] << ((byte)param_1[0x16] & 0x1f) ^
               (uint)*(byte *)(param_1[0xe] + 2 + param_1[0x1b])) & param_1[0x15];
          *(undefined2 *)(param_1[0x10] + (param_1[0x1b] & param_1[0xd]) * 2) =
               *(undefined2 *)(param_1[0x11] + param_1[0x12] * 2);
          *(short *)(param_1[0x11] + param_1[0x12] * 2) = (short)param_1[0x1b];
        }
        piVar1 = param_1 + 0x1e;
        *piVar1 = *piVar1 + -1;
      } while (*piVar1 != 0);
      param_1[0x1a] = 0;
      param_1[0x18] = 2;
      param_1[0x1b] = param_1[0x1b] + 1;
      if (iVar4 + -1 == iVar5) {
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
    }
  } while( true );
}

