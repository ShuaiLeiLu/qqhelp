// rea decompile_all
// name: FUN_00516968
// address: 0x516968
// body: available
// range: 0x516968-0x516ce8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00516968(undefined4 param_1,int *param_2,undefined4 *param_3,char param_4,int param_5)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  int iVar6;
  int cx;
  HDC pHVar7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  byte bVar13;
  int aiStackY_1818 [1515];
  undefined4 *puVar14;
  DWORD DVar15;
  undefined4 uVar16;
  undefined1 *puVar17;
  int local_3c [4];
  undefined4 local_2c [4];
  int local_1c;
  int local_18;
  int local_14;
  undefined4 *local_10;
  int *local_c;
  undefined4 local_8;
  
  bVar13 = 0;
  if (*(int *)(param_5 + 0x28) != 0) {
    local_10 = param_3;
    local_c = param_2;
    local_8 = param_1;
    local_14 = FUN_004b5f40(param_5);
    uVar2 = FUN_0055aa68(param_5 + 0xc,0);
    iVar12 = (int)uVar2 >> 1;
    if (iVar12 < 0) {
      iVar12 = iVar12 + (uint)((uVar2 & 1) != 0);
    }
    if (param_4 == '\0') {
      iVar11 = *local_c;
      local_18 = local_c[2] - local_14;
      local_1c = local_c[3] - iVar12;
      piVar10 = (int *)(param_5 + 0x10 + (uint)bVar13 * -8);
      local_2c[0] = *(undefined4 *)(param_5 + 0xc);
      piVar9 = piVar10 + (uint)bVar13 * -2 + 1;
      aiStackY_1818[(uint)bVar13 * -2 + 0x5fc] = *piVar10;
      aiStackY_1818[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5fd] = *piVar9;
      (aiStackY_1818 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5fd)[(uint)bVar13 * -2 + 1] =
           piVar9[(uint)bVar13 * -2 + 1];
      if (iVar11 < local_18) {
        do {
          iVar8 = local_c[1];
          if (iVar8 < local_1c) {
            do {
              iVar3 = param_5;
              puVar14 = local_10;
              FUN_00407b64(iVar11,iVar8,local_14 + iVar11,local_3c,iVar12 + iVar8);
              FUN_0052515c(local_3c,local_2c,local_8,iVar3,puVar14);
              iVar8 = iVar8 + iVar12;
            } while (iVar8 < local_1c);
          }
          iVar11 = iVar11 + local_14;
        } while (iVar11 < local_18);
      }
      iVar8 = local_c[1];
      if (iVar8 < local_1c) {
        do {
          iVar3 = param_5;
          puVar14 = local_10;
          FUN_00407b64(iVar11,iVar8,local_c[2],local_3c,iVar12 + iVar8);
          FUN_0052515c(local_3c,local_2c,local_8,iVar3,puVar14);
          iVar8 = iVar8 + iVar12;
        } while (iVar8 < local_1c);
      }
      FUN_00407b64(0xffffffff,0xffffffff,0xffffffff,local_3c,0xffffffff);
      piVar10 = local_c + (uint)bVar13 * -2 + 1;
      *local_c = local_3c[0];
      *piVar10 = aiStackY_1818[(uint)bVar13 * -2 + 0x5f8];
      piVar10[(uint)bVar13 * -2 + 1] = aiStackY_1818[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5f9];
      (piVar10 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1] =
           (aiStackY_1818 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5f9)[(uint)bVar13 * -2 + 1];
    }
    else if (param_4 == '\n') {
      iVar11 = *local_c;
      local_18 = local_c[2] - local_14;
      local_1c = local_c[3] - iVar12;
      piVar10 = (int *)(param_5 + 0x10 + (uint)bVar13 * -8);
      local_2c[0] = *(undefined4 *)(param_5 + 0xc);
      piVar9 = piVar10 + (uint)bVar13 * -2 + 1;
      aiStackY_1818[(uint)bVar13 * -2 + 0x5fc] = *piVar10;
      aiStackY_1818[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5fd] = *piVar9;
      (aiStackY_1818 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5fd)[(uint)bVar13 * -2 + 1] =
           piVar9[(uint)bVar13 * -2 + 1];
      iVar8 = 0;
      if (iVar11 < local_18) {
        do {
          iVar8 = local_c[1];
          if (iVar8 < local_1c) {
            do {
              iVar3 = param_5;
              puVar14 = local_10;
              FUN_00407b64(iVar11,iVar8,local_14 + iVar11,local_3c,iVar12 + iVar8);
              FUN_0052515c(local_3c,local_2c,local_8,iVar3,puVar14);
              iVar8 = iVar8 + iVar12;
            } while (iVar8 < local_1c);
          }
          iVar11 = iVar11 + local_14;
        } while (iVar11 < local_18);
      }
      if (*(char *)(local_10 + 8) == '\0') {
        cVar1 = FUN_0043b9c8(local_8);
        if (cVar1 == '\a') {
          uVar16 = 0xff;
          FUN_00407b64(*local_c,iVar8,local_c[2],local_3c,local_c[3]);
          FUN_005239c8(local_8,local_3c,local_10[3],uVar16);
          uVar16 = 0xff;
          FUN_00407b64(iVar11,local_c[1],local_c[2],local_3c,local_c[3]);
          FUN_005239c8(local_8,local_3c,local_10[3],uVar16);
        }
        else {
          FUN_00407b64(*local_c,iVar8,local_c[2],local_3c,local_c[3]);
          puVar17 = (undefined1 *)local_3c;
          FUN_0043b8dc(local_8);
          uVar16 = FUN_00436ed0();
          FUN_00510860(uVar16,puVar17,local_10[3]);
          FUN_00407b64(iVar11,local_c[1],local_c[2],local_3c,local_c[3]);
          puVar17 = (undefined1 *)local_3c;
          FUN_0043b8dc(local_8);
          uVar16 = FUN_00436ed0();
          FUN_00510860(uVar16,puVar17,local_10[3]);
        }
      }
      else {
        DVar15 = 0xcc0020;
        iVar3 = local_10[2] + iVar8;
        iVar4 = *local_c + local_10[1];
        FUN_0043b8dc(*local_10);
        pHVar5 = (HDC)FUN_00436ed0();
        iVar6 = local_c[3] - iVar8;
        cx = FUN_0055aa54(local_c,0);
        iVar12 = *local_c;
        FUN_0043b8dc(local_8);
        pHVar7 = (HDC)FUN_00436ed0();
        BitBlt(pHVar7,iVar12,iVar8,cx,iVar6,pHVar5,iVar4,iVar3,DVar15);
        DVar15 = 0xcc0020;
        iVar8 = local_c[1] + local_10[2];
        iVar3 = local_10[1] + iVar11;
        FUN_0043b8dc(*local_10);
        pHVar5 = (HDC)FUN_00436ed0();
        iVar4 = FUN_0055aa68(local_c,0);
        iVar6 = local_c[2] - iVar11;
        iVar12 = local_c[1];
        FUN_0043b8dc(local_8);
        pHVar7 = (HDC)FUN_00436ed0();
        BitBlt(pHVar7,iVar11,iVar12,iVar6,iVar4,pHVar5,iVar3,iVar8,DVar15);
      }
      FUN_00407b64(0xffffffff,0xffffffff,0xffffffff,local_3c,0xffffffff);
      piVar10 = local_c + (uint)bVar13 * -2 + 1;
      *local_c = local_3c[0];
      *piVar10 = aiStackY_1818[(uint)bVar13 * -2 + 0x5f8];
      piVar10[(uint)bVar13 * -2 + 1] = aiStackY_1818[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5f9];
      (piVar10 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1] =
           (aiStackY_1818 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 0x5f9)[(uint)bVar13 * -2 + 1];
    }
  }
  return;
}

