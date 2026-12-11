// rea decompile_all
// name: FUN_0051f184
// address: 0x51f184
// body: available
// range: 0x51f184-0x51f2cc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051f184(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  
  if (param_1 != 0) {
    cVar1 = FUN_00404544(param_1,PTR_PTR_00469508);
    if (cVar1 == '\0') {
      cVar1 = FUN_00404544(param_1,PTR_PTR_004697ec);
      if (cVar1 == '\0') {
        cVar1 = FUN_00404544(param_1,PTR_PTR_00468ff0);
        if (cVar1 != '\0') {
          uVar3 = thunk_FUN_0046cbc8(param_1);
          cVar1 = FUN_00404544(uVar3,PTR_PTR_00469508);
          if (cVar1 == '\0') {
            if ((*(char *)(param_4 + -5) == '\0') ||
               (*(char *)(*(int *)(*(int *)(param_4 + -4) + 0x38) + 0x58) == '\0')) {
              uVar3 = 0;
            }
            else {
              uVar3 = 1;
            }
            FUN_0051f450(*(undefined4 *)(param_4 + -4),param_1,uVar3);
          }
        }
      }
      else {
        if ((*(char *)(param_4 + -5) == '\0') ||
           (*(char *)(*(int *)(*(int *)(param_4 + -4) + 0x38) + 0x58) == '\0')) {
          uVar3 = 0;
        }
        else {
          uVar3 = 1;
        }
        FUN_00520fcc(*(undefined4 *)(param_4 + -4),param_1,uVar3);
      }
    }
    else {
      FUN_00520dbc(*(undefined4 *)(param_4 + -4),param_1,*(undefined1 *)(param_4 + -5));
      iVar2 = FUN_0046c608(*(undefined4 *)(param_1 + 0x34));
      if (-1 < iVar2 + -1) {
        iVar5 = 0;
        do {
          uVar3 = FUN_0046c618(*(undefined4 *)(param_1 + 0x34),iVar5);
          if ((*(char *)(param_4 + -5) == '\0') ||
             (*(char *)(*(int *)(*(int *)(param_4 + -4) + 0x38) + 0x58) == '\0')) {
            uVar4 = 0;
          }
          else {
            uVar4 = 1;
          }
          FUN_0051f450(*(undefined4 *)(param_4 + -4),uVar3,uVar4);
          iVar5 = iVar5 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
    }
    iVar2 = FUN_004328ec(param_1);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        FUN_004328c0(param_1,iVar5);
        FUN_0051f184();
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

