// rea decompile_all
// name: FUN_004c0cac
// address: 0x4c0cac
// body: available
// range: 0x4c0cac-0x4c119a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_004c0cac(int param_1,int *param_2,undefined4 param_3,char param_4,uint param_5,byte param_6
                 )

{
  LOGPALETTE *pLVar1;
  undefined2 *puVar2;
  BYTE BVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  undefined2 extraout_var_09;
  undefined2 extraout_var_10;
  undefined2 extraout_var_11;
  undefined2 extraout_var_12;
  BYTE *pBVar7;
  int iVar8;
  undefined1 *puVar9;
  LOGPALETTE local_438 [128];
  code *local_34;
  int local_30;
  code *local_2c;
  int local_28;
  undefined2 *local_24;
  undefined2 *local_20;
  undefined2 *local_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  uint local_c;
  uint local_8;
  
  FUN_00403aac(local_438,0x404,0);
  local_438[0].palVersion = 0x300;
  if (param_5 < 0x101) {
    local_438[0].palNumEntries = (WORD)param_5;
  }
  else {
    local_438[0].palNumEntries = 0x100;
  }
  if (param_6 < 2) {
    local_10 = (undefined1 *)*param_2;
    if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
      local_2c = FUN_004ba224;
    }
    else {
      local_2c = FUN_004ba22c;
    }
    if (param_4 == '\0') {
      uVar5 = (uint)local_438[0].palNumEntries;
      local_28 = param_1;
      if (-1 < (int)(uVar5 - 1)) {
        pLVar1 = local_438;
        do {
          BVar3 = (*local_2c)(local_28,*local_10);
          pLVar1->palPalEntry[0].peRed = BVar3;
          local_10 = local_10 + 1;
          BVar3 = (*local_2c)(local_28,*local_10);
          pLVar1->palPalEntry[0].peGreen = BVar3;
          local_10 = local_10 + 1;
          BVar3 = (*local_2c)(local_28,*local_10);
          pLVar1->palPalEntry[0].peBlue = BVar3;
          puVar9 = local_10 + 1;
          if (param_6 == 1) {
            puVar9 = local_10 + 2;
          }
          local_10 = puVar9;
          uVar5 = uVar5 - 1;
          pLVar1 = (LOGPALETTE *)pLVar1->palPalEntry;
        } while (uVar5 != 0);
      }
    }
    else {
      uVar5 = (uint)local_438[0].palNumEntries;
      local_28 = param_1;
      if (-1 < (int)(uVar5 - 1)) {
        pBVar7 = &local_438[0].palPalEntry[0].peBlue;
        do {
          BVar3 = (*local_2c)(local_28,*local_10);
          *pBVar7 = BVar3;
          local_10 = local_10 + 1;
          BVar3 = (*local_2c)(local_28,*local_10);
          pBVar7[-1] = BVar3;
          local_10 = local_10 + 1;
          BVar3 = (*local_2c)(local_28,*local_10);
          ((PALETTEENTRY *)(pBVar7 + -2))->peRed = BVar3;
          puVar9 = local_10 + 1;
          if (param_6 == 1) {
            puVar9 = local_10 + 2;
          }
          local_10 = puVar9;
          pBVar7 = pBVar7 + 4;
          uVar5 = uVar5 - 1;
        } while (uVar5 != 0);
      }
    }
  }
  else if ((byte)(param_6 - 2) < 2) {
    local_10 = (undefined1 *)*param_2;
    local_14 = (undefined1 *)param_2[1];
    local_18 = (undefined1 *)param_2[2];
    if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
      local_2c = FUN_004ba224;
    }
    else {
      local_2c = FUN_004ba22c;
    }
    uVar5 = (uint)local_438[0].palNumEntries;
    local_28 = param_1;
    if (-1 < (int)(uVar5 - 1)) {
      pLVar1 = local_438;
      do {
        BVar3 = (*local_2c)(local_28,*local_10);
        pLVar1->palPalEntry[0].peRed = BVar3;
        local_10 = local_10 + 1;
        BVar3 = (*local_2c)(local_28,*local_14);
        pLVar1->palPalEntry[0].peGreen = BVar3;
        local_14 = local_14 + 1;
        BVar3 = (*local_2c)(local_28,*local_18);
        pLVar1->palPalEntry[0].peBlue = BVar3;
        local_18 = local_18 + 1;
        uVar5 = uVar5 - 1;
        pLVar1 = (LOGPALETTE *)pLVar1->palPalEntry;
      } while (uVar5 != 0);
    }
  }
  else if ((byte)(param_6 - 4) < 2) {
    local_1c = (undefined2 *)*param_2;
    if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_34 = FUN_004ba238;
      }
      else {
        local_34 = FUN_004ba290;
      }
    }
    else if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
      local_34 = FUN_004ba24c;
    }
    else {
      local_34 = FUN_004ba26c;
    }
    if (param_4 == '\0') {
      uVar5 = (uint)local_438[0].palNumEntries;
      local_30 = param_1;
      if (-1 < (int)(uVar5 - 1)) {
        pBVar7 = &local_438[0].palPalEntry[0].peBlue;
        do {
          BVar3 = (*local_34)(local_30,*local_1c);
          *pBVar7 = BVar3;
          local_1c = local_1c + 1;
          BVar3 = (*local_34)(local_30,CONCAT22(extraout_var_05,*local_1c));
          pBVar7[-1] = BVar3;
          local_1c = local_1c + 1;
          BVar3 = (*local_34)(local_30,CONCAT22(extraout_var_06,*local_1c));
          ((PALETTEENTRY *)(pBVar7 + -2))->peRed = BVar3;
          puVar2 = local_1c + 1;
          if (param_6 == 5) {
            puVar2 = local_1c + 2;
          }
          local_1c = puVar2;
          pBVar7 = pBVar7 + 4;
          uVar5 = uVar5 - 1;
        } while (uVar5 != 0);
      }
    }
    else {
      uVar5 = (uint)local_438[0].palNumEntries;
      local_30 = param_1;
      if (-1 < (int)(uVar5 - 1)) {
        pLVar1 = local_438;
        do {
          BVar3 = (*local_34)(local_30,*local_1c);
          pLVar1->palPalEntry[0].peRed = BVar3;
          local_1c = local_1c + 1;
          BVar3 = (*local_34)(local_30,CONCAT22(extraout_var_03,*local_1c));
          pLVar1->palPalEntry[0].peGreen = BVar3;
          local_1c = local_1c + 1;
          BVar3 = (*local_34)(local_30,CONCAT22(extraout_var_04,*local_1c));
          pLVar1->palPalEntry[0].peBlue = BVar3;
          puVar2 = local_1c + 1;
          if (param_6 == 5) {
            puVar2 = local_1c + 2;
          }
          local_1c = puVar2;
          uVar5 = uVar5 - 1;
          pLVar1 = (LOGPALETTE *)pLVar1->palPalEntry;
        } while (uVar5 != 0);
      }
    }
  }
  else if ((byte)(param_6 - 6) < 2) {
    local_1c = (undefined2 *)*param_2;
    local_20 = (undefined2 *)param_2[1];
    local_24 = (undefined2 *)param_2[2];
    if ((*(byte *)(param_1 + 0x141) & 2) == 0) {
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_34 = FUN_004ba238;
      }
      else {
        local_34 = FUN_004ba290;
      }
    }
    else if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
      local_34 = FUN_004ba24c;
    }
    else {
      local_34 = FUN_004ba26c;
    }
    uVar5 = (uint)local_438[0].palNumEntries;
    local_30 = param_1;
    if (-1 < (int)(uVar5 - 1)) {
      pLVar1 = local_438;
      do {
        BVar3 = (*local_34)(local_30,*local_1c);
        pLVar1->palPalEntry[0].peRed = BVar3;
        local_1c = local_1c + 1;
        BVar3 = (*local_34)(local_30,CONCAT22(extraout_var_07,*local_20));
        pLVar1->palPalEntry[0].peGreen = BVar3;
        local_20 = local_20 + 1;
        BVar3 = (*local_34)(local_30,CONCAT22(extraout_var_08,*local_24));
        pLVar1->palPalEntry[0].peBlue = BVar3;
        local_24 = local_24 + 1;
        uVar5 = uVar5 - 1;
        pLVar1 = (LOGPALETTE *)pLVar1->palPalEntry;
      } while (uVar5 != 0);
    }
  }
  local_8 = (1 << (*(byte *)(param_1 + 5) & 0x1f)) - 1;
  local_c = (1 << (*(byte *)(param_1 + 6) & 0x1f)) - 1;
  if ((*(byte *)(param_1 + 6) < 9) && (local_8 != local_c)) {
    local_8 = (1 << (*(byte *)(param_1 + 5) & 0x1f)) - 1;
    iVar4 = 1 << (*(byte *)(param_1 + 6) & 0x1f);
    uVar5 = iVar4 - 1;
    local_c = uVar5;
    if ((int)local_8 < (int)uVar5) {
      if (-1 < (int)uVar5) {
        puVar9 = &local_438[0].palPalEntry[iVar4 + 0xffffffff].peRed;
        do {
          uVar6 = FUN_004b934c(uVar5,local_8 & 0xffff,local_c & 0xffff);
          *puVar9 = local_438[0].palPalEntry[uVar6 & 0xffff].peRed;
          uVar6 = FUN_004b934c(uVar5,CONCAT22(extraout_var_09,(undefined2)local_8),
                               CONCAT22(extraout_var,(short)local_c));
          puVar9[1] = *(undefined1 *)((int)(local_438[0].palPalEntry + (uVar6 & 0xffff)) + 1);
          uVar6 = FUN_004b934c(uVar5,CONCAT22(extraout_var_10,(undefined2)local_8),
                               CONCAT22(extraout_var_00,(short)local_c));
          puVar9[2] = *(undefined1 *)((int)(local_438[0].palPalEntry + (uVar6 & 0xffff)) + 2);
          uVar5 = uVar5 - 1;
          puVar9 = puVar9 + -4;
        } while (uVar5 != 0xffffffff);
      }
    }
    else if (-1 < (int)uVar5) {
      iVar8 = 0;
      pLVar1 = local_438;
      do {
        uVar5 = FUN_004b934c(iVar8,local_8 & 0xffff,local_c & 0xffff);
        pLVar1->palPalEntry[0].peRed = local_438[0].palPalEntry[uVar5 & 0xffff].peRed;
        uVar5 = FUN_004b934c(iVar8,CONCAT22(extraout_var_11,(undefined2)local_8),
                             CONCAT22(extraout_var_01,(short)local_c));
        pLVar1->palPalEntry[0].peGreen =
             *(BYTE *)((int)(local_438[0].palPalEntry + (uVar5 & 0xffff)) + 1);
        uVar5 = FUN_004b934c(iVar8,CONCAT22(extraout_var_12,(undefined2)local_8),
                             CONCAT22(extraout_var_02,(short)local_c));
        pLVar1->palPalEntry[0].peBlue =
             *(BYTE *)((int)(local_438[0].palPalEntry + (uVar5 & 0xffff)) + 2);
        iVar8 = iVar8 + 1;
        iVar4 = iVar4 + -1;
        pLVar1 = (LOGPALETTE *)pLVar1->palPalEntry;
      } while (iVar4 != 0);
    }
    local_438[0].palNumEntries = (short)local_c + 1;
  }
  CreatePalette(local_438);
  return;
}

