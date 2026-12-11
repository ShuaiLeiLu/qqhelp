// rea decompile_all
// name: FUN_00475154
// address: 0x475154
// body: available
// range: 0x475154-0x475202 inclusive
// range: 0x4752b2-0x475363 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined * FUN_00475154(int param_1,int param_2,undefined4 param_3)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined3 uVar6;
  uint uVar7;
  byte bVar8;
  
  FUN_004726f8(param_1,param_2,param_3,param_3);
  puVar3 = (undefined *)FUN_00477b54(param_1,param_2);
  if ((*(int *)(param_1 + 0x30) == 0) && (*(int *)(param_1 + 400) == 0)) {
    puVar3 = *(undefined **)(DAT_0078af2c + 0x30);
    *(undefined **)(param_2 + 0x1c) = puVar3;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xbffcffff;
  }
  *(undefined4 *)(param_2 + 0x24) = 8;
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) || (*(int *)(param_1 + 0x30) != 0)) {
    if ((byte)(*(char *)(param_1 + 0x230) - 1U) < 2) {
      *(undefined4 *)(param_2 + 0xc) = 0x80000000;
      *(undefined4 *)(param_2 + 0x10) = 0x80000000;
    }
    bVar1 = *(byte *)(param_1 + 0x228);
    uVar7 = (uint)bVar1;
    bVar8 = *(byte *)(param_1 + 0x229);
    uVar4 = (uint)bVar8;
    if ((*(char *)(param_1 + 0x22f) == '\x01') && ((bVar8 == 0 || (bVar8 == 3)))) {
      uVar4 = 2;
    }
    bVar8 = (byte)uVar4;
    switch(uVar4) {
    case 0:
      if ((*(int *)(param_1 + 0x30) == 0) && (*(int *)(param_1 + 400) == 0)) {
        *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x80000000;
      }
      uVar7 = (uint)bRam00475364;
      break;
    case 1:
    case 4:
      *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0xc00000;
      break;
    case 2:
    case 5:
      *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0xc40000;
      if ((*(char *)(param_1 + 0x230) == '\x01') ||
         (uVar4 = 0, *(char *)(param_1 + 0x230) == '\x03')) {
        uVar4 = 0;
        *(undefined4 *)(param_2 + 0x14) = 0x80000000;
        *(undefined4 *)(param_2 + 0x18) = 0x80000000;
      }
      break;
    case 3:
      *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x80c00000;
      *(undefined4 *)(param_2 + 8) = 0x101;
      FUN_0045d908(param_1,param_2 + 8);
      puVar3 = PTR_DAT_00786cf4;
      if (*PTR_DAT_00786cf4 == '\0') {
        puVar3 = (undefined *)(*(uint *)(param_2 + 4) | 0x400080);
        *(undefined **)(param_2 + 4) = puVar3;
      }
      uVar4 = CONCAT31((int3)((uint)puVar3 >> 8),bRam00475368 & bVar1);
      *(undefined4 *)(param_2 + 0x24) = 0x2808;
      uVar7 = uVar4;
    }
    uVar4 = uVar4 & 0xffffff00;
    if ((byte)(bVar8 - 4) < 2) {
      *(undefined4 *)(param_2 + 8) = 0x80;
      uVar5 = FUN_0045d908(param_1,param_2 + 8);
      uVar4 = CONCAT31((int3)((uint)uVar5 >> 8),DAT_0047536c & (byte)uVar7);
      uVar7 = uVar4;
    }
    uVar6 = (undefined3)(uVar4 >> 8);
    puVar3 = (undefined *)CONCAT31(uVar6,bVar8 - 3);
    if (bVar8 < 3) {
      if ((*(char *)(param_1 + 0x22f) != '\x01') || ((uVar7 & 1) != 0)) {
        if ((uVar7 & 2) != 0) {
          *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x20000;
        }
        if ((uVar7 & 4) != 0) {
          *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x10000;
        }
      }
      cVar2 = *(char *)(param_1 + 0x22b);
      puVar3 = (undefined *)CONCAT31(uVar6,cVar2);
      if (cVar2 == '\x01') {
        *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x20000000;
      }
      else if (cVar2 == '\x02') {
        *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x1000000;
      }
    }
    else {
      *(undefined1 *)(param_1 + 0x22b) = 0;
    }
    if ((uVar7 & 1) != 0) {
      *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0x80000;
    }
    if ((uVar7 & 8) != 0) {
      *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x400;
    }
    if ((*(byte *)(param_1 + 0x1d) & 2) != 0) {
      *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff3fffff;
    }
    if (*(char *)(param_1 + 0x22f) == '\x01') {
      puVar3 = &DAT_00408588;
      *(undefined **)(param_2 + 0x28) = &DAT_00408588;
    }
  }
  else {
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) | 0xcf0000;
  }
  return puVar3;
}

