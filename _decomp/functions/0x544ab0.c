// rea decompile_all
// name: FUN_00544ab0
// address: 0x544ab0
// body: available
// range: 0x544ab0-0x544bf7 inclusive
// range: 0x544c14-0x544f3a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00544ab0(int param_1,int param_2)

{
  char cVar1;
  int iStack_1c;
  int iStack_18;
  undefined1 auStack_14 [8];
  
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  if ((*(int *)PTR_DAT_00786e3c != 0) && ((*(byte *)(*(int *)PTR_DAT_00786e3c + 0x1c) & 0x10) == 0))
  {
    FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,0);
  }
  if (*(char *)(param_1 + 0x49) == '\x01') {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))();
    if (cVar1 != '\0') {
      FUN_00407b80((int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),auStack_14);
      FUN_00459cc8(*(undefined4 *)(param_1 + 0x264),auStack_14,&iStack_1c);
      if (DAT_0078cc44 == '\0') {
        if ((char)PTR_LAB_00408cff_1_0077aec0 != '\0') {
          _DAT_0078cc60 = iStack_1c;
          _DAT_0078cc64 = iStack_18;
          PTR_LAB_00408cff_1_0077aec0._0_1_ = '\0';
        }
        if ((char)PTR_LAB_00408cff_1_0077aebc != '\0') {
          FUN_0053ad30(param_1,0,0);
          switch(DAT_0078cc68) {
          case 10:
            DAT_0078cc54 = (iStack_1c + *(int *)(*(int *)(param_1 + 0x264) + 0x40)) - _DAT_0078cc60;
            if (DAT_0078cc5c - DAT_0078cc54 < DAT_0078cc70) {
              DAT_0078cc54 = DAT_0078cc5c - DAT_0078cc70;
            }
            break;
          case 0xb:
            DAT_0078cc5c = (iStack_1c +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x40) +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x48)) - _DAT_0078cc60;
            if (DAT_0078cc5c - DAT_0078cc54 < DAT_0078cc70) {
              DAT_0078cc5c = *(int *)(*(int *)(param_1 + 0x264) + 0x40) + DAT_0078cc70;
            }
            break;
          case 0xc:
            DAT_0078cc50 = (iStack_18 + *(int *)(*(int *)(param_1 + 0x264) + 0x44)) - _DAT_0078cc64;
            if (DAT_0078cc58 - DAT_0078cc50 < DAT_0078cc6c) {
              DAT_0078cc50 = DAT_0078cc58 - DAT_0078cc6c;
            }
            break;
          case 0xd:
            DAT_0078cc50 = (iStack_18 + *(int *)(*(int *)(param_1 + 0x264) + 0x44)) - _DAT_0078cc64;
            if (DAT_0078cc58 - DAT_0078cc50 < DAT_0078cc6c) {
              DAT_0078cc50 = DAT_0078cc58 - DAT_0078cc6c;
            }
            DAT_0078cc54 = (iStack_1c + *(int *)(*(int *)(param_1 + 0x264) + 0x40)) - _DAT_0078cc60;
            if (DAT_0078cc5c - DAT_0078cc54 < DAT_0078cc70) {
              DAT_0078cc54 = DAT_0078cc5c - DAT_0078cc70;
            }
            break;
          case 0xe:
            DAT_0078cc50 = (iStack_18 + *(int *)(*(int *)(param_1 + 0x264) + 0x44)) - _DAT_0078cc64;
            if (DAT_0078cc58 - DAT_0078cc50 < DAT_0078cc6c) {
              DAT_0078cc50 = DAT_0078cc58 - DAT_0078cc6c;
            }
            DAT_0078cc5c = (iStack_1c +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x40) +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x48)) - _DAT_0078cc60;
            if (DAT_0078cc5c - DAT_0078cc54 < DAT_0078cc70) {
              DAT_0078cc5c = *(int *)(*(int *)(param_1 + 0x264) + 0x40) + DAT_0078cc70;
            }
            break;
          case 0xf:
            DAT_0078cc58 = (iStack_18 +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x44) +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x4c)) - _DAT_0078cc64;
            if (DAT_0078cc58 - DAT_0078cc50 < DAT_0078cc6c) {
              DAT_0078cc58 = *(int *)(*(int *)(param_1 + 0x264) + 0x44) + DAT_0078cc6c;
            }
            break;
          case 0x10:
            DAT_0078cc58 = (iStack_18 +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x44) +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x4c)) - _DAT_0078cc64;
            if (DAT_0078cc58 - DAT_0078cc50 < DAT_0078cc6c) {
              DAT_0078cc58 = *(int *)(*(int *)(param_1 + 0x264) + 0x44) + DAT_0078cc6c;
            }
            DAT_0078cc54 = (iStack_1c + *(int *)(*(int *)(param_1 + 0x264) + 0x40)) - _DAT_0078cc60;
            if (DAT_0078cc5c - DAT_0078cc54 < DAT_0078cc70) {
              DAT_0078cc54 = DAT_0078cc5c - DAT_0078cc70;
            }
            break;
          default:
            DAT_0078cc58 = (iStack_18 +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x44) +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x4c)) - _DAT_0078cc64;
            if (DAT_0078cc58 - DAT_0078cc50 < DAT_0078cc6c) {
              DAT_0078cc58 = *(int *)(*(int *)(param_1 + 0x264) + 0x44) + DAT_0078cc6c;
            }
            DAT_0078cc5c = (iStack_1c +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x40) +
                           *(int *)(*(int *)(param_1 + 0x264) + 0x48)) - _DAT_0078cc60;
            if (DAT_0078cc5c - DAT_0078cc54 < DAT_0078cc70) {
              DAT_0078cc5c = *(int *)(*(int *)(param_1 + 0x264) + 0x40) + DAT_0078cc70;
            }
          }
          FUN_0053ad30(param_1,0,0);
        }
      }
      else {
        if ((char)PTR_LAB_00408cff_1_0077aec0 != '\0') {
          PTR_LAB_00408cff_1_0077aec0._0_1_ = '\0';
        }
        if ((char)PTR_LAB_00408cff_1_0077aebc != '\0') {
          FUN_0053ad30(param_1,DAT_0078cc54,DAT_0078cc50);
          DAT_0078cc54 = DAT_0078cc54 + (iStack_1c - _DAT_0078cc60);
          DAT_0078cc50 = DAT_0078cc50 + (iStack_18 - _DAT_0078cc64);
          _DAT_0078cc64 = iStack_18;
          _DAT_0078cc60 = iStack_1c;
          FUN_0053ad30(param_1,DAT_0078cc54,DAT_0078cc50);
        }
      }
    }
  }
  return;
}

