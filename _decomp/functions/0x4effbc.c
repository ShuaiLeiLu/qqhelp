// rea decompile_all
// name: FUN_004effbc
// address: 0x4effbc
// body: available
// range: 0x4effbc-0x4f0387 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004effbc(int param_1,undefined4 param_2,int *param_3,undefined1 *param_4,byte *param_5,
                 char param_6,ushort param_7)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int cy;
  int iVar4;
  undefined4 uVar5;
  HDC hdcSrc;
  HDC hdc;
  undefined1 *puVar6;
  int x;
  int x1;
  int y1;
  DWORD rop;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 local_88 [8];
  undefined4 local_80 [4];
  undefined1 local_70 [4];
  undefined4 local_6c;
  undefined1 local_60 [16];
  undefined1 local_50 [4];
  int local_4c;
  int local_48;
  int local_2c;
  undefined1 local_28 [8];
  int local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puVar7 = local_28 + 0x24;
  puVar6 = local_28 + 0x24;
  local_c = param_1;
  local_8 = param_3;
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x6c),0);
  if (cVar1 == '\0') {
    *param_4 = 1;
  }
  else {
    *param_4 = 0;
    if (param_6 == '\0') {
      if ((*(char *)(*(int *)(local_c + 0x78) + 0x229) == '\0') &&
         ((*(byte *)(*(int *)(local_c + 0x78) + 0x1c) & 0x10) == 0)) {
        iVar2 = FUN_0049afa8(local_8);
        if (iVar2 == *(int *)(local_c + 0x80)) {
          param_7 = DAT_004f0388 | param_7;
        }
      }
      *param_5 = *param_5 | DAT_004f038c;
      uVar3 = FUN_0049afa8(local_8);
      FUN_004ef6bc(local_c,uVar3,local_60);
      iVar2 = FUN_0055aa54(local_60,1);
      cy = FUN_0055aa68(local_60,1);
      local_14 = FUN_00515d88(iVar2,cy);
      if ((iVar2 != 0) && (cy != 0)) {
        iVar4 = FUN_0043b8dc(local_14);
        (**(code **)(**(int **)(iVar4 + 0xc) + 8))
                  (*(int **)(iVar4 + 0xc),*(undefined4 *)(*(int *)(local_c + 0x78) + 0x68));
        if (((*(char *)((int)local_8 + 0x171) == '\0') && ((char)local_8[0x5c] == '\0')) &&
           ((DAT_004f0390 == param_7 || (DAT_004f0394 == param_7)))) {
          local_10 = 0;
        }
        else if (((param_7 & 1) == 0) &&
                ((((param_7 & 8) == 0 && (*(char *)((int)local_8 + 0x171) == '\0')) &&
                 ((char)local_8[0x5c] == '\0')))) {
          local_10 = 1;
        }
        else {
          local_10 = 2;
        }
        uVar3 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
        local_18 = FUN_00566eac(uVar3,s_TOOLBUTTON_004f03a0);
        iVar4 = *(int *)(local_c + 0x78);
        FUN_0055af0c(*(undefined4 *)(*(int *)(local_c + 0x6c) + 0x4c),
                     (uint)((*(byte *)(iVar4 + 0x208) & 1) != 0) *
                     ((uint)(*(char *)(iVar4 + 0x209) != '\0') +
                     (uint)(*(char *)(iVar4 + 0x20a) != '\0')) + *(int *)(iVar4 + 0x16c) * 2,
                     (uint)((*(byte *)(*(int *)(local_c + 0x78) + 0x208) & 2) != 0) *
                     ((uint)(*(char *)(*(int *)(local_c + 0x78) + 0x209) != '\0') +
                     (uint)(*(char *)(*(int *)(local_c + 0x78) + 0x20a) != '\0')) +
                     *(int *)(*(int *)(local_c + 0x78) + 0x16c) * 2,local_50);
        FUN_00407b64(0,0,iVar2,local_28,local_8[0x13]);
        (**(code **)(**(int **)(local_c + 0x78) + 0x44))(*(int **)(local_c + 0x78),local_70);
        (**(code **)(**(int **)(local_c + 0x78) + 0x44))(*(int **)(local_c + 0x78),local_80);
        FUN_00407c24(local_28,local_80[0],local_6c);
        FUN_00407b80(local_8[0x10],local_8[0x11],local_88,local_28,local_10);
        puVar8 = local_88;
        uVar3 = local_14;
        uVar5 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
        FUN_0050d55c(local_18,s_TOOLBUTTON_004f03a0,local_50,0xff00ff,0xffffffff,0xffffffff,uVar5,
                     uVar3,puVar8);
        local_20 = FUN_004ef8a4();
        local_20 = iVar2 - local_20;
        local_4c = local_4c + local_8[0x10];
        local_48 = local_48 + local_8[0x11];
        uVar3 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c),local_20,puVar7,s_BORDERSMASK_004f03b4)
        ;
        local_2c = FUN_00566f04(uVar3,local_18,s_TOOLBUTTON_004f03a0);
        if (-1 < local_2c) {
          iVar4 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
          FUN_00523da0(local_14,local_28,local_50,1,local_10,
                       *(int *)(iVar4 + 0x788c) + local_2c * 0x38);
        }
        FUN_004efb48();
        FUN_004efc10();
        if (*(char *)((int)local_8 + 0x17d) == '\x02') {
          puVar6 = local_28 + 0x24;
          FUN_004efc84();
        }
        cVar1 = (**(code **)(*local_8 + 0x50))(local_8,*local_8,puVar6);
        if ((cVar1 == '\0') || ((char)local_8[0x5c] != '\0')) {
          puVar6 = local_50;
          FUN_00407b80(0,0,local_88,puVar6);
          FUN_00523ca8(local_14,DAT_004f03c0,*(undefined4 *)(*(int *)(local_c + 0x78) + 0x30),
                       local_88,puVar6);
        }
        rop = 0xcc0020;
        y1 = 0;
        x1 = 0;
        FUN_0043b8dc(local_14);
        hdcSrc = (HDC)FUN_00436ed0();
        iVar4 = local_8[0x11];
        x = local_8[0x10];
        hdc = (HDC)FUN_00436ed0(*(undefined4 *)(*(int *)(local_c + 0x78) + 0x220));
        BitBlt(hdc,x,iVar4,iVar2,cy,hdcSrc,x1,y1,rop);
        FUN_00414340(&local_14);
      }
    }
    else {
      *param_4 = 0;
    }
  }
  return;
}

