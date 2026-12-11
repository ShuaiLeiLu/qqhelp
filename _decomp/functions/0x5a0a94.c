// rea decompile_all
// name: FUN_005a0a94
// address: 0x5a0a94
// body: available
// range: 0x5a0a94-0x5a0d4a inclusive
// range: 0x5a0d6f-0x5a0d84 inclusive
// range: 0x5a0d8c-0x5a0dae inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0ab6 (push 0x5a0daf followed by fs-segment stack chaining); handler 0x5a0daf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0ada (push 0x5a0d85 followed by fs-segment stack chaining); handler 0x5a0d85 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0b72 (push 0x5a0d68 followed by fs-segment stack chaining); handler 0x5a0d68 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0b8b (push 0x5a0d4b followed by fs-segment stack chaining); handler 0x5a0d4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005a0d6f) */

void FUN_005a0a94(void)

{
  undefined1 *puVar1;
  char cVar2;
  DWORD dwErrCode;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined1 local_5;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_3c = &LAB_005a0daf;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_5 = 1;
  local_c = 0x3c00;
  puStack_44 = (undefined1 *)0x5a0acc;
  local_14 = FUN_00402ee0(0x3c00);
  puStack_48 = &LAB_005a0d85;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    while( true ) {
      puStack_54 = (undefined1 *)local_14;
      uStack_58 = 0;
      puStack_5c = (undefined1 *)0xe;
      puStack_60 = (undefined1 *)0x0;
      uStack_64 = 0x5a0af1;
      dwErrCode = (*DAT_0077f7c8)();
      if (0x6f < (int)dwErrCode) break;
      if (dwErrCode != 0x6f) {
        if (dwErrCode == 0) {
          if (local_c != 0) {
            local_24 = 0;
            puStack_54 = &LAB_005a0d68;
            uStack_58 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_58;
            puStack_5c = (undefined1 *)0x5a0b80;
            (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x20))();
            puStack_60 = &LAB_005a0d4b;
            uStack_64 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_64;
            local_10 = local_14;
            puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
            do {
              if ((*(int *)(local_10 + 0x40) != 0x18) && ((*(byte *)(local_10 + 0x38) & 8) == 0)) {
                for (local_18 = *(int *)(local_10 + 0x10); local_18 != 0;
                    local_18 = *(int *)(local_18 + 8)) {
                  if (*(int *)(local_18 + 0x1c) == 4) {
                    iVar3 = 0;
                    if (**(short **)(local_18 + 0xc) == 2) {
                      FUN_0059f2a8(*(undefined4 *)(in_stack_00000004 + -4),
                                   *(int *)(local_18 + 0xc) + 4,0,&local_1c);
                      cVar2 = FUN_0059ab0c(6,0);
                      if (cVar2 == '\0') {
                        if (local_24 == 0) {
                          local_24 = FUN_0040437c(PTR_PTR_00426744,1);
                          FUN_005a095c(local_24);
                        }
                        FUN_0042a880(local_24,local_1c,&local_20);
                      }
                      else {
                        FUN_005a0924(*(undefined1 *)(local_18 + 0x2c),&local_20);
                      }
                      iVar3 = FUN_005a2e28(PTR_PTR_005a2994,1,
                                           *(undefined4 *)(in_stack_00000004 + -8),local_20,local_1c
                                          );
                      *(undefined4 *)(iVar3 + 0x18) = *(undefined4 *)(local_10 + 4);
                    }
                    else if (**(short **)(local_18 + 0xc) == 0x17) {
                      FUN_0059f2a8(*(undefined4 *)(in_stack_00000004 + -4),
                                   *(int *)(local_18 + 0xc) + 8,1,&local_28);
                      iVar3 = FUN_005a2e88(PTR_PTR_005a2a60,1,
                                           *(undefined4 *)(in_stack_00000004 + -8),local_28);
                      cVar2 = FUN_0059ab0c(5,2);
                      if ((cVar2 != '\0') || (cVar2 = FUN_0059ab0c(5,1), cVar2 != '\0')) {
                        *(undefined4 *)(iVar3 + 0x18) = *(undefined4 *)(local_10 + 0x48);
                      }
                    }
                    if (iVar3 != 0) {
                      FUN_00405504(iVar3 + 0x1c,*(undefined4 *)(local_10 + 0x24));
                      FUN_00405504(iVar3 + 0x20,*(undefined4 *)(local_10 + 0x28));
                      FUN_004054d4(iVar3 + 0x14,*(undefined4 *)(local_10 + 0xc));
                    }
                  }
                }
              }
              puVar1 = puStack_5c;
              local_10 = *(int *)(local_10 + 8);
            } while (local_10 != 0);
            *in_FS_OFFSET = uStack_64;
            puStack_5c = &LAB_005a0d52;
            iVar3 = **(int **)(in_stack_00000004 + -8);
            puStack_60 = (undefined1 *)0x5a0d4a;
            (**(code **)(iVar3 + 0x24))(*(int **)(in_stack_00000004 + -8),iVar3,puVar1);
            return;
          }
          FUN_00404cfc();
        }
        else {
          if (dwErrCode != 0x32) goto LAB_005a0b4d;
          local_5 = 0;
          FUN_00404cfc();
        }
        goto LAB_005a0d8c;
      }
      FUN_00402f30(&local_14,local_c);
    }
    if ((dwErrCode == 0xe8) || (dwErrCode == 0x4cc)) break;
LAB_005a0b4d:
    puStack_54 = (undefined1 *)0x5a0b53;
    SetLastError(dwErrCode);
    FUN_00597568();
  }
  FUN_00404cfc();
LAB_005a0d8c:
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_005a0db6;
  puStack_3c = (undefined1 *)0x5a0da1;
  FUN_004052dc(&local_28,uStack_40,puVar1);
  puStack_3c = (undefined1 *)0x5a0dae;
  FUN_00405300(&local_20,2);
  return;
}

