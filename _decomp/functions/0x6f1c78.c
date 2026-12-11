// rea decompile_all
// name: FUN_006f1c78
// address: 0x6f1c78
// body: available
// range: 0x6f1c78-0x6f1e1a inclusive
// range: 0x6f1e25-0x6f1e4d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1c9c (push 0x6f1e4e followed by fs-segment stack chaining); handler 0x6f1e4e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1caa (push 0x6f1e1b followed by fs-segment stack chaining); handler 0x6f1e1b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f1c78(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_20 = (undefined1 *)0x6f1c91;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_24 = &LAB_006f1e4e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_30 = &LAB_006f1e1b;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_1 + 0x124);
  if ((local_8 != (int *)0x0) &&
     ((**(code **)(*local_8 + 0x24))(local_8,&DAT_006f1e60,&local_c), local_c != 0)) {
    (**(code **)(*local_8 + 0x24))(local_8,&DAT_006f1e60,&local_10);
    iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_itemId_006f1e6c);
    if (iVar3 == 0x16761) {
      FUN_00405330(param_1 + 0x124,&DAT_006f1e84);
    }
    else if (iVar3 == 0x16762) {
      FUN_00405330(param_1 + 0x124,&DAT_006f1e94);
    }
    else if (iVar3 == 0x16763) {
      FUN_00405330(param_1 + 0x124,&LAB_006f1ea8);
    }
    else if (iVar3 == 0x16764) {
      FUN_00405330(param_1 + 0x124,&DAT_006f1eb8);
    }
  }
  if ((*(int *)(param_1 + 0x124) != 0) &&
     (cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_DAT_006f1ec4), cVar2 != '\0'))
  {
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OnlyXianHuang_006f1edc);
    if ((cVar2 == '\0') &&
       (cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OnlyTuDiGong_006f1efc),
       cVar2 == '\0')) {
      FUN_006f14b4(param_1);
    }
    else {
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OnlyXianHuang_006f1edc);
      bVar4 = cVar2 == '\0';
      if ((!bVar4) && (FUN_004056e8(*(undefined4 *)(param_1 + 0x124),&DAT_006f1eb8), bVar4)) {
        FUN_006f14b4(param_1);
      }
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OnlyTuDiGong_006f1efc);
      bVar4 = cVar2 == '\0';
      if ((!bVar4) && (FUN_004056e8(*(undefined4 *)(param_1 + 0x124),&DAT_006f1e94), bVar4)) {
        FUN_006f14b4(param_1);
      }
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x6f1e2d;
  FUN_00407300(&local_8,uStack_34,puVar1);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_006f1e55;
  puStack_24 = (undefined1 *)0x6f1e4d;
  FUN_00405f54(&local_10,PTR_DAT_005e53f8,3);
  return;
}

