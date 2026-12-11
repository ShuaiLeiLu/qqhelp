// rea decompile_all
// name: FUN_0053cc94
// address: 0x53cc94
// body: available
// range: 0x53cc94-0x53cfc9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53ccb8 (push 0x53cfca followed by fs-segment stack chaining); handler 0x53cfca lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053cc94(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  UINT item;
  BOOL BVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar10;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_48;
  tagMENUITEMINFOA local_44;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  local_48 = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_5c = &LAB_0053cfca;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  local_8 = param_2;
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if (*(char *)(iVar3 + 0x58) != '\0') {
    if (*(short *)(local_8 + 10) == 0) {
      *PTR_PTR_007871ec = 0;
    }
    else {
      EnableMenuItem(*(HMENU *)(local_8 + 4),0xf000,1);
    }
    iVar3 = *(int *)(*(int *)(param_1 + 0x264) + 600);
    if (iVar3 != 0) {
      iVar3 = FUN_0046c608(iVar3);
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        iVar4 = FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600),iVar3);
        if ((*(uint *)(iVar4 + 0xc) & 0x200) == 0x200) {
          FUN_0046c848(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600),iVar3);
        }
      }
    }
    if ((((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
         (iVar3 = FUN_0047474c(*(int *)(param_1 + 0x264)), 0 < iVar3)) &&
        (*(int *)(*(int *)(param_1 + 0x264) + 600) != 0)) &&
       (iVar3 = FUN_0046ab5c(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600)),
       iVar3 == *(int *)(local_8 + 4))) {
      iVar3 = FUN_0046c608(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600));
      if (-1 < iVar3 + -1) {
        iVar4 = 0;
        do {
          piVar5 = (int *)FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600),iVar4);
          (**(code **)(*piVar5 + 0x40))();
          iVar4 = iVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      for (item = GetMenuItemCount(*(HMENU *)(local_8 + 4)); -1 < (int)item; item = item - 1) {
        cVar2 = FUN_0053cc5c(item,&local_10,&local_14,0x400);
        if (cVar2 == '\0') {
          local_44.cbSize = 0x30;
          local_44.fMask = 0x121;
          BVar6 = GetMenuItemInfoA(*(HMENU *)(local_8 + 4),item,-1,&local_44);
          if (((BVar6 != 0) && (local_44.dwItemData == 0)) && ((local_44.fType & 0x800) == 0x800)) {
            RemoveMenu(*(HMENU *)(local_8 + 4),item,0x400);
          }
        }
        else {
          RemoveMenu(*(HMENU *)(local_8 + 4),item,0x400);
        }
      }
      uVar8 = *(undefined4 *)(*(int *)(param_1 + 0x264) + 600);
      iVar3 = FUN_0046c608(uVar8);
      uVar10 = iVar3 == 1;
      iVar3 = FUN_0046c618(uVar8);
      FUN_004056e8(*(undefined4 *)(iVar3 + 0x30),&DAT_0053cfe0);
      if (!(bool)uVar10) {
        local_c = FUN_0046a51c(PTR_PTR_00468ff0,1,param_1);
        FUN_0046c470(local_c,&DAT_0053cfe0);
        FUN_0046c984(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600),local_c);
      }
      iVar3 = FUN_0047474c(*(undefined4 *)(param_1 + 0x264));
      if (-1 < iVar3 + -1) {
        iVar4 = 0;
        do {
          iVar7 = FUN_00474798(*(undefined4 *)(param_1 + 0x264),iVar4);
          if (*(char *)(iVar7 + 0x57) != '\0') {
            local_c = FUN_0046a51c(PTR_PTR_00468ff0,1,param_1);
            uVar8 = FUN_00474798(*(undefined4 *)(param_1 + 0x264),iVar4);
            FUN_0045a1b0(uVar8,&local_48);
            FUN_0046c470(local_c,local_48);
            *(int *)(local_c + 0x8c) = param_1;
            *(undefined1 **)(local_c + 0x88) = &LAB_0053d6a0;
            *(int *)(local_c + 0xc) = iVar4;
            iVar7 = FUN_00474798(*(undefined4 *)(param_1 + 0x264),iVar4);
            iVar9 = FUN_00474718(*(undefined4 *)(param_1 + 0x264));
            if (iVar7 == iVar9) {
              FUN_0046c4e0(local_c,1);
            }
            *(uint *)(local_c + 0xc) = *(uint *)(local_c + 0xc) | 0x200;
            FUN_0046c984(*(undefined4 *)(*(int *)(param_1 + 0x264) + 600),local_c);
          }
          iVar4 = iVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      *(undefined4 *)(local_8 + 0xc) = 0;
    }
    else {
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),local_8);
    }
  }
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_0053cfd1;
  puStack_5c = (undefined1 *)0x53cfbc;
  FUN_004052dc(&local_48,uStack_60,puVar1);
  puStack_5c = (undefined1 *)0x53cfc9;
  FUN_00405300(&local_14,2);
  return;
}

