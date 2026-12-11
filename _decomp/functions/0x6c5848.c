// rea decompile_all
// name: FUN_006c5848
// address: 0x6c5848
// body: available
// range: 0x6c5848-0x6c59e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c5863 (push 0x6c59e8 followed by fs-segment stack chaining); handler 0x6c59e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c5848(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  HWND hWnd;
  int iVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  LPCSTR lpText;
  LPCSTR lpCaption;
  UINT uType;
  undefined4 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = &LAB_006c59e8;
  puStack_30 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_30;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_1;
  if (*(int *)PTR_DAT_0078762c != 0) {
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x330),*(undefined4 *)PTR_DAT_0078762c);
    puVar2 = puStack_28;
  }
  puStack_28 = puVar2;
  FUN_0045a1b0(*(undefined4 *)(local_8 + 0x330),&local_10);
  if (local_10 != 0) {
    uType = 0x40121;
    lpCaption = &DAT_006c59f8;
    lpText = &DAT_006c5a00;
    hWnd = (HWND)FUN_00460b1c(local_8);
    iVar3 = MessageBoxA(hWnd,lpText,lpCaption,uType);
    if (iVar3 == 1) {
      iVar3 = (**(code **)(**(int **)(*(int *)(local_8 + 0x330) + 0x23c) + 0x14))();
      iVar3 = iVar3 + -1;
      uVar4 = iVar3 == 0;
      if (-1 < iVar3) {
        do {
          piVar1 = *(int **)(*(int *)(local_8 + 0x330) + 0x23c);
          (**(code **)(*piVar1 + 0xc))(piVar1,iVar3,&local_14);
          puStack_2c = (undefined1 *)0x6c5909;
          FUN_0040ca88(local_14,&local_c);
          puStack_2c = (undefined1 *)0x1;
          puStack_30 = &local_18;
          FUN_00582b5c(local_c,&LAB_006c5a30,&DAT_006c5a24);
          FUN_00405374(&local_c,local_18);
          FUN_004056e8(*(undefined4 *)PTR_DAT_0078762c,local_c);
          if ((bool)uVar4) {
            FUN_004055e8(&local_1c,*(undefined4 *)PTR_DAT_00786f54,*(undefined4 *)PTR_DAT_0078762c);
            FUN_006e5bd0(PTR_DAT_006cc700,local_1c);
            FUN_00477644(local_8);
            FUN_006c57a8(*(undefined4 *)PTR_DAT_0078762c);
            FUN_006c6f40(local_8);
            (**(code **)(**(int **)(local_8 + 0x330) + 0xe4))();
            FUN_0045a1e0(*(undefined4 *)(local_8 + 0x330),0);
            FUN_0045a1e0(*(undefined4 *)(local_8 + 0x308),0);
            break;
          }
          iVar3 = iVar3 + -1;
          uVar4 = iVar3 == -1;
        } while (!(bool)uVar4);
      }
    }
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_006c59ef;
  puStack_2c = (undefined1 *)0x6c59d7;
  FUN_00405300(&local_1c,3,puVar2);
  puStack_2c = (undefined1 *)0x6c59df;
  FUN_004052dc(&local_10);
  puStack_2c = (undefined1 *)0x6c59e7;
  FUN_004052dc(&local_c);
  return;
}

