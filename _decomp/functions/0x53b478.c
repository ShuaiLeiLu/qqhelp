// rea decompile_all
// name: FUN_0053b478
// address: 0x53b478
// body: available
// range: 0x53b478-0x53b6ec inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053b478(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  if ((*(char *)(param_1 + 0x234) == '\0') && (*(char *)(param_1 + 0x235) == '\0')) {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if ((iVar2 != 0) && (*(int *)(param_1 + 0x264) != 0)) {
      cVar1 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264));
      if (cVar1 != '\0') {
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        if (*(char *)(*(int *)(iVar2 + 0x7888) + 4) != '\0') {
          iVar2 = *(int *)(*(int *)(param_1 + 0x264) + 0x248);
          if ((iVar2 == 0) || (*(char *)(iVar2 + 0x40) == '\0')) {
            *(undefined1 *)(param_1 + 0xd2) = 0;
          }
          else {
            *(undefined1 *)(param_1 + 0xd2) = *(undefined1 *)(iVar2 + 0x40);
            *(undefined1 *)(param_1 + 0xd1) = 1;
          }
          FUN_0056dae8(*(undefined4 *)(param_1 + 0xc0));
          if (*(int *)(param_1 + 0x26c) == 0) {
            iVar2 = FUN_0054695c(PTR_PTR_0052ee24,1,param_1);
            *(int *)(param_1 + 0x26c) = iVar2;
            *(undefined4 *)(iVar2 + 0x80) = *(undefined4 *)(param_1 + 0x264);
            FUN_0046e25c(iVar2,0);
            FUN_00547738(*(undefined4 *)(param_1 + 0x26c),0);
          }
          FUN_0053c9b0(param_1,1);
          if (*(char *)(param_1 + 0xd0) != '\0') {
            iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
            if (((*(char *)(*(int *)(iVar2 + 0x7888) + 4) != '\0') &&
                (*(undefined1 *)(param_1 + 0xd0) = 0,
                *(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02')) &&
               ((*(byte *)(param_1 + 0x1c) & 0x10) == 0)) {
              FUN_0053b700(param_1,1);
            }
          }
          FUN_0056ee18(*(undefined4 *)(param_1 + 0xc0),1);
          FUN_0053f14c(param_1);
          uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          uVar3 = FUN_00566eac(uVar3,s_CAPTION_0053b6f8);
          *(undefined4 *)(param_1 + 0x22c) = uVar3;
          FUN_0053b050(param_1);
          if (((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') &&
              (*(int *)PTR_DAT_007872e8 != 0)) &&
             (((*(byte *)(*(int *)PTR_DAT_007872e8 + 0x1c) & 8) == 0 &&
              ((*(byte *)(*(int *)(*(int *)PTR_DAT_007872e8 + 0x264) + 0x1c) & 8) == 0)))) {
            cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
            if (cVar1 != '\0') {
              iVar2 = *(int *)PTR_DAT_007872e8;
              *(undefined1 *)(*(int *)(iVar2 + 0xc0) + 0x80) = 1;
              *(undefined4 *)(iVar2 + 0x268) = 0xffffffff;
            }
          }
          if ((((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x40) == 0) &&
              ((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 8) == 0)) &&
             ((*(byte *)(param_1 + 0x1c) & 1) == 0)) {
            iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
            if (((iVar2 != 0) && (*(char *)(param_1 + 0x50) != '\0')) &&
               (*(char *)(*(int *)(param_1 + 0xc0) + 0xd) == '\0')) {
              FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
              uVar3 = FUN_0055ecc4();
              FUN_0045a350(*(undefined4 *)(param_1 + 0x264),uVar3);
            }
          }
          if (*(int *)(param_1 + 0x26c) != 0) {
            FUN_00547734();
          }
          if (((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 1) == 0) &&
             (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0')) {
            FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
            uVar3 = FUN_00568d64();
            FUN_0053cfe4(param_1,uVar3);
          }
        }
      }
    }
  }
  return;
}

