// rea decompile_all
// name: FUN_004ef750
// address: 0x4ef750
// body: available
// range: 0x4ef750-0x4ef8a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ef750(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,char param_5)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  HWND pHVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 uVar7;
  undefined1 *puVar8;
  tagRECT *ptVar9;
  UINT UVar10;
  undefined1 local_30 [8];
  tagRECT local_28;
  tagRECT local_18;
  undefined4 local_8;
  
  local_8 = param_3;
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x6c),1);
  if (cVar1 == '\0') {
    *param_4 = 1;
  }
  else {
    uVar2 = FUN_0056d954(*(undefined4 *)(param_1 + 0x6c));
    iVar3 = *(int *)(param_1 + 0x6c);
    *(undefined1 *)(iVar3 + 0x28) = uVar2;
    if (param_5 == '\0') {
      cVar1 = FUN_0056d954(iVar3);
      if (cVar1 == '\0') {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        (**(code **)(**(int **)(iVar3 + 0xc) + 8))
                  (*(int **)(iVar3 + 0xc),*(undefined4 *)(param_2 + 0x68));
        if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) != '\0') {
          FUN_004f03c4(param_1);
        }
        ptVar9 = &local_18;
        pHVar4 = (HWND)FUN_00460b1c(param_2);
        GetClientRect(pHVar4,ptVar9);
        ptVar9 = &local_28;
        pHVar4 = (HWND)FUN_00460b1c(param_2);
        GetWindowRect(pHVar4,ptVar9);
        UVar10 = 2;
        ptVar9 = &local_28;
        pHVar4 = (HWND)FUN_00460b1c(param_2);
        MapWindowPoints((HWND)0x0,pHVar4,(LPPOINT)ptVar9,UVar10);
        FUN_00407c24(&local_18,-local_28.left,-local_28.top);
        uVar6 = local_8;
        uVar5 = FUN_00436ed0(*(undefined4 *)(param_2 + 0x220));
        FUN_004ef3d0(param_2,*(undefined4 *)(param_1 + 0x6c),&local_18,uVar5,uVar6);
        FUN_00407b80(0,0,local_30);
        puVar8 = local_30;
        uVar7 = 0;
        uVar5 = 1;
        uVar6 = FUN_00436ed0(*(undefined4 *)(param_2 + 0x220));
        FUN_0051c1a0(uVar6,param_2,1,uVar5,uVar7,puVar8);
        FUN_0051bf58(param_2);
        if ((((0 < local_18.left) || (0 < local_18.top)) ||
            (local_18.right != *(int *)(param_2 + 0x48))) ||
           (local_18.bottom != *(int *)(param_2 + 0x4c))) {
          lParam = 0;
          wParam = 0;
          UVar10 = 0x85;
          pHVar4 = (HWND)FUN_00460b1c(param_2);
          SendMessageA(pHVar4,UVar10,wParam,lParam);
        }
      }
    }
    else {
      *param_4 = 0;
    }
  }
  return;
}

