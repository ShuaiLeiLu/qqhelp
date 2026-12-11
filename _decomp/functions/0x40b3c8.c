// rea decompile_all
// name: FUN_0040b3c8
// address: 0x40b3c8
// body: available
// range: 0x40b3c8-0x40b543 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040b3c8(void)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined **ppuVar5;
  int iVar6;
  
  uVar1 = 0;
  iVar6 = 0;
  ppuVar5 = &PTR_LAB_00775114;
  do {
    if (*ppuVar5 == (undefined *)0x0) {
      *ppuVar5 = FUN_00408ff0;
    }
    ppuVar5[-4] = (undefined *)(ppuVar5 + -7);
    ppuVar5[-5] = (undefined *)(ppuVar5 + -7);
    uVar1 = uVar1 >> 3;
    iVar4 = *(ushort *)((int)ppuVar5 + -0x1a) - 1;
    if (iVar4 < 0) {
      iVar4 = *(ushort *)((int)ppuVar5 + -0x1a) + 6;
    }
    if (uVar1 <= (uint)(iVar4 >> 3)) {
      iVar4 = ((iVar4 >> 3) - uVar1) + 1;
      puVar2 = &DAT_00788688 + uVar1;
      do {
        *puVar2 = (char)(iVar6 << 2);
        puVar2 = puVar2 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    ppuVar5[-2] = (undefined *)0x0;
    ppuVar5[-3] = (undefined *)0x1;
    uVar1 = ((uint)*(ushort *)((int)ppuVar5 + -0x1a) * 0xc + 0xef & 0xffffff00) + 0x30;
    if (uVar1 < 0xb30) {
      uVar1 = 0xb30;
    }
    uVar1 = uVar1 + 0x4d0 >> 0xd;
    if (7 < uVar1) {
      uVar1 = 7;
    }
    *(char *)((int)ppuVar5 + -0x1b) = -('\x01' << ((byte)uVar1 & 0x1f));
    *(short *)(ppuVar5 + -6) = (short)(uVar1 << 0xd) + 0xb30;
    uVar1 = ((uint)*(ushort *)((int)ppuVar5 + -0x1a) * 0x30 + 0xef & 0xffffff00) + 0x30;
    if (uVar1 < 0x7330) {
      uVar1 = 0x7330;
    }
    if (0xff30 < uVar1) {
      uVar1 = 0xff30;
    }
    *(ushort *)((int)ppuVar5 + -0x16) =
         ((short)((uVar1 - 0x20) / (uint)*(ushort *)((int)ppuVar5 + -0x1a)) *
          *(short *)((int)ppuVar5 + -0x1a) + 0xefU & 0xff00) + 0x30;
    uVar1 = (uint)*(ushort *)((int)ppuVar5 + -0x1a);
    iVar6 = iVar6 + 1;
    ppuVar5 = ppuVar5 + 8;
  } while (iVar6 != 0x38);
  DAT_007887d0 = &DAT_007887d0;
  DAT_007887d4 = &DAT_007887d0;
  iVar6 = 0x400;
  puVar3 = &DAT_00788870;
  do {
    *puVar3 = puVar3;
    puVar3[1] = puVar3;
    puVar3 = puVar3 + 2;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  DAT_0078a874 = &DAT_0078a874;
  DAT_0078a878 = &DAT_0078a874;
  return;
}

