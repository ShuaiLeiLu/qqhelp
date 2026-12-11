// rea decompile_all
// name: FUN_005e4368
// address: 0x5e4368
// body: available
// range: 0x5e4368-0x5e46e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e43a1 (push 0x5e46e4 followed by fs-segment stack chaining); handler 0x5e46e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e4368(int param_1,undefined4 param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined1 *puVar3;
  char cVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  uStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  local_1c = 0;
  uVar5 = param_3 * 2 + 1;
  if (-1 < (int)uVar5) {
    uVar5 = uVar5 >> 2;
    do {
      uVar5 = uVar5 - 1;
    } while (-1 < (int)uVar5);
  }
  local_14 = (undefined1 *)((int)register0x00000010 + -0x24);
  puStack_2c = &LAB_005e46e4;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_c = param_3;
  local_8 = param_1;
  cVar4 = FUN_005e431c();
  if (cVar4 == '\0') {
    iVar2 = *(int *)(local_8 + 0xc);
    *(undefined1 *)(iVar2 + 0xb4) = 0;
    FUN_00405330(iVar2 + 0x14,s_close_005e4700);
  }
  else {
    local_10 = FUN_005e3a90(*(undefined4 *)(local_8 + 0xc));
    bVar6 = false;
    if ((local_10 / 100 == 3) && (local_10 != 0x130)) {
      if (*(int *)(*(int *)(local_8 + 0xc) + 0x90) == 0) {
        FUN_005e400c();
      }
      else {
        piVar1 = (int *)(*(int *)(local_8 + 4) + 0x130);
        *piVar1 = *piVar1 + 1;
        FUN_00405374(&local_18,*(undefined4 *)(*(int *)(local_8 + 0xc) + 0x90));
        FUN_00405374(&local_1c,*(undefined4 *)(*(int *)(local_8 + 8) + 0xd0));
        piVar1 = *(int **)(local_8 + 4);
        cVar4 = (**(code **)(*piVar1 + 0xb4))(piVar1,&local_18,&local_1c,piVar1[0x4c]);
        if (cVar4 == '\0') {
          FUN_005e400c();
        }
        else {
          iVar2 = *(int *)(local_8 + 4);
          if ((*(char *)(iVar2 + 0x138) == '\0') ||
             (*(int *)(iVar2 + 0x134) <= *(int *)(iVar2 + 0x130))) {
            FUN_00405330(*(int *)(local_8 + 0xc) + 0x90,local_18);
          }
          else {
            FUN_00405330(*(int *)(local_8 + 8) + 0xcc,local_18);
            if (((local_10 == 0x12e) && ((*(byte *)(*(int *)(local_8 + 4) + 0x139) & 0x40) != 0)) ||
               (local_10 == 0x12f)) {
              iVar2 = *(int *)(local_8 + 8);
              *(undefined4 *)(iVar2 + 0xd4) = 0;
              FUN_00405330(iVar2 + 0xd0,&DAT_005e4710);
            }
            else {
              FUN_00405330(*(int *)(local_8 + 8) + 0xd0,local_1c);
            }
            FUN_004052dc(*(int *)(local_8 + 8) + 0xc4);
          }
          cVar4 = (**(code **)(**(int **)(local_8 + 4) + 100))();
          if (cVar4 != '\0') {
            FUN_005e424c();
          }
        }
      }
    }
    else {
      if (local_10 / 100 != 2) {
        if (local_10 == 0x65) {
          *(undefined1 *)(*(int *)(local_8 + 0xc) + 0xb4) = 1;
          goto LAB_005e46c9;
        }
        if (local_10 == 0x191) {
          piVar1 = *(int **)(local_8 + 4);
          if ((piVar1[0x47] <= piVar1[0x42]) ||
             (cVar4 = (**(code **)(*piVar1 + 0xac))
                                (piVar1,*(undefined4 *)(local_8 + 8),*(undefined4 *)(local_8 + 0xc))
             , cVar4 == '\0')) {
            piVar1 = *(int **)(*(int *)(local_8 + 8) + 0xc0);
            if (piVar1 != (int *)0x0) {
              (**(code **)(*piVar1 + 0x20))();
            }
            FUN_005e400c();
            goto LAB_005e46c9;
          }
          bVar6 = (*(byte *)(*(int *)(local_8 + 4) + 0x139) & 1) != 0;
        }
        else {
          if (local_10 != 0x197) {
            FUN_005e400c();
            goto LAB_005e46c9;
          }
          piVar1 = *(int **)(local_8 + 4);
          if ((piVar1[0x47] <= piVar1[0x43]) ||
             (cVar4 = (**(code **)(*piVar1 + 0xb0))
                                (piVar1,*(undefined4 *)(local_8 + 8),*(undefined4 *)(local_8 + 0xc))
             , cVar4 == '\0')) {
            piVar1 = *(int **)(*(int *)(*(int *)(local_8 + 4) + 0x144) + 4);
            if (piVar1 != (int *)0x0) {
              (**(code **)(*piVar1 + 0x20))();
            }
            FUN_005e400c();
            goto LAB_005e46c9;
          }
          bVar6 = (*(byte *)(*(int *)(local_8 + 4) + 0x139) & 1) != 0;
        }
      }
      if (bVar6) {
        FUN_005e424c();
      }
      else {
        cVar4 = FUN_0059a348(*(undefined4 *)(*(int *)(local_8 + 8) + 0xd0),&LAB_005e471c);
        if (((cVar4 == '\0') &&
            (cVar4 = FUN_0059a348(*(undefined4 *)(*(int *)(local_8 + 8) + 0xc4),&LAB_005e471c),
            cVar4 == '\0')) && (local_10 != 0xcc)) {
          FUN_005e1d20(*(undefined4 *)(local_8 + 4),*(undefined4 *)(local_8 + 8),
                       *(undefined4 *)(local_8 + 0xc));
        }
        else {
          FUN_005e424c();
        }
      }
    }
  }
LAB_005e46c9:
  puVar3 = uStack_28;
  *in_FS_OFFSET = uStack_30;
  uStack_28 = &LAB_005e46eb;
  puStack_2c = (undefined1 *)0x5e46e3;
  FUN_00405300(&local_1c,2,puVar3);
  return;
}

