// rea decompile_all
// name: FUN_0057fb0c
// address: 0x57fb0c
// body: available
// range: 0x57fb0c-0x57fb77 inclusive
// range: 0x57fb7d-0x580192 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057fb0c(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int local_30;
  uint local_2c;
  ushort *local_14;
  
  iVar7 = 4;
  iVar2 = 7;
  local_2c = 0xffffffff;
  if (*(ushort *)(param_2 + 2) == 0) {
    iVar2 = 0x8a;
    iVar7 = 3;
  }
  local_30 = 0;
  local_14 = (ushort *)(param_2 + 6);
  iVar3 = 0;
  uVar5 = (uint)*(ushort *)(param_2 + 2);
  if (-1 < param_3) {
    do {
      iVar4 = iVar3 + 1;
      uVar6 = (uint)*local_14;
      if ((iVar2 <= iVar4) || (uVar6 != uVar5)) {
        if (iVar4 < iVar7) {
          do {
            uVar8 = (uint)*(ushort *)(param_1 + 0xa7e + uVar5 * 4);
            if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16bc)) {
              uVar1 = *(ushort *)(param_1 + 0xa7c + uVar5 * 4);
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar2) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
              *(short *)(param_1 + 0x16b8) =
                   (short)((int)(uint)uVar1 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
              *(uint *)(param_1 + 0x16bc) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16bc);
            }
            else {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   *(short *)(param_1 + 0xa7c + uVar5 * 4) <<
                   ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar8;
            }
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        else if (uVar5 == 0) {
          if (iVar4 < 0xb) {
            uVar8 = (uint)*(ushort *)(param_1 + 0xac2);
            if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16bc)) {
              uVar1 = *(ushort *)(param_1 + 0xac0);
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar2) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
              *(short *)(param_1 + 0x16b8) =
                   (short)((int)(uint)uVar1 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
              *(uint *)(param_1 + 0x16bc) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16bc);
            }
            else {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   *(short *)(param_1 + 0xac0) << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar8;
            }
            if (*(int *)(param_1 + 0x16bc) < 0xe) {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   (short)iVar4 + -3 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + 3;
            }
            else {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   (short)(iVar3 - 2U) << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar2) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
              *(short *)(param_1 + 0x16b8) =
                   (short)((int)(iVar3 - 2U & 0xffff) >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + -0xd;
            }
          }
          else {
            uVar8 = (uint)*(ushort *)(param_1 + 0xac6);
            if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16bc)) {
              uVar1 = *(ushort *)(param_1 + 0xac4);
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar2) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
              *(short *)(param_1 + 0x16b8) =
                   (short)((int)(uint)uVar1 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
              *(uint *)(param_1 + 0x16bc) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16bc);
            }
            else {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   *(short *)(param_1 + 0xac4) << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar8;
            }
            if (*(int *)(param_1 + 0x16bc) < 10) {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   (short)iVar4 + -0xb << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + 7;
            }
            else {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   (short)(iVar3 - 10U) << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar2) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
              *(short *)(param_1 + 0x16b8) =
                   (short)((int)(iVar3 - 10U & 0xffff) >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + -9;
            }
          }
        }
        else {
          if (uVar5 != local_2c) {
            uVar8 = (uint)*(ushort *)(param_1 + 0xa7e + uVar5 * 4);
            if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16bc)) {
              uVar1 = *(ushort *)(param_1 + 0xa7c + uVar5 * 4);
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
              iVar2 = *(int *)(param_1 + 0x14);
              *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar2) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
              *(short *)(param_1 + 0x16b8) =
                   (short)((int)(uint)uVar1 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
              *(uint *)(param_1 + 0x16bc) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16bc);
            }
            else {
              *(ushort *)(param_1 + 0x16b8) =
                   *(ushort *)(param_1 + 0x16b8) |
                   *(short *)(param_1 + 0xa7c + uVar5 * 4) <<
                   ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
              *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar8;
            }
            iVar4 = iVar3;
          }
          uVar8 = (uint)*(ushort *)(param_1 + 0xabe);
          if ((int)(0x10 - uVar8) < *(int *)(param_1 + 0x16bc)) {
            uVar1 = *(ushort *)(param_1 + 0xabc);
            *(ushort *)(param_1 + 0x16b8) =
                 *(ushort *)(param_1 + 0x16b8) |
                 uVar1 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
            iVar2 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
            iVar2 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar2) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
            *(short *)(param_1 + 0x16b8) =
                 (short)((int)(uint)uVar1 >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
            *(uint *)(param_1 + 0x16bc) = (uVar8 - 0x10) + *(int *)(param_1 + 0x16bc);
          }
          else {
            *(ushort *)(param_1 + 0x16b8) =
                 *(ushort *)(param_1 + 0x16b8) |
                 *(short *)(param_1 + 0xabc) << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
            *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar8;
          }
          if (*(int *)(param_1 + 0x16bc) < 0xf) {
            *(ushort *)(param_1 + 0x16b8) =
                 *(ushort *)(param_1 + 0x16b8) |
                 (short)iVar4 + -3 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
            *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + 2;
          }
          else {
            *(ushort *)(param_1 + 0x16b8) =
                 *(ushort *)(param_1 + 0x16b8) |
                 (short)(iVar4 - 3U) << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
            iVar2 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16b8);
            iVar2 = *(int *)(param_1 + 0x14);
            *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar2) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
            *(short *)(param_1 + 0x16b8) =
                 (short)((int)(iVar4 - 3U & 0xffff) >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
            *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + -0xe;
          }
        }
        iVar4 = 0;
        local_2c = uVar5;
        if (uVar6 == 0) {
          iVar2 = 0x8a;
          iVar7 = 3;
        }
        else if (uVar6 == uVar5) {
          iVar2 = 6;
          iVar7 = 3;
        }
        else {
          iVar2 = 7;
          iVar7 = 4;
        }
      }
      local_30 = local_30 + 1;
      local_14 = local_14 + 2;
      iVar3 = iVar4;
      uVar5 = uVar6;
    } while (local_30 <= param_3);
  }
  return;
}

