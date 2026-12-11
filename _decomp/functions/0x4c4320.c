// rea decompile_all
// name: FUN_004c4320
// address: 0x4c4320
// body: available
// range: 0x4c4320-0x4c4596 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004c4320(int param_1,int param_2)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined4 extraout_EDX;
  uint uVar4;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar5;
  undefined1 local_8 [4];
  
  uVar5 = 0;
  if ((param_2 == 0) || (*(char *)(param_2 + 1) != '/')) {
    cVar1 = FUN_004c4280(&DAT_004c45e0);
    if ((cVar1 == '\0') && (cVar1 = FUN_004c4280(&DAT_004c45ec), cVar1 == '\0')) {
      cVar1 = FUN_004c4280(&DAT_004c45a0);
      if (cVar1 != '\0') {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        bVar2 = FUN_00436020(*(undefined4 *)(iVar3 + 0xc));
        bVar2 = bVar2 | DAT_004c45a4;
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),bVar2);
        return 1;
      }
      cVar1 = FUN_004c4280(&DAT_004c45b0);
      if (cVar1 != '\0') {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        bVar2 = FUN_00436020(*(undefined4 *)(iVar3 + 0xc));
        bVar2 = bVar2 | DAT_004c45b4;
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),bVar2);
        return 1;
      }
      cVar1 = FUN_004c4280(&DAT_004c45c0);
      if (cVar1 != '\0') {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        bVar2 = FUN_00436020(*(undefined4 *)(iVar3 + 0xc));
        bVar2 = bVar2 | DAT_004c45c4;
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),bVar2);
        return 1;
      }
      cVar1 = FUN_004c4280(&DAT_004c4604);
      if (cVar1 == '\0') {
        cVar1 = FUN_004c4280(&DAT_004c45d0);
        if (cVar1 == '\0') {
          return 0;
        }
        FUN_004c58b8(param_1,param_2,local_8 + 4);
        return 1;
      }
      *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x24);
      if (*(int *)(param_1 + 0x44) == 0) {
        uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        uVar5 = FUN_00436d28(uVar5,&DAT_004c45f8);
        *(undefined4 *)(param_1 + 0x44) = uVar5;
      }
      FUN_004c5924(param_1);
      return 1;
    }
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x24);
    if (*(int *)(param_1 + 0x44) == 0) {
      uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
      uVar5 = FUN_00436d28(uVar5,&DAT_004c45f8);
      *(undefined4 *)(param_1 + 0x44) = uVar5;
    }
    FUN_004c5924(param_1);
    uVar5 = 1;
  }
  else {
    cVar1 = FUN_004c4304(&DAT_004c45a0);
    if (cVar1 == '\0') {
      cVar1 = FUN_004c4304(&DAT_004c45b0);
      if (cVar1 == '\0') {
        cVar1 = FUN_004c4304(&DAT_004c45c0);
        if (cVar1 == '\0') {
          cVar1 = FUN_004c4304(&DAT_004c45d0);
          if (cVar1 != '\0') {
            FUN_004c41b4(param_1);
            uVar5 = 1;
          }
        }
        else {
          iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
          bVar2 = FUN_00436020(*(undefined4 *)(iVar3 + 0xc));
          uVar4 = ~CONCAT31((int3)((uint)extraout_EDX_01 >> 8),DAT_004c45c4);
          iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
          FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),CONCAT31((int3)(uVar4 >> 8),(byte)uVar4 & bVar2)
                      );
          uVar5 = 1;
        }
      }
      else {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        bVar2 = FUN_00436020(*(undefined4 *)(iVar3 + 0xc));
        uVar4 = ~CONCAT31((int3)((uint)extraout_EDX_00 >> 8),DAT_004c45b4);
        iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),CONCAT31((int3)(uVar4 >> 8),(byte)uVar4 & bVar2));
        uVar5 = 1;
      }
    }
    else {
      iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
      bVar2 = FUN_00436020(*(undefined4 *)(iVar3 + 0xc));
      uVar4 = ~CONCAT31((int3)((uint)extraout_EDX >> 8),DAT_004c45a4);
      iVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
      FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),CONCAT31((int3)(uVar4 >> 8),(byte)uVar4 & bVar2));
      uVar5 = 1;
    }
  }
  return uVar5;
}

