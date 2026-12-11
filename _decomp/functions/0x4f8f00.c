// rea decompile_all
// name: FUN_004f8f00
// address: 0x4f8f00
// body: available
// range: 0x4f8f00-0x4f900b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004f8f00(int param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  LONG LVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  
  uVar5 = 1;
  *(undefined4 *)(param_1 + 0x30) = param_2;
  uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0x3c) = uVar2;
  if (((*(int *)(param_1 + 0x38) == 0) && (*(int *)PTR_DAT_00786e3c != 0)) &&
     (*(char *)(*(int *)PTR_DAT_00786e3c + 0x3c) != '\0')) {
    LVar3 = GetWindowLongA(*(HWND *)(param_1 + 0x30),-0x10);
    *(LONG *)PTR_DAT_00786654 = LVar3;
    FUN_004f8dd4(*(undefined4 *)(param_1 + 0x30),param_1 + 0x38);
    *(int *)(*(int *)(param_1 + 0x38) + 0x1b4) = param_1;
    if ((DAT_0077adf4 != -1) || (DAT_0077adf8 != -1)) {
      SetWindowPos(*(HWND *)(param_1 + 0x30),(HWND)0x0,DAT_0077adf4,DAT_0077adf8,0,0,0x209);
    }
    cVar1 = FUN_004f8d74(param_1,*(undefined4 *)(param_1 + 0x30));
    if (cVar1 == '\0') {
      iVar7 = *(int *)(DAT_0078cbbc + 8);
      if (-1 < iVar7 + -1) {
        iVar6 = 0;
        do {
          iVar4 = FUN_00428d5c(DAT_0078cbbc,iVar6);
          if (param_1 == iVar4) {
            FUN_00428ec0(DAT_0078cbbc,iVar6,0);
          }
          iVar6 = iVar6 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
      uVar5 = 0;
    }
    else {
      FUN_004fb0b8(*(undefined4 *)(param_1 + 0x38));
      FUN_0051c9dc(*(undefined4 *)(param_1 + 0x30),1,*(undefined4 *)PTR_DAT_00786e3c);
    }
  }
  return uVar5;
}

