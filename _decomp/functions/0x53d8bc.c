// rea decompile_all
// name: FUN_0053d8bc
// address: 0x53d8bc
// body: available
// range: 0x53d8bc-0x53ded9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053d8bc(int *param_1)

{
  undefined4 uVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  HWND pHVar9;
  BOOL BVar10;
  undefined4 uVar11;
  int *piVar12;
  int *piVar13;
  byte bVar14;
  int aiStackY_17f4 [1516];
  int local_34;
  int local_30;
  int local_2c;
  int local_24;
  undefined4 local_20;
  int local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  int *local_8;
  
  bVar14 = 0;
  piVar12 = aiStackY_17f4 + 0x5fc;
  local_8 = param_1;
  iVar3 = FUN_0056d940(param_1[0x30]);
  iVar3 = *(int *)(iVar3 + 0x7888);
  if (local_8[0xa0] == 0) {
    uVar4 = FUN_00532494(local_8,1);
    iVar8 = (int)uVar4 >> 1;
    if (iVar8 < 0) {
      iVar8 = iVar8 + (uint)((uVar4 & 1) != 0);
    }
    local_8[0x8a] = iVar8;
    pHVar9 = (HWND)FUN_00460b1c(local_8[0x99]);
    BVar10 = IsZoomed(pHVar9);
    if (BVar10 == 0) {
      local_14 = 0;
    }
    else {
      local_14 = GetSystemMetrics(0x20);
      local_14 = local_14 + -1;
    }
    uVar11 = FUN_00460b1c(local_8[0x99]);
    iVar8 = FUN_00530854(uVar11,local_8[0xa0],1);
    iVar5 = FUN_00532494(local_8,1);
    FUN_0053d1fc(local_8,&local_34);
    local_8[0x32] = iVar8 + iVar5 + local_30;
    uVar11 = FUN_00460b1c(local_8[0x99]);
    uVar4 = FUN_00530800(uVar11,0,1);
    iVar8 = (int)uVar4 >> 1;
    if (iVar8 < 0) {
      iVar8 = iVar8 + (uint)((uVar4 & 1) != 0);
    }
    local_8[0x8a] = local_8[0x8a] + iVar8;
  }
  else {
    local_14 = (**(code **)(*local_8 + 0x30))();
    FUN_0053d1fc(local_8,&local_34);
    iVar8 = local_30;
    uVar4 = FUN_0053f2ac(local_8);
    iVar5 = (int)uVar4 >> 1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
    }
    iVar6 = FUN_00532494(local_8,1);
    iVar7 = FUN_0053f2ac(local_8);
    local_8[0x8a] = (iVar8 + iVar5 + iVar6) - iVar7;
    iVar8 = FUN_00532494(local_8,1);
    FUN_0053d1fc(local_8,&local_34);
    local_8[0x32] = iVar8 + local_30;
    if ((*(char *)(local_8[0x99] + 0x22b) == '\x02') &&
       (*(int *)(iVar3 + 0x34) != *(int *)(iVar3 + 0x38))) {
      uVar4 = *(int *)(iVar3 + 0x34) - *(int *)(iVar3 + 0x38);
      iVar8 = (int)uVar4 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((uVar4 & 1) != 0);
      }
      FUN_00407c24((int)local_8 + 0x86,0,iVar8 + -2);
    }
    else {
      local_8[0x8a] = local_8[0x8a] + *(int *)(iVar3 + 0x40);
    }
  }
  pHVar9 = (HWND)FUN_00460b1c(local_8[0x99]);
  BVar10 = IsZoomed(pHVar9);
  if (BVar10 != 0) {
    local_8[0x8a] = local_8[0x8a] + 2;
  }
  uVar11 = FUN_00460b1c(local_8[0x99]);
  iVar5 = FUN_00530800(uVar11,local_8[0xa0],1);
  iVar8 = *(int *)(iVar3 + 0x68);
  FUN_0053d1fc(local_8,&local_34);
  *(int *)((int)local_8 + 0x86) = iVar5 + iVar8 + local_34;
  cVar2 = FUN_0053a6d4(local_8);
  if (cVar2 == '\0') {
    *(undefined4 *)((int)local_8 + 0x8e) = *(undefined4 *)((int)local_8 + 0x86);
  }
  else {
    iVar8 = FUN_00531c74(local_8);
    *(int *)((int)local_8 + 0x8e) = iVar8 + *(int *)((int)local_8 + 0x86);
    uVar4 = FUN_00531ca0(local_8);
    iVar8 = (int)uVar4 >> 1;
    if (iVar8 < 0) {
      iVar8 = iVar8 + (uint)((uVar4 & 1) != 0);
    }
    *(int *)((int)local_8 + 0x8a) = local_8[0x8a] - iVar8;
    iVar8 = FUN_00531ca0(local_8);
    *(int *)((int)local_8 + 0x92) = iVar8 + *(int *)((int)local_8 + 0x8a);
  }
  local_1c = 1;
  iVar8 = FUN_0053afd0(local_8);
  iVar3 = *(int *)(iVar3 + 100);
  FUN_0053d1fc(local_8,&local_34);
  uVar11 = FUN_00460b1c(local_8[0x99]);
  local_24 = FUN_00530800(uVar11,local_8[0xa0],1);
  local_24 = ((iVar8 - iVar3) - local_2c) - local_24;
  local_10 = local_24;
  if (local_8[0x9b] != 0) {
    cVar2 = FUN_0053a434(local_8);
    if (cVar2 != '\0') {
      FUN_0053d7e4(local_8 + 0x52,&local_1c,0);
      iVar3 = *(int *)local_8[0x9b];
      cVar2 = (**(code **)(iVar3 + 0x48))((int *)local_8[0x9b],iVar3,piVar12);
      if (cVar2 == '\0') {
        local_8[0x4c] = local_8[0x4a];
      }
      else {
        iVar3 = FUN_0056d940(local_8[0x30]);
        uVar11 = *(undefined4 *)(iVar3 + 0x7a18);
        iVar3 = FUN_0056d940(local_8[0x30]);
        iVar3 = FUN_0055a910(CONCAT31((int3)((uint)local_8[0x99] >> 8),
                                      *(char *)(local_8[0x99] + 0x22b) != '\x02'),
                             *(undefined4 *)(iVar3 + 0x7a14),uVar11);
        local_8[0x49] = iVar3;
        FUN_0053d7e4(local_8 + 0x48,&local_1c,0);
      }
      cVar2 = (**(code **)(*(int *)local_8[0x9b] + 0x4c))();
      if (cVar2 == '\0') {
        local_8[0x42] = local_8[0x40];
      }
      else {
        if (*(char *)(local_8[0x99] + 0x22b) == '\x01') {
          pHVar9 = (HWND)FUN_00460b1c(local_8[0x99]);
          BVar10 = IsIconic(pHVar9);
          if ((BVar10 == 0) || (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == local_8[0x99]))
          goto LAB_0053dc41;
          uVar11 = CONCAT31((int3)((uint)*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) >> 8),1);
        }
        else {
LAB_0053dc41:
          uVar11 = 0;
        }
        iVar3 = FUN_0056d940(local_8[0x30]);
        uVar1 = *(undefined4 *)(iVar3 + 0x7a1c);
        iVar3 = FUN_0056d940(local_8[0x30]);
        iVar3 = FUN_0055a910(uVar11,*(undefined4 *)(iVar3 + 0x7a18),uVar1);
        local_8[0x3f] = iVar3;
        FUN_0053d7e4(local_8 + 0x3e,&local_1c,0,aiStackY_17f4 + 0x5fc);
      }
      if ((*(byte *)(local_8[0x99] + 0x228) & 8) == 0) {
        local_8[0x60] = local_8[0x5e];
      }
      else {
        local_10 = local_10 + -6;
        FUN_0053d7e4(local_8 + 0x5c,&local_1c,0,aiStackY_17f4 + 0x5fc);
      }
      goto LAB_0053dcef;
    }
  }
  local_8[0x56] = local_8[0x54];
