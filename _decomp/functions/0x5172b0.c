// rea decompile_all
// name: FUN_005172b0
// address: 0x5172b0
// body: available
// range: 0x5172b0-0x5173ce inclusive
// range: 0x5173eb-0x51763e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005172b0(int *param_1,int param_2,int param_3,int param_4,byte param_5)

{
  int *piVar1;
  longlong lVar2;
  float fVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  float10 fVar9;
  float10 fVar10;
  int local_34;
  int local_30;
  float local_24;
  float local_18;
  int local_14;
  
  *param_1 = 0;
  if (param_2 < param_3) {
    local_18 = (float)param_2 / (float)param_3;
  }
  else {
    local_18 = 1.0;
  }
  iVar4 = FUN_00403500();
  lVar2 = (longlong)(iVar4 * 8 + 8) * (longlong)param_2;
  iVar5 = FUN_00402ee0((int)lVar2,(int)((ulonglong)lVar2 >> 0x20));
  *param_1 = iVar5;
  local_30 = *param_1 + param_2 * 8;
  local_14 = param_2 + -1;
  if (-1 < local_14) {
    do {
      iVar8 = 0;
      iVar5 = (int)((longlong)local_14 * (longlong)param_3);
      fVar3 = (float)iVar5 / (float)param_2;
      iVar5 = FUN_0043d9a8(iVar5,(int)((ulonglong)((longlong)local_14 * (longlong)param_3) >> 0x20))
      ;
      iVar6 = FUN_0043d9d8();
      if (iVar6 - iVar5 == 0 || iVar6 < iVar5) {
        local_34 = (iVar6 - iVar5) + -1;
        do {
          local_24 = ABS(fVar3 - (float)iVar5) * local_18;
          if (local_24 < *(float *)(&DAT_0077ae30 + (uint)param_5 * 4)) {
            switch(param_5) {
            case 0:
              if ((_DAT_00517648 < local_24) || ((fVar3 - (float)iVar5) * local_18 == _DAT_0051764c)
                 ) {
                local_24 = 0.0;
              }
              else {
                local_24 = 1.0;
              }
              break;
            case 1:
              local_24 = _DAT_00517644 - local_24;
              break;
            case 2:
              local_24 = (_DAT_00517640 * local_24 - _DAT_00517650) * local_24 * local_24 +
                         _DAT_00517644;
              break;
            case 3:
              if (_DAT_00517648 <= local_24) {
                local_24 = (local_24 - _DAT_00517658) * (local_24 - _DAT_00517658) * _DAT_00517648;
              }
              else {
                local_24 = _DAT_00517654 - local_24 * local_24;
              }
              break;
            case 4:
              if (_DAT_00517644 <= local_24) {
                local_24 = (float)(_DAT_00517668 *
                                  ((float10)_DAT_00517640 - (float10)local_24) *
                                  ((float10)_DAT_00517640 - (float10)local_24) *
                                  ((float10)_DAT_00517640 - (float10)local_24));
              }
              else {
                local_24 = (float)(_DAT_0051765c +
                                  ((float10)local_24 * (float10)_DAT_00517648 -
                                  (float10)_DAT_00517644) * (float10)local_24 * (float10)local_24);
              }
              break;
            case 5:
              if (local_24 == _DAT_00517674) {
                local_24 = 1.0;
              }
              else {
                fVar9 = _DAT_00517678 * (float10)local_24;
                FUN_004034c0();
                fVar10 = (float10)local_24;
                FUN_004034c0();
                local_24 = (float)((fVar9 * fVar10) /
                                  (_DAT_00517678 * (float10)local_24 * (float10)local_24));
              }
              break;
            case 6:
              if (_DAT_00517644 <= local_24) {
                local_24 = (float)(_DAT_005176b4 +
                                  ((_DAT_0051769c * (float10)local_24 + (float10)_DAT_00517640) *
                                   (float10)local_24 * (float10)local_24 -
                                  _DAT_005176a8 * (float10)local_24));
              }
              else {
                local_24 = (float)(_DAT_00517690 +
                                  (_DAT_00517684 * (float10)local_24 - (float10)_DAT_00517640) *
                                  (float10)local_24 * (float10)local_24);
              }
              break;
            default:
              local_24 = 0.0;
            }
            if (local_24 != _DAT_00517674) {
              piVar1 = (int *)(local_30 + iVar8 * 8);
              if (iVar5 < 0) {
                *piVar1 = -iVar5;
              }
              else if (iVar5 < param_3) {
                *piVar1 = iVar5;
              }
              else {
                *piVar1 = (param_3 * 2 - iVar5) + -1;
              }
              iVar6 = *piVar1;
              iVar7 = (int)((longlong)iVar6 * (longlong)param_4);
              *piVar1 = iVar7;
              iVar6 = FUN_004034f4(iVar7,(int)((ulonglong)((longlong)iVar6 * (longlong)param_4) >>
                                              0x20));
              piVar1[1] = iVar6;
              iVar8 = iVar8 + 1;
            }
          }
          iVar5 = iVar5 + -1;
          local_34 = local_34 + 1;
        } while (local_34 != 0);
      }
      *(int *)(*param_1 + local_14 * 8) = iVar8;
      *(int *)(*param_1 + 4 + local_14 * 8) = local_30;
      local_30 = local_30 + iVar4 * 8;
      local_14 = local_14 + -1;
    } while (local_14 != -1);
  }
  return;
}

