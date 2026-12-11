// rea decompile_all
// name: FUN_0050bae0
// address: 0x50bae0
// body: available
// range: 0x50bae0-0x50bef1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050bae0(int *param_1,char param_2,byte param_3,char param_4,int param_5,
                 undefined4 *param_6,undefined4 param_7)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int y1;
  int x1;
  HDC pHVar4;
  int cy;
  HDC hdc;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  byte bVar9;
  int aiStackY_17fd [1510];
  LONG x;
  LONG y;
  tagRECT *ptVar10;
  UINT UVar11;
  DWORD rop;
  undefined1 *puVar12;
  undefined1 local_34 [19];
  tagRECT local_21;
  char local_11;
  uint local_10;
  byte local_a;
  char local_9;
  int *local_8;
  
  bVar9 = 0;
  local_11 = '\0';
  local_a = param_3;
  local_9 = param_2;
  local_8 = param_1;
  if (param_2 == '\0') {
    cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a54));
    if (cVar1 != '\0') {
      local_11 = '\x01';
    }
  }
  else if (param_2 == '\x01') {
    cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a50));
    if (cVar1 != '\0') {
      local_11 = '\x01';
    }
  }
  else if ((param_2 == '\x02') &&
          (cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a58)), cVar1 != '\0')) {
    local_11 = '\x01';
  }
  piVar8 = local_8 + (uint)bVar9 * -2 + 1;
  local_21.left = *local_8;
  *(int *)(local_34 + (uint)bVar9 * -8 + 0x17) = *piVar8;
  *(int *)(local_34 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 0x1b) = piVar8[(uint)bVar9 * -2 + 1];
  *(int *)((int)(local_34 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 0x1b) + ((uint)bVar9 * -2 + 1) * 4
          ) = (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  local_10 = 0;
  iVar2 = FUN_0050b948(param_5,param_4);
  iVar3 = FUN_0050b9e0(param_5,param_4);
  if (local_11 == '\0') {
    FUN_00407c24(&local_21,-local_21.left,-local_21.top);
    if (*(char *)(param_6 + 8) == '\0') {
      iVar7 = FUN_0055aa68(local_8,0);
      FUN_00407b64(local_21.left,local_21.top,local_21.left + iVar2 + 2,local_34,
                   iVar7 + local_21.top);
      puVar12 = local_34;
      FUN_0043b8dc(param_7);
      uVar5 = FUN_00436ed0();
      FUN_00510860(uVar5,puVar12,param_6[3]);
    }
    else {
      rop = 0xcc0020;
      y1 = param_6[2] + local_8[1] + 1;
      x1 = param_6[1] + *local_8 + 1;
      FUN_0043b8dc(*param_6);
      pHVar4 = (HDC)FUN_00436ed0();
      cy = FUN_0055aa68(local_8,0);
      iVar7 = iVar2 + 2;
      x = local_21.left;
      y = local_21.top;
      FUN_0043b8dc(param_7);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,iVar7,cy,pHVar4,x1,y1,rop);
    }
    if (local_9 == '\0') {
      local_10 = 0;
    }
    else if (local_9 == '\x01') {
      local_10 = 0x400;
    }
    else {
      local_10 = 0x408;
    }
    if (local_a == 0) {
      local_10 = local_10 | 0x100;
    }
  }
  uVar6 = (local_21.right - local_21.left) - iVar2;
  iVar7 = (int)uVar6 >> 1;
  if (iVar7 < 0) {
    iVar7 = iVar7 + (uint)((uVar6 & 1) != 0);
  }
  local_21.left = local_21.left + iVar7;
  uVar6 = (local_21.bottom - local_21.top) - iVar3;
  iVar7 = (int)uVar6 >> 1;
  if (iVar7 < 0) {
    iVar7 = iVar7 + (uint)((uVar6 & 1) != 0);
  }
  local_21.top = local_21.top + iVar7;
  local_21.right = iVar2 + local_21.left;
  local_21.bottom = local_21.top + iVar3;
  if (local_11 == '\0') {
    UVar11 = 4;
    ptVar10 = &local_21;
    uVar6 = local_10;
    FUN_0043b8dc(param_7);
    pHVar4 = (HDC)FUN_00436ed0();
    DrawFrameControl(pHVar4,ptVar10,UVar11,uVar6);
  }
  else {
    iVar2 = FUN_0055aa68(local_8,0);
    iVar7 = iVar2 - iVar3 >> 1;
    if (iVar7 < 0) {
      iVar7 = iVar7 + (uint)((iVar2 - iVar3 & 1U) != 0);
    }
    FUN_00407c24(&local_21,0,iVar7 - local_21.top);
    if (param_4 == '\0') {
      if (local_9 == '\0') {
        cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a3c));
        if (cVar1 != '\0') {
          FUN_00525ecc(param_7,&local_21,0,param_6,
                       *(int *)(param_5 + 0x788c) + *(int *)(param_5 + 0x7a3c) * 0x38,
                       ((local_a ^ 1) & 0x7f) + 1);
        }
      }
      else if (local_9 == '\x01') {
        cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a38));
        if (cVar1 != '\0') {
          FUN_00525ecc(param_7,&local_21,0,param_6,
                       *(int *)(param_5 + 0x788c) + *(int *)(param_5 + 0x7a38) * 0x38,
                       ((local_a ^ 1) & 0x7f) + 1);
        }
      }
      else if ((local_9 == '\x02') &&
              (cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a40)), cVar1 != '\0')) {
        FUN_00525ecc(param_7,&local_21,0,param_6,
                     *(int *)(param_5 + 0x788c) + *(int *)(param_5 + 0x7a40) * 0x38,
                     ((local_a ^ 1) & 0x7f) + 1);
      }
    }
    else if (local_9 == '\0') {
      cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a54));
      if (cVar1 != '\0') {
        FUN_00525ecc(param_7,&local_21,0,param_6,
                     *(int *)(param_5 + 0x788c) + *(int *)(param_5 + 0x7a54) * 0x38,
                     ((local_a ^ 1) & 0x7f) + 1);
      }
    }
    else if (local_9 == '\x01') {
      cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a50));
      if (cVar1 != '\0') {
        FUN_00525ecc(param_7,&local_21,0,param_6,
                     *(int *)(param_5 + 0x788c) + *(int *)(param_5 + 0x7a50) * 0x38,
                     ((local_a ^ 1) & 0x7f) + 1);
      }
    }
    else if ((local_9 == '\x02') &&
            (cVar1 = FUN_005606c0(param_5,*(undefined4 *)(param_5 + 0x7a58)), cVar1 != '\0')) {
      FUN_00525ecc(param_7,&local_21,0,param_6,
                   *(int *)(param_5 + 0x788c) + *(int *)(param_5 + 0x7a58) * 0x38,
                   ((local_a ^ 1) & 0x7f) + 1);
    }
  }
  return;
}

