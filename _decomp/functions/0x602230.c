// rea decompile_all
// name: FUN_00602230
// address: 0x602230
// body: available
// range: 0x602230-0x6024f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00602230(int *param_1,int param_2)

{
  int *piVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  byte bVar5;
  uint uVar6;
  bool bVar7;
  
  uVar6 = 0;
  do {
    if ((uint)param_1[0x1b] < 0x106) {
      FUN_00601fc8(param_1);
      if (((uint)param_1[0x1b] < 0x106) && (param_2 == 0)) {
        return 0;
      }
      if (param_1[0x1b] == 0) {
        if (param_1[0x15] < 0) {
          iVar4 = 0;
        }
        else {
          iVar4 = param_1[0xc] + param_1[0x15];
        }
        FUN_00603d74(param_1,iVar4,param_1[0x19] - param_1[0x15],param_2 == 4);
        param_1[0x15] = param_1[0x19];
        FUN_0060186c(*param_1);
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
    if (2 < (uint)param_1[0x1b]) {
      uVar6 = (param_1[0x10] << ((byte)param_1[0x14] & 0x1f) ^
              (uint)*(byte *)(param_1[0xc] + 2 + param_1[0x19])) & param_1[0x13];
      param_1[0x10] = uVar6;
      uVar3 = *(ushort *)(param_1[0xf] + uVar6 * 2);
      uVar6 = (uint)uVar3;
      *(ushort *)(param_1[0xe] + (param_1[0x19] & param_1[0xb]) * 2) = uVar3;
      *(short *)(param_1[0xf] + param_1[0x10] * 2) = (short)param_1[0x19];
    }
    if (((uVar6 != 0) && (param_1[0x19] - uVar6 <= param_1[9] - 0x106U)) && (param_1[0x20] != 2)) {
      iVar4 = FUN_00601e50(param_1,uVar6);
      param_1[0x16] = iVar4;
    }
    if ((uint)param_1[0x16] < 3) {
      bVar5 = *(byte *)(param_1[0xc] + param_1[0x19]);
      *(undefined2 *)(param_1[0x5a7] + param_1[0x5a6] * 2) = 0;
      iVar4 = param_1[0x5a6];
      param_1[0x5a6] = param_1[0x5a6] + 1;
      *(byte *)(param_1[0x5a4] + iVar4) = bVar5;
      *(short *)(param_1 + bVar5 + 0x23) = (short)param_1[bVar5 + 0x23] + 1;
      bVar7 = param_1[0x5a5] + -1 == param_1[0x5a6];
      param_1[0x1b] = param_1[0x1b] + -1;
      param_1[0x19] = param_1[0x19] + 1;
    }
    else {
      sVar2 = (short)param_1[0x19] - (short)param_1[0x1a];
      iVar4 = param_1[0x16];
      *(short *)(param_1[0x5a7] + param_1[0x5a6] * 2) = sVar2;
      bVar5 = (char)iVar4 - 3;
      iVar4 = param_1[0x5a6];
      uVar3 = sVar2 - 1;
      param_1[0x5a6] = param_1[0x5a6] + 1;
      *(byte *)(param_1[0x5a4] + iVar4) = bVar5;
      *(short *)(param_1 + (byte)(&DAT_00783ce3)[bVar5] + 0x124) =
           (short)param_1[(byte)(&DAT_00783ce3)[bVar5] + 0x124] + 1;
      if (uVar3 < 0x100) {
        bVar5 = (&DAT_00783ae3)[uVar3];
      }
      else {
        bVar5 = (&DAT_00783be3)[(int)(uint)uVar3 >> 7];
      }
      *(short *)(param_1 + bVar5 + 0x260) = (short)param_1[bVar5 + 0x260] + 1;
      bVar7 = param_1[0x5a5] + -1 == param_1[0x5a6];
      param_1[0x1b] = param_1[0x1b] - param_1[0x16];
      if (((uint)param_1[0x1e] < (uint)param_1[0x16]) || ((uint)param_1[0x1b] < 3)) {
        param_1[0x19] = param_1[0x19] + param_1[0x16];
        param_1[0x16] = 0;
        bVar5 = *(byte *)(param_1[0xc] + param_1[0x19]);
        param_1[0x10] = (uint)bVar5;
        param_1[0x10] =
             ((uint)bVar5 << ((byte)param_1[0x14] & 0x1f) ^
             (uint)*(byte *)(param_1[0xc] + 1 + param_1[0x19])) & param_1[0x13];
      }
      else {
        param_1[0x16] = param_1[0x16] + -1;
        do {
          param_1[0x19] = param_1[0x19] + 1;
          uVar6 = (param_1[0x10] << ((byte)param_1[0x14] & 0x1f) ^
                  (uint)*(byte *)(param_1[0xc] + 2 + param_1[0x19])) & param_1[0x13];
          param_1[0x10] = uVar6;
          uVar3 = *(ushort *)(param_1[0xf] + uVar6 * 2);
          uVar6 = (uint)uVar3;
          *(ushort *)(param_1[0xe] + (param_1[0x19] & param_1[0xb]) * 2) = uVar3;
          *(short *)(param_1[0xf] + param_1[0x10] * 2) = (short)param_1[0x19];
          piVar1 = param_1 + 0x16;
          *piVar1 = *piVar1 + -1;
        } while (*piVar1 != 0);
        param_1[0x19] = param_1[0x19] + 1;
      }
    }
    if (bVar7) {
      if (param_1[0x15] < 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = param_1[0xc] + param_1[0x15];
      }
      FUN_00603d74(param_1,iVar4,param_1[0x19] - param_1[0x15],0);
      param_1[0x15] = param_1[0x19];
      FUN_0060186c(*param_1);
      if (*(int *)(*param_1 + 0x10) == 0) {
        return 0;
      }
    }
  } while( true );
}

