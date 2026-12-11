// rea decompile_all
// name: FUN_004a0d10
// address: 0x4a0d10
// body: available
// range: 0x4a0d10-0x4a1603 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a0d10(int param_1,int param_2,int param_3)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int local_60;
  uint local_5c;
  uint local_54;
  int local_50;
  int local_4c;
  int local_48;
  short local_28;
  short local_18;
  short local_8;
  ushort *local_4;
  
  local_5c = 0xffffffff;
  local_50 = 0;
  local_4c = 7;
  local_48 = 4;
  if (*(ushort *)(param_2 + 2) == 0) {
    local_4c = 0x8a;
    local_48 = 3;
  }
  local_60 = 0;
  local_4 = (ushort *)(param_2 + 6);
  local_54 = (uint)*(ushort *)(param_2 + 2);
  if (-1 < param_3) {
    do {
      iVar3 = local_50;
      uVar4 = (uint)*local_4;
      iVar1 = local_50 + 1;
      if ((local_4c <= iVar1) || (local_54 != uVar4)) {
        if (iVar1 < local_48) {
          do {
            local_50 = iVar1;
            uVar5 = (uint)*(ushort *)(param_1 + 0xa70 + local_54 * 4);
            if ((int)(0x10 - uVar5) < *(int *)(param_1 + 0x16ad)) {
              uVar2 = *(ushort *)(param_1 + 0xa6e + local_54 * 4);
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar1) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
              *(short *)(param_1 + 0x16ab) =
                   (short)((int)(uint)uVar2 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
              *(uint *)(param_1 + 0x16ad) = (uVar5 - 0x10) + *(int *)(param_1 + 0x16ad);
            }
            else {
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   *(short *)(param_1 + 0xa6e + local_54 * 4) <<
                   ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar5;
            }
            iVar1 = local_50 + -1;
          } while (local_50 + -1 != 0);
        }
        else if (local_54 == 0) {
          local_50._0_2_ = (short)iVar1;
          if (iVar1 < 0xb) {
            uVar5 = (uint)*(ushort *)(param_1 + 0xab4);
            if ((int)(0x10 - uVar5) < *(int *)(param_1 + 0x16ad)) {
              uVar2 = *(ushort *)(param_1 + 0xab2);
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar1) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
              *(short *)(param_1 + 0x16ab) =
                   (short)((int)(uint)uVar2 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
              *(uint *)(param_1 + 0x16ad) = (uVar5 - 0x10) + *(int *)(param_1 + 0x16ad);
            }
            else {
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   *(short *)(param_1 + 0xab2) << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar5;
            }
            if (*(int *)(param_1 + 0x16ad) < 0xe) {
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   (short)local_50 + -3 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 3;
            }
            else {
              uVar5 = iVar3 - 2;
              local_18 = (short)uVar5;
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   local_18 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar1) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
              *(short *)(param_1 + 0x16ab) =
                   (short)((int)(uVar5 & 0xffff) >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -0xd;
            }
          }
          else {
            uVar5 = (uint)*(ushort *)(param_1 + 0xab8);
            if ((int)(0x10 - uVar5) < *(int *)(param_1 + 0x16ad)) {
              uVar2 = *(ushort *)(param_1 + 0xab6);
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar1) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
              *(short *)(param_1 + 0x16ab) =
                   (short)((int)(uint)uVar2 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
              *(uint *)(param_1 + 0x16ad) = (uVar5 - 0x10) + *(int *)(param_1 + 0x16ad);
            }
            else {
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   *(short *)(param_1 + 0xab6) << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar5;
            }
            if (*(int *)(param_1 + 0x16ad) < 10) {
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   (short)local_50 + -0xb << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 7;
            }
            else {
              uVar5 = iVar3 - 10;
              local_8 = (short)uVar5;
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   local_8 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar1) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
              *(short *)(param_1 + 0x16ab) =
                   (short)((int)(uVar5 & 0xffff) >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -9;
            }
          }
        }
        else {
          if (local_54 != local_5c) {
            uVar5 = (uint)*(ushort *)(param_1 + 0xa70 + local_54 * 4);
            if ((int)(0x10 - uVar5) < *(int *)(param_1 + 0x16ad)) {
              uVar2 = *(ushort *)(param_1 + 0xa6e + local_54 * 4);
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
              iVar1 = *(int *)(param_1 + 0x10);
              *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
              *(char *)(*(int *)(param_1 + 8) + iVar1) =
                   (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
              *(short *)(param_1 + 0x16ab) =
                   (short)((int)(uint)uVar2 >>
                          (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
              *(uint *)(param_1 + 0x16ad) = (uVar5 - 0x10) + *(int *)(param_1 + 0x16ad);
            }
            else {
              *(ushort *)(param_1 + 0x16ab) =
                   *(ushort *)(param_1 + 0x16ab) |
                   *(short *)(param_1 + 0xa6e + local_54 * 4) <<
                   ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
              *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar5;
            }
            iVar1 = local_50;
          }
          local_50 = iVar1;
          uVar5 = (uint)*(ushort *)(param_1 + 0xab0);
          if ((int)(0x10 - uVar5) < *(int *)(param_1 + 0x16ad)) {
            uVar2 = *(ushort *)(param_1 + 0xaae);
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 uVar2 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            iVar1 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
            iVar1 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar1) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
            *(short *)(param_1 + 0x16ab) =
                 (short)((int)(uint)uVar2 >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
            *(uint *)(param_1 + 0x16ad) = (uVar5 - 0x10) + *(int *)(param_1 + 0x16ad);
          }
          else {
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 *(short *)(param_1 + 0xaae) << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + uVar5;
          }
          if (*(int *)(param_1 + 0x16ad) < 0xf) {
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 (short)local_50 + -3 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 2;
          }
          else {
            local_28 = (short)(local_50 - 3U);
            *(ushort *)(param_1 + 0x16ab) =
                 *(ushort *)(param_1 + 0x16ab) |
                 local_28 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
            iVar1 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16ab);
            iVar1 = *(int *)(param_1 + 0x10);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
            *(char *)(*(int *)(param_1 + 8) + iVar1) =
                 (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
            *(short *)(param_1 + 0x16ab) =
                 (short)((int)(local_50 - 3U & 0xffff) >>
                        (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
            *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -0xe;
          }
        }
        local_50 = 0;
        local_5c = local_54;
        iVar1 = local_50;
        if (uVar4 == 0) {
          local_4c = 0x8a;
          local_48 = 3;
        }
        else if (local_54 == uVar4) {
          local_4c = 6;
          local_48 = 3;
        }
        else {
          local_4c = 7;
          local_48 = 4;
        }
      }
      local_50 = iVar1;
      local_60 = local_60 + 1;
      local_4 = local_4 + 2;
      local_54 = uVar4;
    } while (local_60 <= param_3);
  }
  return;
}

