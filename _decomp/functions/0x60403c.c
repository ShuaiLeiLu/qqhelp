// rea decompile_all
// name: FUN_0060403c
// address: 0x60403c
// body: available
// range: 0x60403c-0x6044fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060403c(int param_1,int param_2,int param_3)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  short sVar9;
  uint uVar10;
  uint local_20;
  
  local_20 = 0;
  if (*(int *)(param_1 + 0x1698) != 0) {
    do {
      uVar8 = (uint)*(ushort *)(*(int *)(param_1 + 0x169c) + local_20 * 2);
      uVar10 = (uint)*(byte *)(*(int *)(param_1 + 0x1690) + local_20);
      local_20 = local_20 + 1;
      if (uVar8 == 0) {
        uVar8 = (uint)*(ushort *)(param_2 + 2 + uVar10 * 4);
        if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16b4)) {
          uVar2 = *(ushort *)(param_2 + uVar10 * 4);
          *(ushort *)(param_1 + 0x16b0) =
               *(ushort *)(param_1 + 0x16b0) |
               uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
          iVar3 = *(int *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
          *(undefined1 *)(*(int *)(param_1 + 8) + iVar3) = *(undefined1 *)(param_1 + 0x16b0);
          iVar3 = *(int *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
          *(char *)(*(int *)(param_1 + 8) + iVar3) =
               (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
          *(short *)(param_1 + 0x16b0) =
               (short)((int)(uint)uVar2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f))
          ;
          *(uint *)(param_1 + 0x16b4) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16b4);
        }
        else {
          *(ushort *)(param_1 + 0x16b0) =
               *(ushort *)(param_1 + 0x16b0) |
               *(short *)(param_2 + uVar10 * 4) << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
          *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + uVar8;
        }
      }
      else {
        uVar7 = (uint)(byte)(&DAT_00783ce3)[uVar10];
        uVar6 = (uint)*(ushort *)(param_2 + 0x406 + uVar7 * 4);
        if ((int)(0x10 - uVar6) < *(int *)(param_1 + 0x16b4)) {
          uVar2 = *(ushort *)(param_2 + 0x404 + uVar7 * 4);
          *(ushort *)(param_1 + 0x16b0) =
               *(ushort *)(param_1 + 0x16b0) |
               uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
          iVar3 = *(int *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
          *(undefined1 *)(*(int *)(param_1 + 8) + iVar3) = *(undefined1 *)(param_1 + 0x16b0);
          iVar3 = *(int *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
          *(char *)(*(int *)(param_1 + 8) + iVar3) =
               (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
          *(short *)(param_1 + 0x16b0) =
               (short)((int)(uint)uVar2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f))
          ;
          *(uint *)(param_1 + 0x16b4) = (uVar6 - 0x10) + *(int *)(param_1 + 0x16b4);
        }
        else {
          *(ushort *)(param_1 + 0x16b0) =
               *(ushort *)(param_1 + 0x16b0) |
               *(short *)(param_2 + 0x404 + uVar7 * 4) <<
               ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
          *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + uVar6;
        }
        iVar3 = *(int *)(&DAT_00783378 + uVar7 * 4);
        if (iVar3 != 0) {
          iVar4 = *(int *)(&DAT_007839a8 + uVar7 * 4);
          sVar9 = (short)(uVar10 - iVar4);
          if (0x10 - iVar3 < *(int *)(param_1 + 0x16b4)) {
            *(ushort *)(param_1 + 0x16b0) =
                 *(ushort *)(param_1 + 0x16b0) |
                 sVar9 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
            iVar5 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar5) = *(undefined1 *)(param_1 + 0x16b0);
            iVar5 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar5) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
            *(short *)(param_1 + 0x16b0) =
                 (short)((int)(uVar10 - iVar4 & 0xffff) >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f));
            *(int *)(param_1 + 0x16b4) = iVar3 + -0x10 + *(int *)(param_1 + 0x16b4);
          }
          else {
            *(ushort *)(param_1 + 0x16b0) =
                 *(ushort *)(param_1 + 0x16b0) |
                 sVar9 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
            *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + iVar3;
          }
        }
        uVar10 = uVar8 - 1;
        if (uVar10 < 0x100) {
          bVar1 = (&DAT_00783ae2)[uVar8];
        }
        else {
          bVar1 = (&DAT_00783be3)[uVar10 >> 7];
        }
        uVar8 = (uint)bVar1;
        uVar6 = (uint)*(ushort *)(param_3 + 2 + uVar8 * 4);
        if ((int)(0x10 - uVar6) < *(int *)(param_1 + 0x16b4)) {
          uVar2 = *(ushort *)(param_3 + uVar8 * 4);
          *(ushort *)(param_1 + 0x16b0) =
               *(ushort *)(param_1 + 0x16b0) |
               uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
          iVar3 = *(int *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
          *(undefined1 *)(*(int *)(param_1 + 8) + iVar3) = *(undefined1 *)(param_1 + 0x16b0);
          iVar3 = *(int *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
          *(char *)(*(int *)(param_1 + 8) + iVar3) =
               (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
          *(short *)(param_1 + 0x16b0) =
               (short)((int)(uint)uVar2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f))
          ;
          *(uint *)(param_1 + 0x16b4) = (uVar6 - 0x10) + *(int *)(param_1 + 0x16b4);
        }
        else {
          *(ushort *)(param_1 + 0x16b0) =
               *(ushort *)(param_1 + 0x16b0) |
               *(short *)(param_3 + uVar8 * 4) << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
          *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + uVar6;
        }
        iVar3 = *(int *)(&DAT_007833ec + uVar8 * 4);
        if (iVar3 != 0) {
          iVar4 = *(int *)(&DAT_00783a1c + uVar8 * 4);
          sVar9 = (short)(uVar10 - iVar4);
          if (0x10 - iVar3 < *(int *)(param_1 + 0x16b4)) {
            *(ushort *)(param_1 + 0x16b0) =
                 *(ushort *)(param_1 + 0x16b0) | sVar9 << ((byte)*(int *)(param_1 + 0x16b4) & 0x1f);
            iVar5 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar5) = *(undefined1 *)(param_1 + 0x16b0);
            iVar5 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar5) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
            *(short *)(param_1 + 0x16b0) =
                 (short)((int)(uVar10 - iVar4 & 0xffff) >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f));
            *(int *)(param_1 + 0x16b4) = iVar3 + -0x10 + *(int *)(param_1 + 0x16b4);
          }
          else {
            *(ushort *)(param_1 + 0x16b0) =
                 *(ushort *)(param_1 + 0x16b0) |
                 sVar9 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
            *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + iVar3;
          }
        }
      }
    } while (local_20 < *(uint *)(param_1 + 0x1698));
  }
  uVar8 = (uint)*(ushort *)(param_2 + 0x402);
  if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16b4)) {
    uVar2 = *(ushort *)(param_2 + 0x400);
    *(ushort *)(param_1 + 0x16b0) =
         *(ushort *)(param_1 + 0x16b0) | uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
    iVar3 = *(int *)(param_1 + 0x14);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar3) = *(undefined1 *)(param_1 + 0x16b0);
    iVar3 = *(int *)(param_1 + 0x14);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar3) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16b0) >> 8);
    *(short *)(param_1 + 0x16b0) =
         (short)((int)(uint)uVar2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16b4) & 0x1f));
    *(uint *)(param_1 + 0x16b4) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16b4);
  }
  else {
    *(ushort *)(param_1 + 0x16b0) =
         *(ushort *)(param_1 + 0x16b0) |
         *(short *)(param_2 + 0x400) << ((byte)*(undefined4 *)(param_1 + 0x16b4) & 0x1f);
    *(int *)(param_1 + 0x16b4) = *(int *)(param_1 + 0x16b4) + uVar8;
  }
  *(uint *)(param_1 + 0x16ac) = (uint)*(ushort *)(param_2 + 0x402);
  return;
}

