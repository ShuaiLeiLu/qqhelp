// rea decompile_all
// name: FUN_004408c4
// address: 0x4408c4
// body: available
// range: 0x4408c4-0x440b04 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4408f4 (push 0x440b05 followed by fs-segment stack chaining); handler 0x440b05 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004408c4(int param_1,LPSTR param_2,undefined4 param_3,HGLOBAL param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  char cVar2;
  LPVOID pvVar3;
  int iVar4;
  undefined4 uVar5;
  BOOL BVar6;
  SIZE_T dwBytes;
  HGLOBAL pvVar7;
  PDEVMODEA pDevModeOutput;
  LONG LVar8;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar10;
  undefined4 uStack_e0;
  undefined1 *puStack_dc;
  undefined1 *puStack_d8;
  LPSTR local_c8;
  undefined1 local_c4;
  undefined4 local_c0;
  undefined1 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  _devicemodeA local_b0;
  int *local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_d8 = (&local_b0)[1].dmDeviceName + 0x10;
  local_b4 = 0;
  local_b8 = 0;
  puStack_dc = &LAB_00440b05;
  uStack_e0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_e0;
  local_c = param_3;
  local_8 = param_2;
  FUN_0044072c(param_1,0);
  pvVar7 = *(HGLOBAL *)(param_1 + 0x28);
  if (param_4 != pvVar7) {
    if (pvVar7 != (HGLOBAL)0x0) {
      GlobalUnlock(pvVar7);
      GlobalFree(*(HGLOBAL *)(param_1 + 0x28));
      *(undefined4 *)(param_1 + 0x24) = 0;
    }
    *(HGLOBAL *)(param_1 + 0x28) = param_4;
  }
  if (*(HGLOBAL *)(param_1 + 0x28) != (HGLOBAL)0x0) {
    pvVar3 = GlobalLock(*(HGLOBAL *)(param_1 + 0x28));
    *(LPVOID *)(param_1 + 0x24) = pvVar3;
    FUN_00440888(param_1,*(undefined4 *)((int)pvVar3 + 0x28));
  }
  FUN_00441028(param_1);
  if (*(HANDLE *)(param_1 + 0x2c) != (HANDLE)0x0) {
    ClosePrinter(*(HANDLE *)(param_1 + 0x2c));
    *(undefined4 *)(param_1 + 0x2c) = 0;
  }
  FUN_00440600(param_1,0);
  local_10 = -1;
  local_14 = (int *)FUN_00440b9c(param_1);
  iVar4 = (**(code **)(*local_14 + 0x14))();
  if (-1 < iVar4 + -1) {
    iVar9 = 0;
    do {
      uVar5 = (**(code **)(*local_14 + 0x18))(local_14,iVar9,*local_14,param_5);
      cVar2 = FUN_0044030c(uVar5,local_c,local_8);
      if (cVar2 != '\0') {
        iVar4 = (**(code **)(*local_14 + 0x18))(local_14,iVar9);
        FUN_004054d4(iVar4 + 0xc,param_5);
        local_10 = iVar9;
        break;
      }
      iVar9 = iVar9 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  if (local_10 == -1) {
    local_10 = (**(code **)(**(int **)(param_1 + 0x10) + 0x14))();
    uVar5 = FUN_004402ac(PTR_DAT_0044022c,1,local_c,param_5,local_8);
    puVar10 = &local_b4;
    FUN_004077e0(PTR_PTR_00786774,&local_b8);
    local_c8 = local_8;
    local_c4 = 6;
    local_c0 = param_5;
    local_bc = 6;
    FUN_0040e878(local_b8,&local_c8,1,puVar10);
    (**(code **)(**(int **)(param_1 + 0x10) + 0x3c))(*(int **)(param_1 + 0x10),local_b4,uVar5);
  }
  *(int *)(param_1 + 0x14) = local_10;
  BVar6 = OpenPrinterA(local_8,(LPHANDLE)(param_1 + 0x2c),(LPPRINTER_DEFAULTSA)0x0);
  if (BVar6 != 0) {
    if (*(int *)(param_1 + 0x28) == 0) {
      dwBytes = DocumentPropertiesA((HWND)0x0,*(HANDLE *)(param_1 + 0x2c),local_8,&local_b0,
                                    &local_b0,0);
      pvVar7 = GlobalAlloc(0x42,dwBytes);
      *(HGLOBAL *)(param_1 + 0x28) = pvVar7;
      if (pvVar7 != (HGLOBAL)0x0) {
        pDevModeOutput = GlobalLock(pvVar7);
        *(PDEVMODEA *)(param_1 + 0x24) = pDevModeOutput;
        LVar8 = DocumentPropertiesA((HWND)0x0,*(HANDLE *)(param_1 + 0x2c),local_8,pDevModeOutput,
                                    pDevModeOutput,2);
        if (LVar8 < 0) {
          GlobalUnlock(*(HGLOBAL *)(param_1 + 0x28));
          GlobalFree(*(HGLOBAL *)(param_1 + 0x28));
          *(undefined4 *)(param_1 + 0x28) = 0;
          *(undefined4 *)(param_1 + 0x24) = 0;
        }
      }
    }
    if (*(int *)(param_1 + 0x28) != 0) {
      FUN_00440888(param_1,*(undefined4 *)(*(int *)(param_1 + 0x24) + 0x28));
    }
  }
  puVar1 = puStack_d8;
  *in_FS_OFFSET = uStack_e0;
  puStack_d8 = &LAB_00440b0c;
  puStack_dc = (undefined1 *)0x440b04;
  FUN_00405300(&local_b8,2,puVar1);
  return;
}

