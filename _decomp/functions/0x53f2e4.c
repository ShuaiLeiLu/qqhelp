// rea decompile_all
// name: FUN_0053f2e4
// address: 0x53f2e4
// body: available
// range: 0x53f2e4-0x53f4ce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053f2e4(int param_1,int param_2,char param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  cVar1 = FUN_00404544(param_2,PTR_PTR_00443810);
  if (cVar1 == '\0') {
    return;
  }
  iVar6 = -1;
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xd4));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    iVar5 = iVar2;
    do {
      if (param_2 == *(int *)(*(int *)(param_1 + 0xd4) + iVar3 * 0xc)) {
        iVar6 = iVar3;
        break;
      }
      iVar3 = iVar3 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if (param_3 != '\0') {
    if ((*(uint *)(param_2 + 0xc) & 0x100) == 0x100) {
      return;
    }
    if (iVar6 < 0) {
      FUN_00406a34(param_1 + 0xd4,PTR_DAT_0052e65c,1,iVar2 + 1);
      *(int *)(*(int *)(param_1 + 0xd4) + iVar2 * 0xc) = param_2;
      *(undefined4 *)(*(int *)(param_1 + 0xd4) + 4 + iVar2 * 0xc) =
           *(undefined4 *)(*(int *)(param_2 + 0x68) + 0x18);
      *(undefined1 *)(*(int *)(param_1 + 0xd4) + 8 + iVar2 * 0xc) = *(undefined1 *)(param_2 + 0x59);
      cVar1 = FUN_00449a14(param_2);
      if ((cVar1 != '\0') ||
         (iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
         *(char *)(*(int *)(iVar6 + 0xc0) + 4) != '\0')) {
        *(uint *)(param_2 + 0x50) = ~DAT_0053f4d0 & *(uint *)(param_2 + 0x50);
      }
    }
    uVar4 = FUN_0055eccc(*(undefined4 *)PTR_DAT_00786e3c);
    FUN_00435d60(*(undefined4 *)(param_2 + 0x68),uVar4);
    return;
  }
  if (-1 < iVar6) {
    if (*(char *)(*(int *)(param_1 + 0xd4) + 8 + iVar6 * 0xc) == '\0') {
      FUN_00435d60(*(undefined4 *)(param_2 + 0x68),
                   *(undefined4 *)(*(int *)(param_1 + 0xd4) + 4 + iVar6 * 0xc));
    }
    else if (*(char *)(param_2 + 0x59) == '\0') {
      FUN_0045a2dc(param_2,1);
    }
    else if (*(int *)(param_2 + 0x30) != 0) {
      FUN_00435d60(*(undefined4 *)(param_2 + 0x68),
                   *(undefined4 *)(*(int *)(*(int *)(param_2 + 0x30) + 0x68) + 0x18));
    }
    *(undefined4 *)(*(int *)(param_1 + 0xd4) + 4 + iVar6 * 0xc) =
         *(undefined4 *)(*(int *)(param_1 + 0xd4) + -8 + iVar2 * 0xc);
    *(undefined4 *)(*(int *)(param_1 + 0xd4) + iVar6 * 0xc) =
         *(undefined4 *)(*(int *)(param_1 + 0xd4) + -0xc + iVar2 * 0xc);
    FUN_00406a34(param_1 + 0xd4,PTR_DAT_0052e65c,1,iVar2 + -1);
  }
  cVar1 = FUN_00449a14(param_2);
  if ((cVar1 == '\0') &&
     (iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
     *(char *)(*(int *)(iVar6 + 0xc0) + 4) == '\0')) {
    return;
  }
  *(uint *)(param_2 + 0x50) = *(uint *)(param_2 + 0x50) | DAT_0053f4d0;
  return;
}

