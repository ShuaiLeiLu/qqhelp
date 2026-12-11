// rea decompile_all
// name: FUN_00536a68
// address: 0x536a68
// body: available
// range: 0x536a68-0x536d3c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00536a68(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  LPRECT lprcItem;
  HMENU hMenu;
  HWND hWnd;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  byte bVar8;
  int aiStackY_180c [1520];
  UINT UVar9;
  undefined4 local_30 [4];
  int local_20;
  int local_1c;
  UINT local_18;
  UINT local_14;
  UINT local_10;
  undefined1 local_9;
  int local_8;
  
  bVar8 = 0;
  piVar5 = (int *)(param_4 + -0x14);
  local_9 = 0;
  local_8 = param_1;
  iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
  if ((iVar1 != 0) &&
     (iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264)), *(int *)(iVar1 + 0x248) != 0)) {
    UVar9 = *(UINT *)(param_4 + -0x18);
    iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
    iVar1 = FUN_0046c608(*(undefined4 *)(*(int *)(iVar1 + 0x248) + 0x34));
    if ((int)UVar9 <= iVar1 + -1) {
      local_20 = ((iVar1 + -1) - UVar9) + 1;
      local_10 = UVar9;
      do {
        iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
        iVar1 = FUN_0046c618(*(undefined4 *)(*(int *)(iVar1 + 0x248) + 0x34),local_10);
        if (*(char *)(iVar1 + 0x3e) != '\0') {
          iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
          iVar1 = FUN_0046c618(*(undefined4 *)(*(int *)(iVar1 + 0x248) + 0x34),local_10);
          if ((((*(int *)(param_4 + -0x1c) < (int)(uint)*(byte *)(iVar1 + 0x3f)) &&
               ((int)(uint)*(byte *)(iVar1 + 0x3f) <= local_8)) && (*(short *)(iVar1 + 0xa2) != 0))
             && (*(short *)(iVar1 + 0x9a) != 0)) {
            local_9 = local_8 <= (int)(uint)*(byte *)(iVar1 + 0x3f);
            *(uint *)(param_4 + -0x1c) = (uint)*(byte *)(iVar1 + 0x3f);
            local_14 = local_10;
            local_18 = local_10;
            while( true ) {
              iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
              iVar1 = FUN_0046c608(*(undefined4 *)(*(int *)(iVar1 + 0x248) + 0x34));
              if (iVar1 <= (int)local_14) break;
              iVar1 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
              iVar1 = FUN_0046c618(*(undefined4 *)(*(int *)(iVar1 + 0x248) + 0x34),local_14);
              if ((local_8 < (int)(uint)*(byte *)(iVar1 + 0x3f)) &&
                 (iVar2 = FUN_0046c608(*(undefined4 *)
                                        (*(int *)(*(int *)(*piVar5 + 0x264) + 0x248) + 0x34)),
                 *(int *)(param_4 + -0x20) <= iVar2 + -1)) {
                return local_9;
              }
              lprcItem = (LPRECT)(param_4 + -0x10);
              UVar9 = local_18;
              iVar2 = FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
              hMenu = (HMENU)(**(code **)(**(int **)(iVar2 + 0x248) + 0x34))();
              FUN_00474718(*(undefined4 *)(*piVar5 + 0x264));
              hWnd = (HWND)FUN_00460b1c();
              GetMenuItemRect(hWnd,hMenu,UVar9,lprcItem);
              local_1c = FUN_0055aa54(param_4 + -0x10,0);
              *(uint *)(param_4 + -0x1c) = (uint)*(byte *)(iVar1 + 0x3f);
              if (*(int *)(*(int *)(*piVar5 + 0x264) + 0x48) + *(int *)(param_4 + -0x28) * -2 +
                  *(int *)(*(int *)(*piVar5 + 0x264) + 0x16c) * -2 <
                  *(int *)(param_4 + -0x24) + local_1c) {
                *(int *)(param_4 + -0x24) = *(int *)(param_4 + -0x28) + *(int *)(param_4 + -0x38);
                iVar2 = FUN_0053a60c(*piVar5);
                *(int *)(param_4 + -0x3c) = *(int *)(param_4 + -0x3c) + iVar2;
              }
              iVar2 = FUN_0053a60c(*piVar5);
              FUN_00407b64(*(undefined4 *)(param_4 + -0x24),*(undefined4 *)(param_4 + -0x3c),
                           *(int *)(param_4 + -0x24) + local_1c,local_30,
                           iVar2 + *(int *)(param_4 + -0x3c));
              piVar6 = (int *)(param_4 + -0xc + (uint)bVar8 * -8);
              *(undefined4 *)(param_4 + -0x10) = local_30[0];
              piVar7 = piVar6 + (uint)bVar8 * -2 + 1;
              *piVar6 = aiStackY_180c[(uint)bVar8 * -2 + 0x5f8];
              *piVar7 = aiStackY_180c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9];
              piVar7[(uint)bVar8 * -2 + 1] =
                   (aiStackY_180c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)
                   [(uint)bVar8 * -2 + 1];
              iVar2 = param_4 + -0x10;
              uVar3 = CONCAT22((short)((uint)iVar2 >> 0x10),DAT_00536d40);
              uVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar5 + 0xc0) + 0x4c));
              (**(code **)(iVar1 + 0x98))(*(undefined4 *)(iVar1 + 0x9c),iVar1,uVar4,uVar3,iVar2);
              *(undefined4 *)(param_4 + -0x24) = *(undefined4 *)(param_4 + -8);
              *(UINT *)(param_4 + -0x18) = local_10 + 1;
              local_14 = local_14 + 1;
              *(int *)(param_4 + -0x40) = *(int *)(param_4 + -0x40) + 1;
              local_18 = local_18 + 1;
            }
          }
        }
        local_10 = local_10 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != 0);
    }
  }
  return local_9;
}

