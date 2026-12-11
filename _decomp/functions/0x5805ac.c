// rea decompile_all
// name: FUN_005805ac
// address: 0x5805ac
// body: available
// range: 0x5805ac-0x580874 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005805ac(int param_1)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  
  if (*(int *)(param_1 + 0x16bc) < 0xe) {
    *(ushort *)(param_1 + 0x16b8) =
         *(ushort *)(param_1 + 0x16b8) | 2 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
    *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + 3;
  }
  else {
    *(ushort *)(param_1 + 0x16b8) =
         *(ushort *)(param_1 + 0x16b8) | 2 << ((byte)*(int *)(param_1 + 0x16bc) & 0x1f);
    iVar1 = *(int *)(param_1 + 0x14);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16b8);
    iVar1 = *(int *)(param_1 + 0x14);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar1) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
    *(short *)(param_1 + 0x16b8) =
         (short)(2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
    *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + -0xd;
  }
  uVar2 = DAT_0077c708;
  uVar3 = (uint)DAT_0077c70a;
  if ((int)(0x10 - uVar3) < *(int *)(param_1 + 0x16bc)) {
    *(ushort *)(param_1 + 0x16b8) =
         *(ushort *)(param_1 + 0x16b8) | DAT_0077c708 << ((byte)*(int *)(param_1 + 0x16bc) & 0x1f);
    iVar1 = *(int *)(param_1 + 0x14);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
    *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16b8);
    iVar1 = *(int *)(param_1 + 0x14);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
    *(char *)(*(int *)(param_1 + 8) + iVar1) =
         (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
    *(short *)(param_1 + 0x16b8) =
         (short)((int)(uint)uVar2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
    *(uint *)(param_1 + 0x16bc) = (uVar3 - 0x10) + *(int *)(param_1 + 0x16bc);
  }
  else {
    *(ushort *)(param_1 + 0x16b8) =
         *(ushort *)(param_1 + 0x16b8) |
         DAT_0077c708 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
    *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar3;
  }
  FUN_005810a4(param_1);
  iVar1 = *(int *)(param_1 + 0x16bc);
  if ((*(int *)(param_1 + 0x16b4) + 0xb) - iVar1 < 9) {
    if (iVar1 < 0xe) {
      *(ushort *)(param_1 + 0x16b8) =
           *(ushort *)(param_1 + 0x16b8) | 2 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
      *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + 3;
    }
    else {
      *(ushort *)(param_1 + 0x16b8) = *(ushort *)(param_1 + 0x16b8) | 2 << ((byte)iVar1 & 0x1f);
      iVar1 = *(int *)(param_1 + 0x14);
      *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16b8);
      iVar1 = *(int *)(param_1 + 0x14);
      *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      *(char *)(*(int *)(param_1 + 8) + iVar1) =
           (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
      *(short *)(param_1 + 0x16b8) =
           (short)(2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
      *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + -0xd;
    }
    uVar2 = DAT_0077c708;
    uVar3 = (uint)DAT_0077c70a;
    if ((int)(0x10 - uVar3) < *(int *)(param_1 + 0x16bc)) {
      *(ushort *)(param_1 + 0x16b8) =
           *(ushort *)(param_1 + 0x16b8) | DAT_0077c708 << ((byte)*(int *)(param_1 + 0x16bc) & 0x1f)
      ;
      iVar1 = *(int *)(param_1 + 0x14);
      *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      *(undefined1 *)(*(int *)(param_1 + 8) + iVar1) = *(undefined1 *)(param_1 + 0x16b8);
      iVar1 = *(int *)(param_1 + 0x14);
      *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      *(char *)(*(int *)(param_1 + 8) + iVar1) =
           (char)((ushort)*(undefined2 *)(param_1 + 0x16b8) >> 8);
      *(short *)(param_1 + 0x16b8) =
           (short)((int)(uint)uVar2 >> (0x10U - (char)*(undefined4 *)(param_1 + 0x16bc) & 0x1f));
      *(uint *)(param_1 + 0x16bc) = (uVar3 - 0x10) + *(int *)(param_1 + 0x16bc);
    }
    else {
      *(ushort *)(param_1 + 0x16b8) =
           *(ushort *)(param_1 + 0x16b8) |
           DAT_0077c708 << ((byte)*(undefined4 *)(param_1 + 0x16bc) & 0x1f);
      *(int *)(param_1 + 0x16bc) = *(int *)(param_1 + 0x16bc) + uVar3;
    }
    FUN_005810a4(param_1);
  }
  *(undefined4 *)(param_1 + 0x16b4) = 7;
  return;
}

