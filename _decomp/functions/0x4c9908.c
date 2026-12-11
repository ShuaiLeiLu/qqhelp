// rea decompile_all
// name: FUN_004c9908
// address: 0x4c9908
// body: available
// range: 0x4c9908-0x4c9a60 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c9908(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  bool bVar7;
  byte local_110 [256];
  
  FUN_00432718(param_1);
  if (*(int *)(param_1 + 0x34) != 0) {
    cVar1 = FUN_0051ca70(*(int *)(param_1 + 0x34),7);
    if ((cVar1 != '\0') && (*(int *)(param_1 + 0x30) != 0)) {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x30));
      if (iVar2 != 0) {
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x30));
        FUN_0056ee18(*(undefined4 *)(param_1 + 0x30),1);
        if ((*(char *)(*(int *)(iVar2 + 0x7888) + 4) != '\0') &&
           ((*(byte *)(iVar2 + 0x1c) & 0x10) == 0)) {
          if ((*(byte *)(*(int *)(param_1 + 0x34) + 0x1c) & 0x10) != 0) {
            FUN_004042fc(**(undefined4 **)(*(int *)(param_1 + 0x34) + 0x30),local_110);
            bVar7 = local_110[0] == 0xffffffff;
            FUN_00403a3c(local_110,&DAT_004c9a64);
            if (bVar7) {
              iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x30));
              uVar5 = *(undefined4 *)(iVar3 + 0x789c);
              uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x30));
              cVar1 = FUN_005606e4(uVar4,uVar5);
              if (cVar1 != '\0') {
                iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x30));
                FUN_0045a350(*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x30),
                             *(undefined4 *)
                              (*(int *)(iVar2 + 0x7894) + 0xc + *(int *)(iVar3 + 0x789c) * 300));
              }
            }
          }
          iVar3 = FUN_004328ec(*(undefined4 *)(param_1 + 0x34));
          if (-1 < iVar3 + -1) {
            iVar6 = 0;
            do {
              uVar5 = FUN_004328c0(*(undefined4 *)(param_1 + 0x34),iVar6);
              cVar1 = FUN_00404544(uVar5,PTR_PTR_004697ec);
              if ((cVar1 != '\0') && (*(char *)(iVar2 + 0x58) != '\0')) {
                uVar5 = FUN_004328c0(*(undefined4 *)(param_1 + 0x34),iVar6);
                FUN_00520fcc(*(undefined4 *)(iVar2 + 0x44),uVar5,1);
              }
              iVar6 = iVar6 + 1;
              iVar3 = iVar3 + -1;
            } while (iVar3 != 0);
          }
          cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x30),0);
          if ((cVar1 != '\0') && ((*(byte *)(iVar2 + 0x75) & 4) != 0)) {
            FUN_00517da8(*(undefined4 *)(param_1 + 0x34));
          }
        }
      }
    }
  }
  return;
}

