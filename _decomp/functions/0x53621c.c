// rea decompile_all
// name: FUN_0053621c
// address: 0x53621c
// body: available
// range: 0x53621c-0x5366da inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0053621c(int param_1,int param_2,char param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  if (param_2 == *(int *)(param_1 + 0x34)) {
    return param_1;
  }
  if (*(char *)(param_1 + 0x68) == '\0') {
    return param_1;
  }
  if (DAT_0078cc2c != 0) {
    FUN_0053a1bc(param_1,DAT_0078cc2c,&DAT_0078cc30,DAT_005366dc);
    DAT_0078cc2c = 0;
  }
  iVar2 = DAT_0078cc2c;
  if (*(int *)(param_1 + 0xa8) != 0) {
    iVar2 = FUN_00414340(param_1 + 0xa8);
  }
  if ((param_2 == *(int *)(param_1 + 0x34)) ||
     (((*(int *)(param_1 + 0x34) == -1 && (param_2 == 0)) || (*(int *)(param_1 + 0x34) < 1))))
  goto LAB_00536492;
  if (((*(int *)PTR_DAT_007866b4 != 0) && (*(int *)(*(int *)PTR_DAT_007866b4 + 0xc0) != 0)) &&
     (*(char *)(*(int *)(*(int *)PTR_DAT_007866b4 + 0xc0) + 0x40) != '\0')) {
    iVar2 = *(int *)(*(int *)PTR_DAT_007866b4 + 0xc0);
    (**(code **)(iVar2 + 0x38))(*(undefined4 *)(iVar2 + 0x3c),iVar2);
  }
  iVar2 = *(int *)(param_1 + 0x34);
  if (iVar2 < 0x16) {
    if (iVar2 == 0x15) {
      iVar2 = 0;
      *(undefined4 *)(param_1 + 0x170) = 0;
    }
    else if (iVar2 == 8) {
      iVar2 = 0;
      *(undefined4 *)(param_1 + 0xf8) = 0;
    }
    else if (iVar2 == 9) {
      iVar2 = 0;
      *(undefined4 *)(param_1 + 0x120) = 0;
    }
    else {
      if (iVar2 != 0x14) goto LAB_00536361;
      iVar2 = 0;
      *(undefined4 *)(param_1 + 0x148) = 0;
    }
  }
  else if (iVar2 == 0x65) {
    iVar2 = 0;
    *(undefined4 *)(param_1 + 0x1e8) = 0;
  }
  else if (iVar2 == 0x66) {
    iVar2 = 0;
    *(undefined4 *)(param_1 + 0x1c0) = 0;
  }
  else if (iVar2 == 0x67) {
    iVar2 = 0;
    *(undefined4 *)(param_1 + 0x198) = 0;
  }
  else {
LAB_00536361:
    iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
    cVar1 = FUN_0055a91c(iVar2,1000,iVar3 + 999);
    if (cVar1 == '\0') {
      iVar2 = FUN_0055a91c(*(undefined4 *)(param_1 + 0x34),2000,0x8cf);
      if ((((char)iVar2 != '\0') && (*(int *)(param_1 + 0xc4) != 0)) &&
         (iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38)),
         *(int *)(param_1 + 0x34) + -2000 < iVar2)) {
        iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_1 + 0x34) + -2000);
        if (*(short *)(iVar2 + 0x4a) != 0) {
          iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          (**(code **)(iVar2 + 0x48))(*(undefined4 *)(iVar2 + 0x4c),uVar4);
        }
        uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_1 + 0x34) + -2000);
        FUN_0052d1c8(uVar4,0);
        FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                     *(int *)(param_1 + 0x34) + -2000);
        iVar2 = FUN_0052be74();
      }
    }
    else {
      iVar2 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
      *(undefined4 *)(iVar2 + 0x38) = 0;
      FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
      iVar2 = FUN_0053620c();
    }
  }
  if (param_3 != '\0') {
    iVar2 = FUN_00532d40(param_1,*(undefined4 *)(param_1 + 0x34));
  }
LAB_00536492:
  *(int *)(param_1 + 0x34) = param_2;
  if (((char)PTR_LAB_00408cff_1_0077aed0 == '\0') && (0 < *(int *)(param_1 + 0x34))) {
    iVar3 = *(int *)(param_1 + 0x34);
    if (iVar3 < 0x66) {
      if (iVar3 == 0x65) {
        *(undefined4 *)(param_1 + 0x1e8) = 1;
        iVar2 = 0x65;
      }
      else if (iVar3 == 8) {
        *(undefined4 *)(param_1 + 0xf8) = 1;
        iVar2 = 0;
      }
      else if (iVar3 == 9) {
        *(undefined4 *)(param_1 + 0x120) = 1;
        iVar2 = 0;
      }
      else if (iVar3 == 0x14) {
        *(undefined4 *)(param_1 + 0x148) = 1;
        iVar2 = 0;
      }
      else {
        iVar2 = iVar3 + -0x15;
        if (iVar2 == 0) {
          *(undefined4 *)(param_1 + 0x170) = 1;
        }
      }
    }
    else if (iVar3 == 0x66) {
      *(undefined4 *)(param_1 + 0x1c0) = 1;
      iVar2 = 0;
    }
    else if (iVar3 == 0x67) {
      *(undefined4 *)(param_1 + 0x198) = 1;
      iVar2 = 0;
    }
    else if (iVar3 - 1000U < 0x100) {
      iVar2 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),iVar3 + -1000);
      *(undefined4 *)(iVar2 + 0x38) = 1;
      FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
      iVar2 = FUN_005361cc();
    }
    else {
      iVar2 = iVar3 + -0x8d0;
      if (((iVar3 - 2000U < 0x100) && (*(int *)(param_1 + 0xc4) != 0)) &&
         (iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38)),
         iVar3 + -2000 < iVar2)) {
        iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_1 + 0x34) + -2000);
        if (*(short *)(iVar2 + 0x52) != 0) {
          iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          (**(code **)(iVar2 + 0x50))(*(undefined4 *)(iVar2 + 0x54),uVar4);
        }
        uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_1 + 0x34) + -2000);
        FUN_0052d1c8(uVar4,1);
        uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_1 + 0x34) + -2000);
        iVar2 = FUN_00540ae0(param_1,uVar4);
      }
    }
    if (param_3 != '\0') {
      FUN_00532d40(param_1,*(undefined4 *)(param_1 + 0x34));
      iVar2 = *(int *)(param_1 + 0x34) + -0x8d0;
      if ((*(int *)(param_1 + 0x34) - 2000U < 0x100) && (*(int *)(param_1 + 0xc4) != 0)) {
        FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                     *(int *)(param_1 + 0x34) + -2000);
        iVar3 = FUN_0052ceb0();
        iVar2 = 0;
        if (iVar3 != 1) {
          uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          FUN_0052d1c8(uVar4,0);
          FUN_005319fc(param_1);
          uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          iVar2 = FUN_0052d1c8(uVar4,1);
        }
      }
    }
  }
  return iVar2;
}

