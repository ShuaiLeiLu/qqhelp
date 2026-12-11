// rea decompile_all
// name: FUN_0050ef70
// address: 0x50ef70
// body: available
// range: 0x50ef70-0x50f3ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050ef70(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined1 param_6,int *param_7,int *param_8,int *param_9,
                 int param_10)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  byte bVar8;
  undefined1 *puVar9;
  undefined4 uVar10;
  undefined1 local_74 [8];
  undefined1 local_6c [36];
  undefined4 local_48;
  int local_44;
  int local_40;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 *local_8;
  
  bVar8 = 0;
  local_10 = *param_8;
  local_c = param_8[1];
  local_24 = *param_9;
  local_20 = param_9[1];
  local_1c = param_9[2];
  local_18 = param_9[3];
  local_8 = param_2;
  iVar2 = FUN_0056d940(param_1);
  if (iVar2 != 0) {
    iVar2 = FUN_0056d940(param_1);
    if (param_7 != (int *)0x0) {
      iVar3 = (**(code **)(*param_7 + 0x20))();
      if (local_18 <= iVar3) {
        iVar3 = (**(code **)(*param_7 + 0x2c))();
        if (((local_1c <= iVar3) && (-1 < local_24)) && (-1 < local_20)) {
          cVar1 = FUN_005606e4(iVar2,*(undefined4 *)(param_1 + 0x34));
          if (cVar1 != '\0') {
            iVar3 = *(int *)(*(int *)(iVar2 + 0x7894) + 8 + *(int *)(param_1 + 0x34) * 300);
            if (iVar3 <= param_10) {
              param_10 = iVar3 + -1;
            }
            FUN_0050df8c(param_1,local_8,param_10,param_4,param_5,param_7,&local_10,&local_24);
            local_14 = *(int *)(iVar2 + 0x7894) + *(int *)(param_1 + 0x34) * 300;
            cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(local_14 + 0x8c));
            if (cVar1 != '\0') {
              uVar10 = 1;
              iVar3 = *(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x8c) * 0x38;
              FUN_0055af0c(param_7,0,0,local_6c);
              puVar9 = local_6c;
              FUN_00407b80(local_24,local_20,local_74,puVar9,iVar3,uVar10);
              FUN_00525ecc(param_7,local_74,param_10,puVar9,iVar3,uVar10);
            }
            cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(local_14 + 0x90));
            if (cVar1 != '\0') {
              uVar10 = 1;
              iVar3 = *(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x90) * 0x38;
              FUN_0055af0c(param_7,0,0,local_6c);
              puVar9 = local_6c;
              iVar4 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x90) * 0x38);
              FUN_00407b80(local_1c - iVar4,local_20,local_74,puVar9,iVar3,uVar10);
              FUN_00525ecc(param_7,local_74,param_10,puVar9,iVar3,uVar10);
            }
            cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(local_14 + 0x94));
            if (cVar1 != '\0') {
              uVar10 = 1;
              iVar3 = *(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x94) * 0x38;
              FUN_0055af0c(param_7,0,0,local_6c);
              puVar9 = local_6c;
              iVar4 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x94) * 0x38);
              FUN_00407b80(0,local_18 - iVar4,local_74,puVar9,iVar3,uVar10);
              FUN_00525ecc(param_7,local_74,param_10,puVar9,iVar3,uVar10);
            }
            cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(local_14 + 0x98));
            if (cVar1 != '\0') {
              uVar10 = 1;
              iVar3 = *(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x98) * 0x38;
              FUN_0055af0c(param_7,0,0,local_6c);
              puVar9 = local_6c;
              iVar4 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x98) * 0x38);
              iVar4 = local_18 - iVar4;
              iVar5 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + *(int *)(local_14 + 0x98) * 0x38);
              FUN_00407b80(local_1c - iVar5,iVar4,local_74,puVar9,iVar3,uVar10);
              FUN_00525ecc(param_7,local_74,param_10,puVar9,iVar3,uVar10);
            }
            cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(param_1 + 0x30));
            if ((cVar1 == '\0') ||
               ((param_10 == 0 &&
                ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1 + 0x30) * 0x38) & 2
                 ) == 2)))) {
              cVar1 = FUN_005606e4(iVar2,*(undefined4 *)(param_1 + 0x34));
              if (cVar1 != '\0') {
                iVar3 = FUN_0043da8c(param_10,1);
                if (*(int *)(*(int *)(iVar2 + 0x7894) + *(int *)(param_1 + 0x34) * 300 + 0x40 +
                            iVar3 * 0x38) == 0) {
                  if (*(int *)(param_1 + 0x18) != 0x1fffffff) {
                    FUN_0050bef4(param_7,FUN_0050c020,*(int *)(param_1 + 0x18),0xff00ff);
                  }
                  if (*(int *)(param_1 + 0x1c) != 0) {
                    FUN_0050bef4(param_7,&LAB_0050c00c,*(int *)(param_1 + 0x1c),0xff00ff);
                  }
                  if (*(int *)(param_1 + 0x20) != 0) {
                    FUN_0050bef4(param_7,&LAB_0050bff8,*(int *)(param_1 + 0x20),0xff00ff);
                  }
                }
              }
            }
            else {
              puVar6 = local_8;
              puVar7 = &local_48;
              for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
                *puVar7 = *puVar6;
                puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
                puVar7 = puVar7 + (uint)bVar8 * -2 + 1;
              }
              local_44 = local_44 + local_10;
              local_40 = local_40 + local_c;
              FUN_00523da0(param_7,&local_24,&local_48,param_6,param_10,
                           *(int *)(iVar2 + 0x788c) + *(int *)(param_1 + 0x30) * 0x38);
              if (*(int *)(param_1 + 0x18) != 0x1fffffff) {
                FUN_0050bef4(param_7,FUN_0050c020,*(int *)(param_1 + 0x18),0xff00ff);
              }
              if (*(int *)(param_1 + 0x1c) != 0) {
                FUN_0050bef4(param_7,&LAB_0050c00c,*(int *)(param_1 + 0x1c),0xff00ff);
              }
              if (*(int *)(param_1 + 0x20) != 0) {
                FUN_0050bef4(param_7,&LAB_0050bff8,*(int *)(param_1 + 0x20),0xff00ff);
              }
            }
          }
        }
      }
    }
  }
  return;
}

