// rea decompile_all
// name: FUN_0056c41c
// address: 0x56c41c
// body: available
// range: 0x56c41c-0x56c591 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0056c41c(int param_1,int param_2,HWND param_3)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  
  cVar1 = FUN_0056e41c(param_1,0);
  if (cVar1 == '\0') {
    uVar6 = FUN_0056c3d0();
    return uVar6;
  }
  if ((param_2 < 1) ||
     (iVar3 = FUN_0056d940(param_1),
     *(int *)(*(int *)(iVar3 + 0x7894) + 8 + *(int *)(param_1 + 0x34) * 300) < 2)) {
    bVar2 = 0;
  }
  else {
    bVar2 = 1;
  }
  iVar3 = FUN_0056d940(param_1);
  iVar3 = *(int *)(*(int *)(iVar3 + 0x7894) + *(int *)(param_1 + 0x34) * 300 + 0x40 +
                  (uint)bVar2 * 0x38);
  iVar4 = FUN_0056d940(param_1);
  uVar7 = (uint)bVar2;
  uVar6 = *(undefined4 *)
           (*(int *)(iVar4 + 0x7894) + *(int *)(param_1 + 0x34) * 300 + 0xc + uVar7 * 0x38);
  if (iVar3 == 0) {
    cVar1 = FUN_0056e41c(param_1,0);
    if ((cVar1 == '\0') || (*(char *)(param_1 + 0xd) != '\0')) {
      uVar6 = FUN_0056c3d0();
    }
  }
  else if (iVar3 == 100) {
    if (*(int *)(param_1 + 0x44) == 0) {
      if (param_3 == (HWND)0x0) {
        uVar6 = 0xff00000f;
      }
      else {
        GetParent(param_3);
        uVar6 = FUN_0051c0cc();
      }
    }
    else {
      uVar6 = FUN_0051c07c(*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x30));
    }
  }
  else if (*(int *)(param_1 + 0x44) == 0) {
    if (param_3 == (HWND)0x0) {
      uVar6 = 0xff00000f;
    }
    else {
      GetParent(param_3);
      uVar5 = FUN_0051c0cc();
      uVar6 = FUN_00515eb8(uVar6,uVar5);
    }
  }
  else {
    uVar5 = FUN_0051c07c(*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x30),uVar7 * 7,uVar7,
                         (double)((float)iVar3 / _DAT_0056c594));
    uVar6 = FUN_00515eb8(uVar6,uVar5);
  }
  return uVar6;
}

