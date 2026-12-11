// rea decompile_all
// name: FUN_0047b904
// address: 0x47b904
// body: available
// range: 0x47b904-0x47bc89 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47b944 (push 0x47bc8a followed by fs-segment stack chaining); handler 0x47bc8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047b904(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  byte bVar6;
  int aiStackY_1860 [1512];
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  LONG local_84;
  int aiStack_80 [3];
  tagRECT local_74;
  undefined4 local_64;
  undefined *local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  undefined4 local_50;
  tagRECT local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  int local_2c;
  undefined4 local_28;
  char local_21;
  tagPOINT local_20;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  bVar6 = 0;
  local_90 = 0;
  local_94 = 0;
  local_10 = *param_2;
  local_c = param_2[1];
  puStack_a4 = (undefined1 *)0x47b936;
  local_8 = param_1;
  FUN_00405e38(&local_64,PTR_DAT_00471284);
  puStack_a8 = &LAB_0047bc8a;
  uStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ac;
  *(undefined1 *)(local_8 + 0x58) = 0;
  puStack_a4 = (undefined1 *)(aiStack_80 + 0x1f);
  if ((*(char *)(local_8 + 0x88) != '\0') &&
     (puStack_a4 = (undefined1 *)(aiStack_80 + 0x1f), *(int *)(local_8 + 0x60) != 0)) {
    puStack_a4 = (undefined1 *)(aiStack_80 + 0x1f);
    cVar2 = FUN_004717d8();
    if (cVar2 != '\0') {
      FUN_00458a5c(&local_10,1);
      iVar4 = thunk_FUN_00478f4d();
      if (iVar4 == *(int *)(local_8 + 0x60)) {
        local_64 = *(undefined4 *)(local_8 + 0x60);
        local_5c = local_10;
        local_58 = local_c;
        iVar4 = FUN_0047b680();
        local_58 = local_58 + iVar4;
        local_54 = FUN_00478294(DAT_0078af30);
        local_50 = *(undefined4 *)(local_8 + 0x5c);
        FUN_00459b50(*(undefined4 *)(local_8 + 0x60),&local_84);
        local_4c.left = local_84;
        piVar5 = (int *)((int)&local_4c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        *(int *)((int)&local_4c + (uint)bVar6 * -8 + 4) = aiStack_80[(uint)bVar6 * -2];
        *piVar5 = aiStack_80[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
        piVar5[(uint)bVar6 * -2 + 1] =
             (aiStack_80 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
        (**(code **)(**(int **)(local_8 + 0x60) + 0x40))(*(int **)(local_8 + 0x60),&local_18);
        local_20.x = 0;
        local_20.y = 0;
        piVar5 = *(int **)(*(int *)(local_8 + 0x60) + 0x30);
        if (piVar5 == (int *)0x0) {
          iVar4 = *(int *)(local_8 + 0x60);
          cVar2 = FUN_00404544(iVar4,PTR_LAB_00455f20);
          if ((cVar2 != '\0') && (*(int *)(iVar4 + 400) != 0)) {
            ClientToScreen(*(HWND *)(iVar4 + 400),&local_20);
          }
        }
        else {
          (**(code **)(*piVar5 + 0x40))(piVar5,&local_20);
        }
        OffsetRect(&local_4c,local_20.x - local_18,local_20.y - local_14);
        FUN_00459cf4(*(undefined4 *)(local_8 + 0x60),&local_10,&local_8c);
        local_3c = local_8c;
        local_38 = local_88;
        FUN_00478f10(*(undefined4 *)(local_8 + 0x60),&local_94);
        FUN_00457260(local_94,&local_90);
        FUN_00405374(&local_2c,local_90);
        local_34 = 0;
        local_30 = *(undefined4 *)(local_8 + 0x74);
        local_60 = PTR_PTR_00776f84;
        local_28 = 0;
        iVar4 = FUN_0045b388(*(undefined4 *)(local_8 + 0x60),0xb030,0,&local_64);
        local_21 = iVar4 == 0;
        if (((bool)local_21) && (*(short *)(local_8 + 0x132) != 0)) {
          (**(code **)(local_8 + 0x130))
                    (*(undefined4 *)(local_8 + 0x134),&local_2c,&local_21,&local_64);
        }
        if ((local_21 == '\0') || (*(int *)(local_8 + 0x60) == 0)) {
          uVar3 = 0;
        }
        else {
          uVar3 = 1;
        }
        *(undefined1 *)(local_8 + 0x58) = uVar3;
        if ((*(char *)(local_8 + 0x58) != '\0') && (local_2c != 0)) {
          FUN_0047b7e0(local_60);
          (**(code **)(**(int **)(local_8 + 0x84) + 0x70))
                    (*(int **)(local_8 + 0x84),*(undefined1 *)(*(int *)(local_8 + 0x60) + 0x5f));
          (**(code **)(**(int **)(local_8 + 0x84) + 0xd8))
                    (*(int **)(local_8 + 0x84),local_54,local_2c,&local_74,local_28);
          OffsetRect(&local_74,local_5c,local_58);
          cVar2 = FUN_004045b4(*(undefined4 *)(local_8 + 0x84));
          if (cVar2 != '\0') {
            iVar4 = FUN_0047b840(local_2c);
            local_74.left = local_74.left - (iVar4 + 5);
            local_74.right = local_74.right - (iVar4 + 5);
          }
          FUN_00459cc8(*(undefined4 *)(local_8 + 0x60),&local_4c,&local_8c);
          *(undefined4 *)(local_8 + 100) = local_8c;
          *(undefined4 *)(local_8 + 0x68) = local_88;
          FUN_00459cc8(*(undefined4 *)(local_8 + 0x60),&local_4c.right,&local_8c);
          *(undefined4 *)(local_8 + 0x6c) = local_8c;
          *(undefined4 *)(local_8 + 0x70) = local_88;
          FUN_0045a350(*(undefined4 *)(local_8 + 0x84),local_50);
          (**(code **)(**(int **)(local_8 + 0x84) + 0xd4))
                    (*(int **)(local_8 + 0x84),&local_74,local_2c,local_28);
          FUN_0047905c();
          if (local_34 < 1) {
            FUN_0047b450(local_8,local_30,1);
          }
          else {
            FUN_0047b450(local_8,local_34,0);
          }
          goto LAB_0047bc5e;
        }
      }
    }
  }
  if (local_34 < 1) {
    FUN_0047b648(local_8);
  }
  else {
    FUN_0047b450(local_8,local_34,0);
  }
LAB_0047bc5e:
  puVar1 = puStack_a4;
  *in_FS_OFFSET = uStack_ac;
  puStack_a4 = &LAB_0047bc91;
  puStack_a8 = (undefined1 *)0x47bc7b;
  FUN_00405300(&local_94,2,puVar1);
  puStack_a8 = (undefined1 *)0x47bc89;
  FUN_00405f08(&local_64,PTR_DAT_00471284);
  return;
}

