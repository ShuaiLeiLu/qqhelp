// rea decompile_all
// name: FUN_004dd3d4
// address: 0x4dd3d4
// body: available
// range: 0x4dd3d4-0x4dd5a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004dd3d4(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  bool bVar5;
  
  if (*(char *)(param_1 + 0x98) != '\0') {
    return;
  }
  if (*(int *)(param_1 + 0x6c) != 0) {
    *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x28) = 1;
  }
  *(undefined1 *)(param_1 + 0x98) = 1;
  FUN_004e6070(param_1);
  if ((*(int *)(param_1 + 0x6c) != 0) &&
     (iVar3 = FUN_0056d940(*(int *)(param_1 + 0x6c)), iVar3 != 0)) {
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    cVar2 = FUN_005606e4(uVar4,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x34));
    if (cVar2 != '\0') {
      iVar3 = *(int *)(param_1 + 0x6c);
      if (*(int *)(iVar3 + 0x44) == 0) {
        if (*(char *)(iVar3 + 0xd) == '\0') {
          if (*(char *)(param_1 + 4) == '\0') {
            iVar3 = FUN_0056d940(iVar3);
            *(undefined4 *)(param_1 + 0xb4) =
                 *(undefined4 *)
                  (*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300)
            ;
          }
          else {
            *(undefined4 *)(param_1 + 0xb4) = 0xff000005;
          }
        }
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        *(undefined4 *)(param_1 + 0xbc) = *(undefined4 *)(iVar3 + 0x7b20);
      }
      else {
        cVar2 = FUN_0056d5dc(iVar3);
        if (cVar2 == '\0') {
          bVar5 = false;
        }
        else {
          iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
          bVar5 = 1 < *(int *)(*(int *)(iVar3 + 0x7894) + 8 +
                              *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300);
        }
        if (*(char *)(*(int *)(param_1 + 0x6c) + 0xd) == '\0') {
          iVar3 = FUN_0056c41c(*(int *)(param_1 + 0x6c),bVar5,0);
          cVar2 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                               s_FocusColor_004dd5ac);
          if (cVar2 == '\0') {
            iVar1 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
            if (iVar3 != *(int *)(iVar1 + 0x70)) {
              FUN_0045a350(iVar1,iVar3);
            }
          }
          else {
            iVar1 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
            if (iVar3 != *(int *)(iVar1 + 0x70)) {
              FUN_0055b2c0(iVar1,s_Color_004dd5c0,iVar3);
            }
            FUN_0055b2c0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_FocusColor_004dd5ac,
                         iVar3);
          }
          *(int *)(param_1 + 0xb4) = iVar3;
        }
        iVar3 = *(int *)(param_1 + 0x6c);
        if ((iVar3 != 0) && (*(char *)(iVar3 + 0xc) == '\0')) {
          iVar3 = FUN_0056d940(iVar3);
          iVar3 = *(int *)(*(int *)(iVar3 + 0x7894) +
                           *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0x10 +
                          (uint)bVar5 * 0x38);
          iVar1 = *(int *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x68);
          if ((iVar3 != *(int *)(iVar1 + 0x18)) &&
             (FUN_00435d60(iVar1,iVar3), *(char *)(param_1 + 0x68) != '\0')) {
            return;
          }
        }
      }
      iVar3 = *(int *)(param_1 + 0x6c);
      if (iVar3 != 0) {
        *(undefined1 *)(iVar3 + 0x80) = 1;
        *(undefined1 *)(iVar3 + 0x28) = 0;
      }
      goto LAB_004dd596;
    }
  }
  *(undefined4 *)(param_1 + 0xbc) = 0;
LAB_004dd596:
  *(undefined1 *)(param_1 + 0x98) = 0;
  return;
}

