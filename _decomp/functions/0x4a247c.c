// rea decompile_all
// name: FUN_004a247c
// address: 0x4a247c
// body: available
// range: 0x4a247c-0x4a2b4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a247c(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  short local_44;
  short local_40;
  uint local_3c;
  
  local_3c = 0;
  if (*(int *)(param_1 + 0x168f) != 0) {
    do {
      uVar6 = (uint)*(ushort *)(*(int *)(param_1 + 0x1693) + local_3c * 2);
      uVar8 = (uint)*(byte *)(*(int *)(param_1 + 0x1687) + local_3c);
      local_3c = local_3c + 1;
      if (uVar6 == 0) {
        uVar6 = (uint)*(ushort *)(param_2 + 2 + uVar8 * 4);
        if ((int)(0x10 - uVar6) < *(int *)(param_1 + 0x16ad)) {
          uVar1 = *(ushort *)(param_2 + uVar8 * 4);
          *(ushort *)(param_1 + 0x16ab) =
               *(ushort *)(param_1 + 0x16ab) |
               uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
          iVar2 = *(int *)(param_1 + 0x10);
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
          *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
          iVar2 = *(int *)(param_1 + 0x10);
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
          *(char *)(*(int *)(param_1 + 8) + iVar2) =
               (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
          *(short *)(param_1 + 0x16ab) =
               (short)((int)(uint)uVar1 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f))
          ;
          *(uint *)(param_1 + 0x16ad) = (uVar6 - 0x10) + *(int *)(param_1 + 0x16ad);
        }
        else {
          *(ushort *)(param_1 + 0x16ab) =
               *(ushort *)(param_1 + 0x16ab) |
               *(short *)(param_2 + uVar8 * 4) << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
          *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar6;
        }
      }
      else {
        uVar9 = (uint)(byte)(&DAT_0078c78c)[uVar8];
        uVar7 = (uint)*(ushort *)(param_2 + 0x406 + uVar9 * 4);
        if ((int)(0x10 - uVar7) < *(int *)(param_1 + 0x16ad)) {
          uVar1 = *(ushort *)(param_2 + 0x404 + uVar9 * 4);
          *(ushort *)(param_1 + 0x16ab) =
               *(ushort *)(param_1 + 0x16ab) |
               uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
          iVar2 = *(int *)(param_1 + 0x10);
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
          *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
          iVar2 = *(int *)(param_1 + 0x10);
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
          *(char *)(*(int *)(param_1 + 8) + iVar2) =
               (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
          *(short *)(param_1 + 0x16ab) =
               (short)((int)(uint)uVar1 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f))
          ;
          *(uint *)(param_1 + 0x16ad) = (uVar7 - 0x10) + *(int *)(param_1 + 0x16ad);
        }
        else {
          *(ushort *)(param_1 + 0x16ab) =
               *(ushort *)(param_1 + 0x16ab) |
               *(short *)(param_2 + 0x404 + uVar9 * 4) <<
               ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
          *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar7;
        }
        iVar2 = (&DAT_00777724)[uVar9];
        if (iVar2 != 0) {
          iVar3 = (&DAT_0078c88c)[uVar9];
          local_40 = (short)(uVar8 - iVar3);
          if (0x10 - iVar2 < *(int *)(param_1 + 0x16ad)) {
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 local_40 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            iVar4 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar4) = *(undefined1 *)(param_1 + 0x16ab);
            iVar4 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar4) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
            *(short *)(param_1 + 0x16ab) =
                 (short)((int)(uVar8 - iVar3 & 0xffff) >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
            *(int *)(param_1 + 0x16ad) = iVar2 + -0x10 + *(int *)(param_1 + 0x16ad);
          }
          else {
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 local_40 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + iVar2;
          }
        }
        uVar8 = uVar6 - 1;
        if (uVar8 < 0x100) {
          bVar5 = (&DAT_0078c58b)[uVar6];
        }
        else {
          bVar5 = (&DAT_0078c68c)[uVar8 >> 7];
        }
        uVar6 = (uint)bVar5;
        uVar9 = (uint)*(ushort *)(param_3 + 2 + uVar6 * 4);
        if ((int)(0x10 - uVar9) < *(int *)(param_1 + 0x16ad)) {
          uVar1 = *(ushort *)(param_3 + uVar6 * 4);
          *(ushort *)(param_1 + 0x16ab) =
               *(ushort *)(param_1 + 0x16ab) |
               uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
          iVar2 = *(int *)(param_1 + 0x10);
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
          *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
          iVar2 = *(int *)(param_1 + 0x10);
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
          *(char *)(*(int *)(param_1 + 8) + iVar2) =
               (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
          *(short *)(param_1 + 0x16ab) =
               (short)((int)(uint)uVar1 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f))
          ;
          *(uint *)(param_1 + 0x16ad) = (uVar9 - 0x10) + *(int *)(param_1 + 0x16ad);
        }
        else {
          *(ushort *)(param_1 + 0x16ab) =
               *(ushort *)(param_1 + 0x16ab) |
               *(short *)(param_3 + uVar6 * 4) << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
          *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar9;
        }
        iVar2 = (&DAT_00777798)[uVar6];
        if (iVar2 != 0) {
          iVar3 = (&DAT_0078c900)[uVar6];
          local_44 = (short)(uVar8 - iVar3);
          if (0x10 - iVar2 < *(int *)(param_1 + 0x16ad)) {
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 local_44 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            iVar4 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar4) = *(undefined1 *)(param_1 + 0x16ab);
            iVar4 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar4) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
            *(short *)(param_1 + 0x16ab) =
                 (short)((int)(uVar8 - iVar3 & 0xffff) >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
            *(int *)(param_1 + 0x16ad) = iVar2 + -0x10 + *(int *)(param_1 + 0x16ad);
          }
          else {
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 local_44 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + iVar2;
          }
        }
      }
    } while (local_3c < *(uint *)(param_1 + 0x168f));
  }
  uVar8 = (uint)*(ushort *)(param_2 + 0x402);
  if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16ad)) {
    uVar1 = *(ushort *)(param_2 + 0x400);
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) | uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar2) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
    *(short *)(param_1 + 0x16ab) =
         (short)((int)(uint)uVar1 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
    *(uint *)(param_1 + 0x16ad) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16ad);
  }
  else {
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         *(short *)(param_2 + 0x400) << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar8;
  }
  *(uint *)(param_1 + 0x16a7) = (uint)*(ushort *)(param_2 + 0x402);
  return;
}

