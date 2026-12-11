// rea decompile_all
// name: FUN_00688244
// address: 0x688244
// body: available
// range: 0x688244-0x688482 inclusive
// range: 0x68848a-0x6884a4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x688263 (push 0x6884a5 followed by fs-segment stack chaining); handler 0x6884a5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6882b6 (push 0x688483 followed by fs-segment stack chaining); handler 0x688483 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00688244(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  HWND hWnd;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_bc [128];
  LPCSTR lpText;
  undefined4 uVar7;
  LPCSTR lpCaption;
  UINT uType;
  undefined1 *puVar8;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = auStackY_bc + 0xb8;
  puVar8 = auStackY_bc + 0xb8;
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_006884a5;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uType = 0x40144;
  lpCaption = &DAT_006884b4;
  lpText = &DAT_006884bc;
  local_8 = param_1;
  hWnd = (HWND)FUN_00460b1c(param_1);
  iVar4 = MessageBoxA(hWnd,lpText,lpCaption,uType);
  puVar2 = puStack_24;
  if (iVar4 == 7) {
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = &LAB_006884ac;
    puStack_28 = (undefined1 *)0x6884a4;
    FUN_00405300(&local_14,2,puVar2);
    return;
  }
  (**(code **)(**(int **)(local_8 + 0x310) + 100))(*(int **)(local_8 + 0x310),0);
  local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_bc + 0x84;
  iVar4 = FUN_00496560(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c));
  if (-1 < iVar4 + -1) {
    iVar6 = 0;
    do {
      FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar6);
      cVar3 = FUN_00495eec();
      if (cVar3 != '\0') {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar6);
        uVar1 = *(undefined4 *)**(undefined4 **)(iVar5 + 0xc);
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar6);
        if (*(char *)(*(int *)(iVar5 + 0xc) + 4) == '\0') {
          iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar6);
          if (*(char *)(**(int **)(iVar5 + 0xc) + 100) == '\0') {
            FUN_0040d0a8(uVar1,&local_10);
            (**(code **)(*local_c + 0x38))(local_c,local_10);
          }
          else {
            iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar6);
            FUN_0070ba98(*(undefined4 *)PTR_DAT_0078692c,uVar1,
                         *(undefined4 *)(*(int *)(iVar5 + 0xc) + 8));
          }
        }
      }
      iVar6 = iVar6 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = FUN_00496560(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c));
  iVar4 = iVar4 + -1;
  if (-1 < iVar4) {
    do {
      FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar4);
      cVar3 = FUN_00495eec();
      if (cVar3 != '\0') {
        FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),iVar4);
        FUN_00495eb4();
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  iVar4 = (**(code **)(*local_c + 0x14))();
  if (0 < iVar4) {
    FUN_0042a4a4(local_c,&local_14);
    FUN_00704bf8(*(undefined4 *)PTR_DAT_0078692c,local_14);
  }
  *in_FS_OFFSET = uVar7;
  FUN_004043ac(local_c,uVar7,puVar8);
  FUN_006884dc(local_8,local_8);
  (**(code **)(**(int **)(local_8 + 0x310) + 100))(*(int **)(local_8 + 0x310),1);
  FUN_0072bc60(*(undefined4 *)PTR_DAT_0078692c,0);
  *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x657) = 0;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x338),0);
  return;
}

