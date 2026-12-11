// rea decompile_all
// name: FUN_004f65e8
// address: 0x4f65e8
// body: available
// range: 0x4f65e8-0x4f6996 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f65e8(int param_1,int *param_2)

{
  ushort uVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  BOOL BVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined1 *puVar7;
  undefined4 uVar8;
  tagPAINTSTRUCT tStack_60;
  undefined1 local_20 [16];
  
  iVar5 = *(int *)(param_1 + 0x6c);
  if (*(int *)(iVar5 + 0x44) != 0) {
    if (*param_2 == 0xa100) {
      uVar1 = *(ushort *)((int)param_2 + 6);
      if (uVar1 < 7) {
        if (uVar1 == 6) {
          if (*(char *)(iVar5 + 0x28) != '\0') {
            *(undefined1 *)(iVar5 + 0x28) = 0;
            RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x105);
          }
          if (*(int *)(*(int *)(param_1 + 0x6c) + 0x44) == 0) {
            return;
          }
          FUN_0051bf58();
          return;
        }
        if (uVar1 != 1) {
          if (uVar1 == 2) {
            *(undefined4 *)(iVar5 + 0x34) = 0xffffffff;
            *(uint *)(*(int *)(iVar5 + 0x44) + 0x50) =
                 ~DAT_004f6998 & *(uint *)(*(int *)(iVar5 + 0x44) + 0x50);
            FUN_004e54ec(param_1,param_2);
            return;
          }
          if (uVar1 != 3) goto LAB_004f696d;
        }
        FUN_004e54ec(param_1,param_2);
        FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                     *(undefined4 *)(param_1 + 0x54),param_2);
        return;
      }
      if (uVar1 == 7) {
        param_2[3] = 1;
        return;
      }
      if (uVar1 == 0x17) {
        FUN_004f699c(param_1);
      }
      else if (uVar1 == 0x3c) {
        param_2[3] = *(int *)PTR_DAT_007870d0;
        return;
      }
    }
    else if ((*(int *)(param_1 + 0x6c) != 0) &&
            (cVar2 = FUN_0056e41c(*(int *)(param_1 + 0x6c),0), cVar2 != '\0')) {
      iVar5 = *param_2;
      if (iVar5 < 0x129) {
        if (iVar5 == 0x128) {
          param_2[3] = 1;
          return;
        }
        if (iVar5 < 0x15) {
          if (iVar5 == 0x14) {
            FUN_004f63dc(param_1,param_2[1]);
            param_2[3] = 1;
            return;
          }
          if (iVar5 == 0xc) {
            BVar6 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
            if (BVar6 != 0) {
              SendMessageA(*(HWND *)(param_1 + 0x54),0xb,0,0);
              FUN_004e54ec(param_1,param_2);
              SendMessageA(*(HWND *)(param_1 + 0x54),0xb,1,0);
              *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
              SendMessageA(*(HWND *)(param_1 + 0x54),0xf,0,0);
              return;
            }
          }
          else if (iVar5 == 0xf) {
            InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,-1);
            BeginPaint(*(HWND *)(param_1 + 0x54),&tStack_60);
            EndPaint(*(HWND *)(param_1 + 0x54),&tStack_60);
            return;
          }
        }
        else if (iVar5 - 0x46U < 2) {
          iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
          if (*(int *)(*(int *)(iVar5 + 0x7894) + 0x40 +
                      *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300) != 0) {
            *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
          }
        }
        else if (iVar5 == 0x85) {
          FUN_004f629c(param_1,0);
          param_2[3] = 0;
          return;
        }
      }
      else if (iVar5 < 0xb00d) {
        if (iVar5 == 0xb00c) {
          SendMessageA(*(HWND *)(param_1 + 0x54),0xb,0,0);
          FUN_004e54ec(param_1,param_2);
          SendMessageA(*(HWND *)(param_1 + 0x54),0xb,1,0);
          InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,-1);
          return;
        }
        if (iVar5 == 0x210) {
          if ((ushort)((short)param_2[1] - 1U) < 2) {
            FUN_004e54ec(param_1,param_2);
            if ((short)param_2[1] == 1) {
              FUN_00517da8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44));
              return;
            }
            return;
          }
        }
        else if (iVar5 == 0x317) {
          FUN_004f63dc(param_1,param_2[1]);
          FUN_004f629c(param_1,param_2[1]);
          return;
        }
      }
      else if (iVar5 == 0xb012) {
        *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
      }
      else if ((iVar5 == 0xb019) &&
              (*(char *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x57) != '\0')) {
        FUN_00517da8();
        uVar8 = 0;
        puVar7 = local_20;
        uVar3 = FUN_00408bc8(0,CONCAT22(extraout_var,1));
        uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        FUN_0055a8c8(0xa100,uVar3,uVar4,puVar7,uVar8);
        FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                     *(undefined4 *)(param_1 + 0x54),local_20);
        uVar8 = 0;
        puVar7 = local_20;
        uVar3 = FUN_00408bc8(0,CONCAT22(extraout_var_00,3));
        uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        FUN_0055a8c8(0xa100,uVar3,uVar4,puVar7,uVar8);
        FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                     *(undefined4 *)(param_1 + 0x54),local_20);
      }
    }
  }
LAB_004f696d:
  FUN_004e54ec(param_1,param_2);
  if (*param_2 == 0x46) {
    SendMessageA(*(HWND *)(param_1 + 0x54),0x85,0,0);
  }
  return;
}

