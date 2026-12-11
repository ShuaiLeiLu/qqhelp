// rea decompile_all
// name: FUN_0051cb88
// address: 0x51cb88
// body: available
// range: 0x51cb88-0x51cc9a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051cb88(undefined4 param_1,UINT *param_2)

{
  char cVar1;
  undefined4 uVar2;
  HWND hWnd;
  int iVar3;
  int iVar4;
  UINT Msg;
  UINT wParam;
  UINT UVar5;
  
  iVar4 = 0;
  do {
    iVar3 = FUN_0045d814(param_1);
    if (iVar3 <= iVar4) {
      return;
    }
    iVar3 = FUN_0045d814(param_1);
    if (iVar3 <= iVar4) {
      return;
    }
    iVar3 = FUN_0045d7d8(param_1,iVar4);
    if ((*(byte *)(iVar3 + 0x1c) & 8) != 0) {
      return;
    }
    uVar2 = FUN_0045d7d8(param_1,iVar4);
    cVar1 = FUN_00404544(uVar2,PTR_LAB_00455f20);
    if (cVar1 == '\0') {
      UVar5 = param_2[2];
      uVar2 = FUN_0045d7d8(param_1,iVar4);
      FUN_0045b388(uVar2,*param_2,param_2[1],UVar5);
    }
    else {
      FUN_0045d7d8(param_1,iVar4);
      cVar1 = FUN_00460e20();
      if (cVar1 == '\0') {
        UVar5 = param_2[2];
        uVar2 = FUN_0045d7d8(param_1,iVar4);
        FUN_0045b388(uVar2,*param_2,param_2[1],UVar5);
      }
      else {
        uVar2 = FUN_0045d7d8(param_1,iVar4);
        cVar1 = FUN_0051ca70(uVar2,7);
        if (cVar1 == '\0') {
          if (*(int *)PTR_DAT_007864d0 != 0) {
            FUN_0045d7d8(param_1,iVar4);
            cVar1 = (**(code **)PTR_DAT_007864d0)();
            if (cVar1 != '\0') goto LAB_0051cc86;
          }
          uVar2 = FUN_0045d7d8(param_1,iVar4);
          FUN_0051cb88(uVar2,param_2);
        }
        else {
          UVar5 = param_2[2];
          wParam = param_2[1];
          Msg = *param_2;
          FUN_0045d7d8(param_1,iVar4);
          hWnd = (HWND)FUN_00460b1c();
          SendMessageA(hWnd,Msg,wParam,UVar5);
        }
      }
    }
LAB_0051cc86:
    iVar4 = iVar4 + 1;
  } while( true );
}

