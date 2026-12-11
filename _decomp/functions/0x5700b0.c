// rea decompile_all
// name: FUN_005700b0
// address: 0x5700b0
// body: available
// range: 0x5700b0-0x570119 inclusive
// range: 0x57013a-0x570334 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005700b0(int param_1)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar1 = *(int *)(param_1 + 0x1c);
  if ((iVar1 != 0) && (*(char *)(iVar1 + 0x57) != '\0')) {
    FUN_00458e54(*(undefined4 *)(iVar1 + 0x74),1,*(undefined4 *)(param_1 + 4));
    cVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x20) + 0x44) + 0x50))();
    if ((cVar2 == '\0') && (*(char *)(param_1 + 0x18) == '\0')) {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
    (**(code **)(**(int **)(param_1 + 0x1c) + 100))(*(int **)(param_1 + 0x1c),uVar5);
    FUN_004596c4(*(undefined4 *)(param_1 + 0x1c),0);
    switch(*(undefined1 *)(param_1 + 0xc)) {
    case 0:
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      if (*(char *)(iVar1 + 0x5b) == '\x03') {
        FUN_004596c4(*(int *)(param_1 + 0x1c),CONCAT31((int3)((uint)iVar1 >> 8),3));
      }
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459920(iVar1,((*(int *)(*(int *)(iVar1 + 0x168) + 0x40) - *(int *)(iVar1 + 0x48)) + -4)
                         - *(int *)(param_1 + 0x14));
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      uVar3 = *(int *)(iVar1 + 0x4c) - *(int *)(*(int *)(param_1 + 0x1c) + 0x4c);
      iVar4 = (int)uVar3 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
      }
      FUN_00459944(*(int *)(param_1 + 0x1c),iVar4 + *(int *)(iVar1 + 0x44) + -1);
      break;
    case 1:
      FUN_00459920(*(int *)(param_1 + 0x1c),
                   *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x1c) + 0x168) + 0x40));
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459944(iVar1,(*(int *)(*(int *)(iVar1 + 0x168) + 0x44) - *(int *)(iVar1 + 0x4c)) -
                         *(int *)(param_1 + 0x14));
      break;
    case 2:
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      uVar3 = *(int *)(iVar1 + 0x48) - *(int *)(*(int *)(param_1 + 0x1c) + 0x48);
      iVar4 = (int)uVar3 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
      }
      FUN_00459920(*(int *)(param_1 + 0x1c),iVar4 + *(int *)(iVar1 + 0x40));
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459944(iVar1,(*(int *)(*(int *)(iVar1 + 0x168) + 0x44) - *(int *)(iVar1 + 0x4c)) -
                         *(int *)(param_1 + 0x14));
      break;
    case 3:
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459920(iVar1,(*(int *)(*(int *)(iVar1 + 0x168) + 0x40) +
                         *(int *)(*(int *)(iVar1 + 0x168) + 0x48)) - *(int *)(iVar1 + 0x48));
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459944(iVar1,(*(int *)(*(int *)(iVar1 + 0x168) + 0x44) - *(int *)(iVar1 + 0x4c)) -
                         *(int *)(param_1 + 0x14));
      break;
    case 4:
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459920(iVar1,((*(int *)(*(int *)(iVar1 + 0x168) + 0x40) - *(int *)(iVar1 + 0x48)) + -4)
                         - *(int *)(param_1 + 0x14));
      FUN_00459944(*(int *)(param_1 + 0x1c),
                   *(int *)(*(int *)(*(int *)(param_1 + 0x1c) + 0x168) + 0x44) + 3);
      break;
    case 5:
      FUN_00459920(*(int *)(param_1 + 0x1c),
                   *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x1c) + 0x168) + 0x40));
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      FUN_00459944(*(int *)(param_1 + 0x1c),
                   *(int *)(iVar1 + 0x44) + *(int *)(iVar1 + 0x4c) + *(int *)(param_1 + 0x14));
      break;
    case 6:
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      uVar3 = *(int *)(iVar1 + 0x48) - *(int *)(*(int *)(param_1 + 0x1c) + 0x48);
      iVar4 = (int)uVar3 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
      }
      FUN_00459920(*(int *)(param_1 + 0x1c),iVar4 + *(int *)(iVar1 + 0x40));
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      FUN_00459944(*(int *)(param_1 + 0x1c),
                   *(int *)(iVar1 + 0x44) + *(int *)(iVar1 + 0x4c) + *(int *)(param_1 + 0x14));
      break;
    case 7:
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00459920(iVar1,(*(int *)(*(int *)(iVar1 + 0x168) + 0x40) +
                         *(int *)(*(int *)(iVar1 + 0x168) + 0x48)) - *(int *)(iVar1 + 0x48));
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x168);
      FUN_00459944(*(int *)(param_1 + 0x1c),
                   *(int *)(iVar1 + 0x44) + *(int *)(iVar1 + 0x4c) + *(int *)(param_1 + 0x14));
    }
    (**(code **)(**(int **)(param_1 + 0x1c) + 0x68))
              (*(int **)(param_1 + 0x1c),
               *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x44) + 0x30));
    if (*(int *)(param_1 + 4) != 0) {
      iVar1 = *(int *)(param_1 + 0x1c);
      FUN_00449ab0(iVar1,CONCAT31((int3)((uint)*(int *)(iVar1 + 0x48) >> 8),
                                  *(int *)(*(int *)(iVar1 + 0x74) + 0xc) + -4 <=
                                  *(int *)(iVar1 + 0x48)));
    }
  }
  return;
}

