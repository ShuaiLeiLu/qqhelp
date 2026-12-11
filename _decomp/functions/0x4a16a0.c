// rea decompile_all
// name: FUN_004a16a0
// address: 0x4a16a0
// body: available
// range: 0x4a16a0-0x4a1a9e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a16a0(int param_1,int param_2,int param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  byte *local_38;
  short local_2c;
  short local_24;
  short local_1c;
  int local_14;
  short local_10;
  short local_c;
  
  if (*(int *)(param_1 + 0x16ad) < 0xc) {
    local_c = (short)param_2;
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         local_c + -0x101 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 5;
  }
  else {
    local_1c = (short)(param_2 - 0x101U);
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         local_1c << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar2) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
    *(short *)(param_1 + 0x16ab) =
         (short)((int)(param_2 - 0x101U & 0xffff) >>
                (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -0xb;
  }
  if (*(int *)(param_1 + 0x16ad) < 0xc) {
    local_10 = (short)param_3;
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         local_10 + -1 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 5;
  }
  else {
    local_24 = (short)(param_3 - 1U);
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         local_24 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar2) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
    *(short *)(param_1 + 0x16ab) =
         (short)((int)(param_3 - 1U & 0xffff) >>
                (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -0xb;
  }
  if (*(int *)(param_1 + 0x16ad) < 0xd) {
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         (short)param_4 + -4 << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 4;
  }
  else {
    local_2c = (short)(param_4 - 4U);
    *(ushort *)(param_1 + 0x16ab) =
         *(ushort *)(param_1 + 0x16ab) |
         local_2c << ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar2) = *(undefined1 *)(param_1 + 0x16ab);
    iVar2 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar2) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16ab) >> 8);
    *(short *)(param_1 + 0x16ab) =
         (short)((int)(param_4 - 4U & 0xffff) >>
                (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
    *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -0xc;
  }
  local_14 = 0;
  local_38 = &DAT_0077785c;
  if (0 < param_4) {
    do {
      if (*(int *)(param_1 + 0x16ad) < 0xe) {
        *(ushort *)(param_1 + 0x16ab) =
             *(ushort *)(param_1 + 0x16ab) |
             *(short *)(param_1 + 0xa70 + (uint)*local_38 * 4) <<
             ((byte)*(undefined4 *)(param_1 + 0x16ad) & 0x1f);
        *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + 3;
      }
      else {
        uVar1 = *(ushort *)(param_1 + 0xa70 + (uint)*local_38 * 4);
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
             (short)((int)(uint)uVar1 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16ad) & 0x1f));
        *(int *)(param_1 + 0x16ad) = *(int *)(param_1 + 0x16ad) + -0xd;
      }
      local_14 = local_14 + 1;
      local_38 = local_38 + 1;
    } while (local_14 < param_4);
  }
  FUN_004a0d10(param_1,param_1 + 0x86,param_2 + -1);
  FUN_004a0d10(param_1,param_1 + 0x97a,param_3 + -1);
  return;
}

