// rea decompile_all
// name: FUN_00409acc
// address: 0x409acc
// body: available
// range: 0x409acc-0x409b18 inclusive
// range: 0x409b1c-0x409b38 inclusive
// range: 0x409b3c-0x409b49 inclusive
// range: 0x409b4c-0x409b94 inclusive
// range: 0x409b98-0x409cb2 inclusive
// range: 0x409cb4-0x409cfe inclusive
// range: 0x409d00-0x409d26 inclusive
// range: 0x409d28-0x409db4 inclusive
// range: 0x409db8-0x409ddb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_00409acc(uint param_1)

{
  int *piVar1;
  char *pcVar2;
  uint *puVar3;
  byte *pbVar4;
  char cVar5;
  ushort uVar6;
  undefined4 *puVar7;
  byte bVar8;
  undefined4 *puVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  uint uVar14;
  char *pcVar15;
  uint uVar16;
  uint uVar17;
  undefined4 *puStack_10;
  
  if (0xa2c < param_1) {
    if (0x40a2c < param_1) {
      if ((int)param_1 < 0) {
        return (undefined4 *)0x0;
      }
      uVar16 = param_1 + 0x10013 & 0xffff0000;
      puStack_10 = VirtualAlloc((LPVOID)0x0,uVar16,0x101000,4);
      if (puStack_10 != (undefined4 *)0x0) {
        puStack_10[2] = param_1;
        puStack_10[3] = uVar16 | 4;
        FUN_004097f0();
        puVar9 = DAT_0078a878;
        *puStack_10 = &DAT_0078a874;
        puVar7 = puStack_10;
        puStack_10[1] = DAT_0078a878;
        DAT_0078a878 = puVar7;
        *puVar9 = puStack_10;
        DAT_0078a870 = 0;
        puStack_10 = puStack_10 + 4;
      }
      return puStack_10;
    }
    uVar16 = param_1 + 0xd3 & 0xffffff00;
    uVar17 = uVar16 + 0x30;
    if (DAT_0078804d != '\0') {
      FUN_00409600();
    }
    uVar14 = uVar16 - 0xb00;
    uVar13 = uVar14 >> 0xd;
    uVar10 = -1 << ((byte)(uVar14 >> 8) & 0x1f) & (&DAT_007887f0)[uVar13];
    if (uVar10 == 0) {
      uVar14 = -2 << ((byte)uVar13 & 0x1f) & _DAT_007887ec;
      if (uVar14 == 0) {
        if (DAT_007887e8 < uVar17) {
          puVar9 = (undefined4 *)FUN_00409744(uVar17);
        }
        else {
          puVar9 = (undefined4 *)((int)DAT_007887e4 - uVar17);
          DAT_007887e4 = puVar9;
          DAT_007887e8 = DAT_007887e8 - uVar17;
          puVar9[-1] = uVar17 | 2;
        }
        DAT_007887e0 = 0;
        return puVar9;
      }
      uVar13 = 0;
      if (uVar14 != 0) {
        for (; (uVar14 >> uVar13 & 1) == 0; uVar13 = uVar13 + 1) {
        }
      }
      uVar11 = 0;
      if ((&DAT_007887f0)[uVar13] != 0) {
        for (; ((uint)(&DAT_007887f0)[uVar13] >> uVar11 & 1) == 0; uVar11 = uVar11 + 1) {
        }
      }
      uVar11 = uVar11 | uVar13 << 5;
    }
    else {
      uVar11 = 0;
      if (uVar10 != 0) {
        for (; (uVar10 >> uVar11 & 1) == 0; uVar11 = uVar11 + 1) {
        }
      }
      uVar11 = uVar14 >> 8 & 0xffffffe0 | uVar11;
    }
    puVar9 = (undefined4 *)(&DAT_00788874)[uVar11 * 2];
    puVar7 = (undefined4 *)puVar9[1];
    (&DAT_00788874)[uVar11 * 2] = puVar7;
    *puVar7 = &DAT_00788870 + uVar11 * 2;
    if (&DAT_00788870 + uVar11 * 2 == puVar7) {
      bVar8 = (byte)uVar11 & 0x1f;
      puVar3 = &DAT_007887f0 + uVar13;
      *puVar3 = *puVar3 & (-2 << bVar8 | 0xfffffffeU >> 0x20 - bVar8);
      if (*puVar3 == 0) {
        (&DAT_007887ec)[(int)uVar13 >> 3] =
             (&DAT_007887ec)[(int)uVar13 >> 3] & ~('\x01' << (uVar13 & 7));
      }
    }
    uVar14 = (puVar9[-1] & 0xfffffff0) - uVar17;
    if (uVar14 == 0) {
      pbVar4 = (byte *)(((puVar9[-1] & 0xfffffff0) - 4) + (int)puVar9);
      *pbVar4 = *pbVar4 & 0xf7;
    }
    else {
      *(uint *)((int)puVar9 + uVar16 + 0x2c) = uVar14 + 3;
      *(uint *)((int)puVar9 + (uVar14 - 8) + uVar17) = uVar14;
      if (0xb2f < uVar14) {
        FUN_00409678();
      }
    }
    puVar9[-1] = uVar16 + 0x32;
    DAT_007887e0 = 0;
    return puVar9;
  }
  iVar12 = (uint)(byte)(&DAT_00788688)[param_1 + 3 >> 3] * 8;
  pcVar2 = &DAT_007750f8 + iVar12;
  pcVar15 = pcVar2;
  if (DAT_0078804d != '\0') {
    while( true ) {
      LOCK();
      cVar5 = *pcVar2;
      if (cVar5 == '\0') {
        *pcVar2 = '\x01';
      }
      UNLOCK();
      pcVar15 = pcVar2;
      if (cVar5 == '\0') break;
      pcVar15 = &DAT_00775118 + iVar12;
      LOCK();
      cVar5 = *pcVar15;
      if (cVar5 == '\0') {
        *pcVar15 = '\x01';
      }
      UNLOCK();
      if (cVar5 == '\0') break;
      pcVar15 = &DAT_00775138 + iVar12;
      LOCK();
      cVar5 = *pcVar15;
      if (cVar5 == '\0') {
        *pcVar15 = '\x01';
      }
      UNLOCK();
      if (cVar5 == '\0') break;
      Sleep(0);
      LOCK();
      cVar5 = *pcVar2;
      if (cVar5 == '\0') {
        *pcVar2 = '\x01';
      }
      UNLOCK();
      pcVar15 = pcVar2;
      if (cVar5 == '\0') break;
      Sleep(1);
    }
  }
  pcVar2 = *(char **)(pcVar15 + 8);
  puVar9 = *(undefined4 **)(pcVar2 + 0x10);
  if (pcVar2 == pcVar15) {
    iVar12 = *(int *)(pcVar15 + 0x18);
    uVar6 = *(ushort *)(pcVar15 + 2);
    if (puVar9 <= *(undefined4 **)(pcVar15 + 0x14)) {
      piVar1 = (int *)(iVar12 + 0x14);
      *piVar1 = *piVar1 + 1;
      *(uint *)(pcVar15 + 0x10) = (uint)uVar6 + (int)puVar9;
      *pcVar15 = '\0';
      puVar9[-1] = iVar12;
      return puVar9;
    }
    if (DAT_0078804d != '\0') {
      FUN_00409600();
    }
    uVar16 = (int)pcVar15[1] & _DAT_007887ec;
    if (uVar16 == 0) {
      if (DAT_007887e8 < *(ushort *)(pcVar15 + 4)) {
        uVar16 = (uint)*(ushort *)(pcVar15 + 6);
        puVar9 = (undefined4 *)FUN_00409744();
        if (puVar9 == (undefined4 *)0x0) {
          DAT_007887e0 = 0;
          *pcVar15 = '\0';
          return (undefined4 *)0x0;
        }
      }
      else {
        uVar16 = DAT_007887e8;
        if (*(ushort *)(pcVar15 + 6) + 0xb30 <= DAT_007887e8) {
          uVar16 = (uint)*(ushort *)(pcVar15 + 6);
        }
        puVar9 = (undefined4 *)((int)DAT_007887e4 - uVar16);
        DAT_007887e8 = DAT_007887e8 - uVar16;
        DAT_007887e4 = puVar9;
      }
    }
    else {
      uVar17 = 0;
      if (uVar16 != 0) {
        for (; (uVar16 >> uVar17 & 1) == 0; uVar17 = uVar17 + 1) {
        }
      }
      iVar12 = 0;
      if ((&DAT_007887f0)[uVar17] != 0) {
        for (; ((uint)(&DAT_007887f0)[uVar17] >> iVar12 & 1) == 0; iVar12 = iVar12 + 1) {
        }
      }
      iVar12 = iVar12 + uVar17 * 0x20;
      puVar9 = (undefined4 *)(&DAT_00788874)[iVar12 * 2];
      puVar7 = (undefined4 *)puVar9[1];
      (&DAT_00788874)[iVar12 * 2] = puVar7;
      *puVar7 = &DAT_00788870 + iVar12 * 2;
      if (&DAT_00788870 + iVar12 * 2 == puVar7) {
        bVar8 = (byte)iVar12 & 0x1f;
        puVar3 = &DAT_007887f0 + uVar17;
        *puVar3 = *puVar3 & (-2 << bVar8 | 0xfffffffeU >> 0x20 - bVar8);
        if (*puVar3 == 0) {
          (&DAT_007887ec)[(int)uVar17 >> 3] =
               (&DAT_007887ec)[(int)uVar17 >> 3] & ~('\x01' << (uVar17 & 7));
        }
      }
      uVar16 = puVar9[-1] & 0xfffffff0;
      if (uVar16 < 0x10a60) {
        pbVar4 = (byte *)((uVar16 - 4) + (int)puVar9);
        *pbVar4 = *pbVar4 & 0xf7;
      }
      else {
        uVar17 = (uint)*(ushort *)(pcVar15 + 6);
        iVar12 = uVar16 - uVar17;
        *(int *)((int)puVar9 + (uVar17 - 4)) = iVar12 + 3;
        *(int *)((int)puVar9 + iVar12 + -8 + uVar17) = iVar12;
        FUN_00409678();
        uVar16 = uVar17;
      }
    }
    puVar9[-1] = uVar16 + 6;
    DAT_007887e0 = 0;
    *puVar9 = pcVar15;
    puVar9[4] = 0;
    puVar9[5] = 1;
    *(undefined4 **)(pcVar15 + 0x18) = puVar9;
    *(uint *)(pcVar15 + 0x10) = (uint)*(ushort *)(pcVar15 + 2) + (int)(puVar9 + 8);
    *(uint *)(pcVar15 + 0x14) = (int)puVar9 + (uVar16 - *(ushort *)(pcVar15 + 2));
    *pcVar15 = '\0';
    puVar9[7] = puVar9;
    return puVar9 + 8;
  }
  *(int *)(pcVar2 + 0x14) = *(int *)(pcVar2 + 0x14) + 1;
  uVar16 = puVar9[-1];
  *(uint *)(pcVar2 + 0x10) = uVar16 & 0xfffffff8;
  puVar9[-1] = pcVar2;
  if ((uVar16 & 0xfffffff8) == 0) {
    iVar12 = *(int *)(pcVar2 + 8);
    *(char **)(iVar12 + 0xc) = pcVar15;
    *(int *)(pcVar15 + 8) = iVar12;
    *pcVar15 = '\0';
    return puVar9;
  }
  *pcVar15 = '\0';
  return puVar9;
}

