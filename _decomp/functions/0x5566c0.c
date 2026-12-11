// rea decompile_all
// name: FUN_005566c0
// address: 0x5566c0
// body: available
// range: 0x5566c0-0x556945 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005566c0(int param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4,
                 undefined4 param_5)

{
  char cVar1;
  char cVar2;
  HDC pHVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  HDC hdc;
  int x;
  int y;
  int iVar8;
  undefined4 uVar9;
  DWORD rop;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_8 = param_2;
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && (*(short *)(param_1 + 0x3aa) != 0)) {
    (**(code **)(param_1 + 0x3a8))(*(undefined4 *)(param_1 + 0x3ac),param_2,param_3,param_4,param_5)
    ;
  }
  else {
    *param_4 = 0;
    if ((*(char *)(param_1 + 0x3f0) == '\0') &&
       ((cVar1 = (char)param_5, cVar1 != '\x01' && (cVar1 != '\x03')))) {
      if ((cVar1 == '\0') || (cVar1 == '\x02')) {
        *param_4 = 1;
        cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x38c),0);
        if (cVar2 != '\0') {
          cVar2 = FUN_0056b834(*(undefined4 *)(param_1 + 0x38c),0);
          if (cVar2 != '\0') {
            return;
          }
          if (*(char *)(*(int *)(param_1 + 0x38c) + 0x80) != '\0') {
            FUN_005565fc(param_1);
          }
        }
        cVar2 = FUN_00556948(param_1);
        if (cVar2 != '\0') {
          pHVar3 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          local_c = SaveDC(pHVar3);
          if ((cVar1 == '\0' & DAT_0078ccbc) != 0) {
            if (*(byte *)(param_1 + 0x215) < 2) {
              local_14 = 0;
            }
            else {
              FUN_00460b1c(param_1);
              local_14 = FUN_0043e654();
            }
            if ((byte)(*(char *)(param_1 + 0x215) - 2U) < 2) {
              FUN_00460b1c(param_1);
              iVar4 = FUN_0043e664();
              iVar4 = iVar4 + local_14;
            }
            else {
              iVar4 = FUN_00496560(*(undefined4 *)(param_1 + 0x22c));
            }
            if (local_14 <= iVar4 + -1) {
              local_18 = ((iVar4 + -1) - local_14) + 1;
              local_10 = local_14;
              do {
                uVar9 = 1;
                uVar5 = FUN_00460b1c(param_1);
                iVar4 = FUN_0043e4c8(uVar5,local_10,&local_28,uVar9);
                if (iVar4 != 0) {
                  iVar4 = local_28;
                  iVar8 = local_24;
                  iVar6 = local_20;
                  iVar7 = local_1c;
                  pHVar3 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
                  ExcludeClipRect(pHVar3,iVar4,iVar8,iVar6,iVar7);
                }
                uVar9 = 2;
                uVar5 = FUN_00460b1c(param_1);
                iVar4 = FUN_0043e4c8(uVar5,local_10,&local_28,uVar9);
                if (iVar4 != 0) {
                  iVar4 = local_28;
                  iVar8 = local_24;
                  iVar6 = local_20;
                  iVar7 = local_1c;
                  pHVar3 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
                  ExcludeClipRect(pHVar3,iVar4,iVar8,iVar6,iVar7);
                }
                local_10 = local_10 + 1;
                local_18 = local_18 + -1;
              } while (local_18 != 0);
            }
          }
          rop = 0xcc0020;
          iVar4 = (uint)(*(char *)(param_1 + 0x214) == '\x01') * 2;
          iVar8 = (uint)(*(char *)(param_1 + 0x214) == '\x01') * 2;
          FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x38c) + 0x4c));
          pHVar3 = (HDC)FUN_00436ed0();
          iVar6 = FUN_00459bf8(param_1);
          iVar7 = FUN_00459bb4(param_1);
          y = 0;
          x = 0;
          hdc = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          BitBlt(hdc,x,y,iVar7,iVar6,pHVar3,iVar8,iVar4,rop);
          iVar4 = local_c;
          pHVar3 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          RestoreDC(pHVar3,iVar4);
          if ((cVar1 == '\0') && (*(char *)(*(int *)(param_1 + 0x38c) + 0xd) == '\0')) {
            iVar4 = 1;
            pHVar3 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            SetBkMode(pHVar3,iVar4);
            uVar5 = FUN_00460b1c(param_1);
            FUN_0043e63c(uVar5,0xffffffff);
            uVar5 = FUN_00460b1c(param_1);
            FUN_0043e3d8(uVar5,0xffffffff);
          }
        }
        if (cVar1 == '\x02') {
          *param_4 = 0;
        }
      }
      else if (cVar1 == '\x03') {
        *param_4 = 0;
      }
    }
  }
  return;
}

