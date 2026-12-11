// rea decompile_all
// name: FUN_00698f2c
// address: 0x698f2c
// body: available
// range: 0x698f2c-0x699032 inclusive
// range: 0x69903d-0x69905d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x698f48 (push 0x69905e followed by fs-segment stack chaining); handler 0x69905e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x698f5a (push 0x699033 followed by fs-segment stack chaining); handler 0x699033 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00698f2c(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_1c;
  int *local_18;
  int *local_14;
  int local_10;
  undefined3 uStack_c;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = (int *)0x0;
  local_18 = (int *)0x0;
  local_1c = (int *)0x0;
  puStack_30 = &LAB_0069905e;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  _uStack_c = 0;
  puStack_3c = &LAB_00699033;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = param_2;
  if (*(int *)PTR_DAT_00786530 == 0) {
    *in_FS_OFFSET = uStack_40;
    puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AnimalsSaleLock_00699074,&local_10);
    if (local_10 == 0) {
      *in_FS_OFFSET = uStack_40;
    }
    else {
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AnimalsSaleLock_00699074,&local_14);
      iVar1 = (**(code **)(*local_14 + 0x90))();
      iVar1 = *(int *)(iVar1 + 8);
      if (-1 < iVar1 + -1) {
        iVar4 = 0;
        do {
          (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AnimalsSaleLock_00699074,&local_1c);
          uVar2 = (**(code **)(*local_1c + 0x90))();
          FUN_005ecadc(uVar2,iVar4,&local_18);
          iVar3 = (**(code **)(*local_18 + 0x34))(local_18,&DAT_00699098);
          if (local_8 >> 0x1f == extraout_EDX && local_8 == iVar3) {
            _uStack_c = CONCAT13(1,uStack_c);
            *in_FS_OFFSET = uStack_40;
            goto LAB_0069903d;
          }
          iVar4 = iVar4 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      *in_FS_OFFSET = uStack_40;
    }
  }
LAB_0069903d:
  *in_FS_OFFSET = local_34;
  puStack_2c = &LAB_00699065;
  puStack_30 = (undefined1 *)0x69905d;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,4);
  return;
}

