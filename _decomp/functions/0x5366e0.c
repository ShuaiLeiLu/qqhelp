// rea decompile_all
// name: FUN_005366e0
// address: 0x5366e0
// body: available
// range: 0x5366e0-0x536a65 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005366e0(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = *(int *)(param_1 + 0x34);
  if ((param_2 != iVar3) && (iVar3 != 0)) {
    if (iVar3 < 0x16) {
      if (iVar3 == 0x15) {
        *(undefined4 *)(param_1 + 0x170) = 0;
      }
      else if (iVar3 == 8) {
        *(undefined4 *)(param_1 + 0xf8) = 0;
      }
      else if (iVar3 == 9) {
        *(undefined4 *)(param_1 + 0x120) = 0;
      }
      else {
        if (iVar3 != 0x14) goto LAB_0053677a;
        *(undefined4 *)(param_1 + 0x148) = 0;
      }
    }
    else if (iVar3 == 0x65) {
      *(undefined4 *)(param_1 + 0x1e8) = 0;
    }
    else if (iVar3 == 0x66) {
      *(undefined4 *)(param_1 + 0x1c0) = 0;
    }
    else if (iVar3 == 0x67) {
      *(undefined4 *)(param_1 + 0x198) = 0;
    }
    else {
LAB_0053677a:
      iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
      cVar1 = FUN_0055a91c(iVar3,1000,iVar2 + 999);
      if (cVar1 == '\0') {
        cVar1 = FUN_0055a91c(*(undefined4 *)(param_1 + 0x34),2000,0x8cf);
        if ((cVar1 != '\0') && (*(int *)(param_1 + 0xc4) != 0)) {
          uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          FUN_0052d1c8(uVar4,0);
          FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                       *(int *)(param_1 + 0x34) + -2000);
          FUN_0052be74();
        }
      }
      else {
        iVar3 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
        *(undefined4 *)(iVar3 + 0x38) = 0;
        FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
        FUN_0053620c();
      }
    }
    FUN_00532d40(param_1,*(undefined4 *)(param_1 + 0x34));
  }
  *(int *)(param_1 + 0x34) = param_2;
  if (param_2 < 0x16) {
    if (param_2 == 0x15) {
      *(undefined4 *)(param_1 + 0x170) = 2;
      goto LAB_00536a51;
    }
    if (param_2 == 8) {
      *(undefined4 *)(param_1 + 0xf8) = 2;
      goto LAB_00536a51;
    }
    if (param_2 == 9) {
      cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x50))();
      if ((cVar1 == '\0') &&
         ((*(char *)(*(int *)(param_1 + 0x264) + 0x22b) != '\x02' ||
          (cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x58))(), cVar1 == '\0')))) {
        *(undefined4 *)(param_1 + 0x34) = 0;
        return;
      }
      *(undefined4 *)(param_1 + 0x120) = 2;
      goto LAB_00536a51;
    }
    if (param_2 == 0x14) {
      cVar1 = FUN_00546a30(*(undefined4 *)(param_1 + 0x26c));
      if (cVar1 == '\0') {
        *(undefined4 *)(param_1 + 0x34) = 0;
        return;
      }
      *(undefined4 *)(param_1 + 0x148) = 2;
      goto LAB_00536a51;
    }
  }
  else {
    if (param_2 == 0x65) {
      *(undefined4 *)(param_1 + 0x1e8) = 2;
      goto LAB_00536a51;
    }
    if (param_2 == 0x66) {
      cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x50))();
      if (cVar1 != '\0') {
        *(undefined4 *)(param_1 + 0x1c0) = 2;
      }
      goto LAB_00536a51;
    }
    if (param_2 == 0x67) {
      *(undefined4 *)(param_1 + 0x198) = 2;
      goto LAB_00536a51;
    }
  }
  iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
  cVar1 = FUN_0055a91c(param_2,1000,iVar3 + 999);
  if (cVar1 == '\0') {
    cVar1 = FUN_0055a91c(*(undefined4 *)(param_1 + 0x34),2000,0x8cf);
    if ((cVar1 != '\0') && (*(int *)(param_1 + 0xc4) != 0)) {
      uVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                           *(int *)(param_1 + 0x34) + -2000);
      FUN_0052d1c8(uVar4,2);
      FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),*(int *)(param_1 + 0x34) + -2000
                  );
      FUN_0052be74();
      iVar3 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                           *(int *)(param_1 + 0x34) + -2000);
      if (*(char *)(iVar3 + 0x30) == '\x02') {
        iVar3 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_1 + 0x34) + -2000);
        if (*(int *)(iVar3 + 0xd4) != 0) {
          iVar3 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_1 + 0x34) + -2000);
          FUN_00414340(iVar3 + 0xd4);
        }
        *(undefined4 *)(param_1 + 0x34) = 0xffffffff;
        return;
      }
    }
  }
  else {
    iVar3 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
    *(undefined4 *)(iVar3 + 0x38) = 2;
    FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x34) + -1000);
    FUN_0053620c();
  }
LAB_00536a51:
  PTR_LAB_00408cff_1_0077aed0._0_1_ = 1;
  FUN_00532d40(param_1,*(undefined4 *)(param_1 + 0x34));
  return;
}

