// rea decompile_all
// name: FUN_00516320
// address: 0x516320
// body: available
// range: 0x516320-0x516822 inclusive
// range: 0x516843-0x516964 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00516320(undefined4 param_1,int *param_2,int *param_3,char param_4,int *param_5)

{
  char cVar1;
  int hSrc;
  int wDest;
  HDC pHVar2;
  HDC pHVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  byte bVar9;
  int aiStackY_1810 [1513];
  int iVar10;
  int iVar11;
  int iVar12;
  DWORD DVar13;
  int local_34 [4];
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  bVar9 = 0;
  local_c = param_2;
  local_8 = param_1;
  if ((param_3 == (int *)0x0) || (cVar1 = (**(code **)(*param_3 + 0x1c))(), cVar1 != '\0')) {
    local_24 = *param_5;
    if (local_24 == 0) {
      if (param_5[10] == 0) {
        return;
      }
      local_24 = *(int *)(param_5[10] + 0x7a80);
    }
    local_14 = FUN_0055aa54(param_5 + 3,0);
    hSrc = FUN_0055aa68(param_5 + 3,0);
    local_20 = 0;
    if (param_4 == '\x01') {
      iVar7 = 3;
      pHVar2 = (HDC)FUN_00436ed0(local_8);
      SetStretchBltMode(pHVar2,iVar7);
      DVar13 = 0xcc0020;
      iVar7 = param_5[4];
      iVar12 = param_5[3];
      iVar6 = local_14;
      FUN_0043b8dc(local_24);
      pHVar2 = (HDC)FUN_00436ed0();
      iVar4 = FUN_0055aa68(local_c,0);
      iVar5 = FUN_0055aa54(local_c,0);
      iVar11 = local_c[1];
      iVar10 = *local_c;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      StretchBlt(pHVar3,iVar10,iVar11,iVar5,iVar4,pHVar2,iVar12,iVar7,iVar6,hSrc,DVar13);
      FUN_00407b64(0xffffffff,0xffffffff,0xffffffff,local_34,0xffffffff);
      piVar8 = local_c + (uint)bVar9 * -2 + 1;
      *local_c = local_34[0];
      *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
      piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
      (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
    }
    else if (param_4 == '\x04') {
      iVar7 = 3;
      pHVar2 = (HDC)FUN_00436ed0(local_8);
      SetStretchBltMode(pHVar2,iVar7);
      DVar13 = 0xcc0020;
      iVar7 = param_5[4];
      iVar12 = param_5[3];
      iVar4 = local_14;
      iVar5 = hSrc;
      FUN_0043b8dc(local_24);
      pHVar2 = (HDC)FUN_00436ed0();
      iVar6 = hSrc;
      wDest = FUN_0055aa54(local_c,0);
      iVar11 = local_c[1];
      iVar10 = *local_c;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      StretchBlt(pHVar3,iVar10,iVar11,wDest,iVar6,pHVar2,iVar12,iVar7,iVar4,iVar5,DVar13);
      FUN_00407b64(*local_c,local_c[1] + hSrc,local_c[2],local_34,local_c[3]);
      piVar8 = local_c + (uint)bVar9 * -2 + 1;
      *local_c = local_34[0];
      *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
      piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
      (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
    }
    else if (param_4 == '\x05') {
      iVar7 = 3;
      pHVar2 = (HDC)FUN_00436ed0(local_8);
      SetStretchBltMode(pHVar2,iVar7);
      DVar13 = 0xcc0020;
      iVar7 = param_5[4];
      iVar12 = param_5[3];
      iVar4 = local_14;
      FUN_0043b8dc(local_24);
      pHVar2 = (HDC)FUN_00436ed0();
      iVar5 = FUN_0055aa68(local_c,0);
      iVar11 = local_c[1];
      iVar10 = *local_c;
      iVar6 = local_14;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      StretchBlt(pHVar3,iVar10,iVar11,iVar6,iVar5,pHVar2,iVar12,iVar7,iVar4,hSrc,DVar13);
      FUN_00407b64(*local_c + local_14,local_c[1],local_c[2],local_34,local_c[3]);
      piVar8 = local_c + (uint)bVar9 * -2 + 1;
      *local_c = local_34[0];
      *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
      piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
      (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
    }
    else if (param_4 == '\n') {
      local_10 = *local_c;
      local_18 = local_c[2] - local_14;
      local_1c = local_c[3] - hSrc;
      if (local_10 < local_18) {
        do {
          iVar7 = local_c[1];
          if (iVar7 < local_1c) {
            do {
              DVar13 = 0xcc0020;
              iVar12 = param_5[4];
              iVar11 = param_5[3];
              FUN_0043b8dc(local_24);
              pHVar2 = (HDC)FUN_00436ed0();
              iVar10 = local_10;
              iVar6 = iVar7;
              iVar4 = local_14;
              iVar5 = hSrc;
              pHVar3 = (HDC)FUN_00436ed0(local_8);
              BitBlt(pHVar3,iVar10,iVar6,iVar4,iVar5,pHVar2,iVar11,iVar12,DVar13);
              iVar7 = iVar7 + hSrc;
            } while (iVar7 < local_1c);
          }
          local_10 = local_10 + local_14;
        } while (local_10 < local_18);
      }
      iVar7 = local_c[1];
      if (iVar7 < local_1c) {
        do {
          DVar13 = 0xcc0020;
          iVar12 = param_5[4];
          iVar11 = param_5[3];
          FUN_0043b8dc(local_24);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar5 = local_c[2] - local_10;
          iVar10 = local_10;
          iVar6 = iVar7;
          iVar4 = hSrc;
          pHVar3 = (HDC)FUN_00436ed0(local_8);
          BitBlt(pHVar3,iVar10,iVar6,iVar5,iVar4,pHVar2,iVar11,iVar12,DVar13);
          iVar7 = iVar7 + hSrc;
        } while (iVar7 < local_1c);
      }
      FUN_00407b64(0xffffffff,0xffffffff,0xffffffff,local_34,0xffffffff);
      piVar8 = local_c + (uint)bVar9 * -2 + 1;
      *local_c = local_34[0];
      *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
      piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
      (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
    }
    else {
      local_10 = *local_c;
      if (param_4 == '\0') {
        local_18 = local_c[2] - local_14;
        local_1c = local_c[3] - hSrc;
      }
      else if (param_4 == '\x02') {
        local_18 = local_c[2] - local_14;
        local_1c = local_c[1];
      }
      else if (param_4 == '\x03') {
        local_1c = local_c[3] - hSrc;
        local_18 = local_10;
      }
      else if (param_4 == '\x06') {
        local_20 = local_c[1];
        local_1c = local_c[3] - hSrc;
        local_c[1] = local_1c;
        local_18 = local_c[2] - local_14;
      }
      else {
        *local_c = local_c[2] - local_14;
        local_1c = local_c[3] - hSrc;
        local_20 = local_10;
        local_18 = local_c[2] - local_14;
      }
      if (local_10 < local_18) {
        do {
          iVar7 = local_c[1];
          if (iVar7 < local_1c) {
            do {
              DVar13 = 0xcc0020;
              iVar12 = param_5[4];
              iVar11 = param_5[3];
              FUN_0043b8dc(local_24);
              pHVar2 = (HDC)FUN_00436ed0();
              iVar10 = local_10;
              iVar6 = iVar7;
              iVar4 = local_14;
              iVar5 = hSrc;
              pHVar3 = (HDC)FUN_00436ed0(local_8);
              BitBlt(pHVar3,iVar10,iVar6,iVar4,iVar5,pHVar2,iVar11,iVar12,DVar13);
              iVar7 = iVar7 + hSrc;
            } while (iVar7 < local_1c);
          }
          DVar13 = 0xcc0020;
          iVar12 = param_5[4];
          iVar11 = param_5[3];
          FUN_0043b8dc(local_24);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar4 = local_c[3] - iVar7;
          iVar10 = local_10;
          iVar6 = local_14;
          pHVar3 = (HDC)FUN_00436ed0(local_8);
          BitBlt(pHVar3,iVar10,iVar7,iVar6,iVar4,pHVar2,iVar11,iVar12,DVar13);
          local_10 = local_10 + local_14;
        } while (local_10 < local_18);
      }
      iVar7 = local_c[1];
      if (iVar7 < local_1c) {
        do {
          DVar13 = 0xcc0020;
          iVar12 = param_5[4];
          iVar11 = param_5[3];
          FUN_0043b8dc(local_24);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar5 = local_c[2] - local_10;
          iVar10 = local_10;
          iVar6 = iVar7;
          iVar4 = hSrc;
          pHVar3 = (HDC)FUN_00436ed0(local_8);
          BitBlt(pHVar3,iVar10,iVar6,iVar5,iVar4,pHVar2,iVar11,iVar12,DVar13);
          iVar7 = iVar7 + hSrc;
        } while (iVar7 < local_1c);
      }
      DVar13 = 0xcc0020;
      iVar12 = param_5[4];
      iVar11 = param_5[3];
      FUN_0043b8dc(local_24);
      pHVar2 = (HDC)FUN_00436ed0();
      iVar6 = local_c[3] - iVar7;
      iVar4 = local_c[2] - local_10;
      iVar10 = local_10;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      BitBlt(pHVar3,iVar10,iVar7,iVar4,iVar6,pHVar2,iVar11,iVar12,DVar13);
      switch(param_4) {
      case '\0':
        FUN_00407b64(0xffffffff,0xffffffff,0xffffffff,local_34,0xffffffff);
        piVar8 = local_c + (uint)bVar9 * -2 + 1;
        *local_c = local_34[0];
        *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
        piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
        break;
      case '\x02':
        FUN_00407b64(*local_c,local_c[1] + hSrc,local_c[2],local_34,local_c[3]);
        piVar8 = local_c + (uint)bVar9 * -2 + 1;
        *local_c = local_34[0];
        *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
        piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
        break;
      case '\x03':
        FUN_00407b64(*local_c + local_14,local_c[1],local_c[2],local_34,local_c[3]);
        piVar8 = local_c + (uint)bVar9 * -2 + 1;
        *local_c = local_34[0];
        *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
        piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
        break;
      case '\x06':
        FUN_00407b64(*local_c,local_20,local_c[2],local_34,local_c[3] - hSrc);
        piVar8 = local_c + (uint)bVar9 * -2 + 1;
        *local_c = local_34[0];
        *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
        piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
        break;
      case '\a':
        FUN_00407b64(local_20,local_c[1],local_c[2] - local_14,local_34,local_c[3]);
        piVar8 = local_c + (uint)bVar9 * -2 + 1;
        *local_c = local_34[0];
        *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
        piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
      }
    }
  }
  else {
    FUN_005160dc(local_8,local_c,param_3);
    FUN_00407b64(0xffffffff,0xffffffff,0xffffffff,local_34,0xffffffff);
    piVar8 = local_c + (uint)bVar9 * -2 + 1;
    *local_c = local_34[0];
    *piVar8 = aiStackY_1810[(uint)bVar9 * -2 + 0x5f8];
    piVar8[(uint)bVar9 * -2 + 1] = aiStackY_1810[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
    (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (aiStackY_1810 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
  }
  return;
}