LAB_0053dcef:
  iVar3 = FUN_00429bc8(local_8[0x11]);
  if (0 < iVar3) {
    local_10 = local_10 + -6;
    iVar3 = local_8[0x17];
    local_20 = 0;
    iVar8 = FUN_00429bc8(local_8[0x11]);
    if (-1 < iVar8 + -1) {
      local_1c = 0;
      do {
        iVar5 = FUN_00547c0c(local_8[0x11],local_1c);
        if (*(char *)(iVar5 + 0x30) != '\0') {
          iVar5 = FUN_00547c0c(local_8[0x11],local_1c);
          *(int *)(iVar5 + 0x48) = local_10;
          iVar5 = FUN_00547c0c(local_8[0x11],local_1c);
          if (*(char *)(iVar5 + 0xc) == '\0') {
LAB_0053dd81:
            uVar11 = 0;
          }
          else {
            uVar11 = FUN_0056d940(local_8[0x30]);
            cVar2 = FUN_005606c0(uVar11,iVar3);
            if (cVar2 == '\0') goto LAB_0053dd81;
            uVar11 = 1;
          }
          uVar11 = FUN_0055a910(uVar11,iVar3,0xffffffff);
          iVar5 = FUN_00547c0c(local_8[0x11],local_1c);
          *(undefined4 *)(iVar5 + 0x3c) = uVar11;
          piVar12 = aiStackY_17f4 + 0x5fc;
          uVar11 = FUN_00547c0c(local_8[0x11],local_1c);
          iVar5 = FUN_00547c0c(local_8[0x11],local_1c);
          FUN_0053d7e4(iVar5 + 0x38,&local_20,uVar11);
          iVar5 = FUN_00547c0c(local_8[0x11],local_1c,piVar12);
          *(int *)(iVar5 + 0x5c) = local_1c + 1000;
        }
        local_1c = local_1c + 1;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
  }
  iVar3 = local_8[0x31];
  if (iVar3 != 0) {
    *(int *)(iVar3 + 0x80) = local_24;
    *(undefined4 *)(iVar3 + 0x70) = *(undefined4 *)((int)local_8 + 0x8e);
    if (*(int *)((int)local_8 + 0x8e) != *(int *)((int)local_8 + 0x86)) {
      iVar3 = FUN_00429bc8(*(undefined4 *)(iVar3 + 0x38));
      if (-1 < iVar3 + -1) {
        local_1c = 0;
        do {
          iVar8 = FUN_0052d4a8(*(undefined4 *)(local_8[0x31] + 0x38),local_1c);
          if (*(char *)(iVar8 + 0x1c) != '\0') {
            iVar8 = FUN_0052d4a8(*(undefined4 *)(local_8[0x31] + 0x38),local_1c);
            if (*(char *)(iVar8 + 0x31) == '\0') {
              *(int *)(local_8[0x31] + 0x70) = *(int *)(local_8[0x31] + 0x70) + 6;
              break;
            }
          }
          local_1c = local_1c + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    uVar11 = (**(code **)(*local_8 + 0x30))();
    iVar3 = local_8[0x31];
    *(undefined4 *)(iVar3 + 0x74) = uVar11;
    *(int *)(iVar3 + 0x7c) = local_8[0x32];
    *(int *)(iVar3 + 0x78) = local_10;
    *(int *)(iVar3 + 0x6c) = local_8[0x8a];
    *(int *)(iVar3 + 0x78) = *(int *)(iVar3 + 0x78) + -6;
    piVar12 = (int *)(local_8[0x31] + 0x74 + (uint)bVar14 * -8);
    local_18 = *(undefined4 *)(local_8[0x31] + 0x70);
    piVar13 = piVar12 + (uint)bVar14 * -2 + 1;
    aiStackY_17f4[(uint)bVar14 * -2 + 0x5f8] = *piVar12;
    aiStackY_17f4[(uint)bVar14 * -2 + (uint)bVar14 * -2 + 0x5f9] = *piVar13;
    (aiStackY_17f4 + (uint)bVar14 * -2 + (uint)bVar14 * -2 + 0x5f9)[(uint)bVar14 * -2 + 1] =
         piVar13[(uint)bVar14 * -2 + 1];
    FUN_0052c5d0(local_8[0x31]);
  }
  return;
}

