// rea decompile_all
// name: FUN_005a0ee0
// address: 0x5a0ee0
// body: available
// range: 0x5a0ee0-0x5a10f5 inclusive
// range: 0x5a111a-0x5a112f inclusive
// range: 0x5a1137-0x5a1151 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0eff (push 0x5a1152 followed by fs-segment stack chaining); handler 0x5a1152 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0f1f (push 0x5a1130 followed by fs-segment stack chaining); handler 0x5a1130 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0fba (push 0x5a1113 followed by fs-segment stack chaining); handler 0x5a1113 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0fe6 (push 0x5a10f6 followed by fs-segment stack chaining); handler 0x5a10f6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005a111a) */

void FUN_005a0ee0(void)

{
  undefined1 *puVar1;
  char cVar2;
  DWORD dwErrCode;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  int in_stack_00000004;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  int *piStack_4c;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  int local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_005a1152;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = 0x3c00;
  puStack_3c = (undefined1 *)0x5a0f11;
  local_14 = (int *)FUN_00402ee0(0x3c00);
  puStack_40 = &LAB_005a1130;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  do {
    piStack_4c = local_14;
    uStack_50 = 0x5a0f30;
    dwErrCode = (*DAT_0077f7c4)();
    if (dwErrCode == 0) {
      if (local_8 != 0) {
        cVar2 = FUN_0059ab0c(5,1);
        if (cVar2 == '\0') {
          local_c = (int *)0x0;
        }
        else {
          local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
        }
        piStack_4c = (int *)&LAB_005a1113;
        uStack_50 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_50;
        if (local_c != (int *)0x0) {
          puStack_54 = (undefined1 *)in_stack_00000004;
          puStack_58 = (undefined1 *)0x5a0fcf;
          FUN_005a0dc0(local_c);
        }
        puStack_54 = (undefined1 *)0x5a0fdb;
        (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x20))();
        puStack_58 = &LAB_005a10f6;
        uStack_5c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_5c;
        local_10 = local_14;
        puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
        do {
          local_18 = local_10 + 0x6b;
          do {
            FUN_0040554c(&local_1c,local_18 + 1,0x10);
            bVar4 = local_1c == 0;
            if ((bVar4) || (FUN_004056e8(local_1c,s_0_0_0_0_005a1168), bVar4)) {
LAB_005a10bc:
              local_18 = (int *)*local_18;
            }
            else {
              if ((local_c == (int *)0x0) ||
                 (iVar3 = (**(code **)(*local_c + 0x54))(local_c,local_1c), iVar3 == -1)) {
                FUN_0040554c(&local_20,local_18 + 5,0x10);
                iVar3 = FUN_005a2e28(PTR_PTR_005a2994,1,*(undefined4 *)(in_stack_00000004 + -8),
                                     local_20,local_1c);
                FUN_0040554c(iVar3 + 0x1c,local_10 + 0x43,0x84);
                FUN_0040554c(iVar3 + 0x20,local_10 + 2,0x104);
                FUN_0040554c(iVar3 + 0x14,local_10 + 2,0x104);
                *(int *)(iVar3 + 0x18) = local_10[0x67];
                goto LAB_005a10bc;
              }
              local_18 = (int *)*local_18;
            }
            puVar1 = puStack_54;
          } while (local_18 != (int *)0x0);
          local_10 = (int *)*local_10;
          if (local_10 == (int *)0x0) {
            *in_FS_OFFSET = uStack_5c;
            puStack_54 = &LAB_005a10fd;
            iVar3 = **(int **)(in_stack_00000004 + -8);
            puStack_58 = (undefined1 *)0x5a10f5;
            (**(code **)(iVar3 + 0x24))(*(int **)(in_stack_00000004 + -8),iVar3,puVar1);
            return;
          }
        } while( true );
      }
      FUN_00404cfc();
LAB_005a1137:
      puVar1 = puStack_30;
      *in_FS_OFFSET = uStack_38;
      puStack_30 = &LAB_005a1159;
      puStack_34 = (undefined1 *)0x5a1151;
      FUN_00405300(&local_20,2,puVar1);
      return;
    }
    if (dwErrCode == 0x32) {
LAB_005a0f5a:
      FUN_00404cfc();
      goto LAB_005a1137;
    }
    if (dwErrCode == 0x6f) {
      FUN_00402f30(&local_14,local_8);
    }
    else {
      if (dwErrCode == 0xe8) goto LAB_005a0f5a;
      piStack_4c = (int *)0x5a0f77;
      SetLastError(dwErrCode);
      FUN_00597568();
    }
  } while( true );
}

