// rea decompile_all
// name: FUN_0056b858
// address: 0x56b858
// body: available
// range: 0x56b858-0x56ba01 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056b858(int param_1,char param_2)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  bool bVar6;
  
  cVar2 = FUN_0056e41c(param_1,0);
  if (cVar2 != '\0') {
    uVar1 = *(uint *)(param_1 + 0x50);
    bVar6 = uVar1 < 0xff;
    if (uVar1 < 0x100) {
      bVar6 = ((byte)PTR_DAT_00786eec[(int)uVar1 >> 3] >> (uVar1 & 7) & 1) != 0;
    }
    if ((bVar6) &&
       ((iVar3 = FUN_0056d940(param_1),
        *(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_1 + 0x34) * 300) != 100 ||
        (iVar3 = FUN_0056d940(param_1),
        *(int *)(*(int *)(iVar3 + 0x7894) + 0x78 + *(int *)(param_1 + 0x34) * 300) != 100)))) {
      uVar4 = *(undefined4 *)(param_1 + 0x44);
      cVar2 = FUN_00404544(uVar4,PTR_LAB_00455f20);
      if ((cVar2 != '\0') && (cVar2 = FUN_00460e20(uVar4), cVar2 == '\0')) {
        return;
      }
      if (*(int *)(param_1 + 0x18) == 0x1fffffff) {
        if (*(char *)(param_1 + 0xd) == '\0') {
          iVar3 = FUN_0056d940(param_1);
          uVar4 = FUN_0050c6bc(*(undefined4 *)(param_1 + 0x1c),
                               *(undefined4 *)
                                (*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(param_1 + 0x34) * 300));
          iVar3 = FUN_0050c1d8(uVar4,*(undefined4 *)(param_1 + 0x20));
          if (iVar3 != *(int *)(*(int *)(param_1 + 0x44) + 0x70)) {
            FUN_0045a350(*(int *)(param_1 + 0x44),iVar3);
          }
        }
        if ((*(char *)(param_1 + 0xc) == '\0') && (*(int *)(param_1 + 0x50) != 10)) {
          iVar3 = FUN_0056d940(param_1);
          uVar4 = FUN_0050c6bc(*(undefined4 *)(param_1 + 0x1c),
                               *(undefined4 *)
                                (*(int *)(iVar3 + 0x7894) + 0x10 + *(int *)(param_1 + 0x34) * 300));
          iVar5 = FUN_0050c1d8(uVar4,*(undefined4 *)(param_1 + 0x20));
          iVar3 = *(int *)(*(int *)(param_1 + 0x44) + 0x68);
          if (iVar5 != *(int *)(iVar3 + 0x18)) {
            FUN_00435d60(iVar3,iVar5);
          }
        }
      }
      else {
        if (*(char *)(param_1 + 0xd) == '\0') {
          iVar3 = FUN_0056d940(param_1);
          uVar4 = FUN_0050c6bc(*(undefined4 *)(param_1 + 0x1c),
                               *(undefined4 *)
                                (*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(param_1 + 0x34) * 300));
          iVar3 = FUN_0050c1d8(uVar4,*(undefined4 *)(param_1 + 0x20));
          if (iVar3 != *(int *)(*(int *)(param_1 + 0x44) + 0x70)) {
            FUN_0045a350(*(int *)(param_1 + 0x44),iVar3);
          }
        }
        if ((*(char *)(param_1 + 0xc) == '\0') && (*(int *)(param_1 + 0x50) != 10)) {
          iVar3 = FUN_0056d940(param_1);
          uVar4 = FUN_0050c6bc(*(undefined4 *)(param_1 + 0x1c),
                               *(undefined4 *)
                                (*(int *)(iVar3 + 0x7894) + 0x10 + *(int *)(param_1 + 0x34) * 300));
          iVar5 = FUN_0050c1d8(uVar4,*(undefined4 *)(param_1 + 0x20));
          iVar3 = *(int *)(*(int *)(param_1 + 0x44) + 0x68);
          if (iVar5 != *(int *)(iVar3 + 0x18)) {
            FUN_00435d60(iVar3,iVar5);
          }
        }
      }
    }
  }
  if (param_2 != '\0') {
    FUN_0056d9ec(param_1,0);
  }
  return;
}

