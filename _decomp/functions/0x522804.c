// rea decompile_all
// name: FUN_00522804
// address: 0x522804
// body: available
// range: 0x522804-0x522930 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00522804(UINT *param_1)

{
  undefined *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  HWND hWnd;
  UINT UVar6;
  UINT UVar7;
  UINT UVar8;
  
  puVar1 = PTR_DAT_007870d0;
  iVar3 = FUN_004328ec(*(undefined4 *)PTR_DAT_007870d0);
  while( true ) {
    iVar3 = iVar3 + -1;
    if (iVar3 < 0) {
      FUN_00522934(param_1);
      return;
    }
    iVar4 = FUN_004328ec(*(undefined4 *)puVar1);
    if (iVar4 <= iVar3) break;
    uVar5 = FUN_004328c0(*(undefined4 *)puVar1,iVar3);
    cVar2 = FUN_00404544(uVar5,PTR_PTR_004701fc);
    if ((((cVar2 != '\0') &&
         (iVar4 = FUN_004328c0(*(undefined4 *)puVar1,iVar3), *(char *)(iVar4 + 0x22f) != '\x01')) &&
        (iVar4 = FUN_004328c0(*(undefined4 *)puVar1,iVar3), (*(byte *)(iVar4 + 0x1c) & 8) == 0)) &&
       (iVar4 = FUN_004328c0(*(undefined4 *)puVar1,iVar3), (*(byte *)(iVar4 + 0x1c) & 1) == 0)) {
      FUN_004328c0(*(undefined4 *)puVar1,iVar3);
      uVar5 = FUN_00460b1c();
      cVar2 = FUN_0051ca84(uVar5,7);
      if (cVar2 == '\0') {
        UVar8 = param_1[2];
        UVar7 = param_1[1];
        UVar6 = *param_1;
        FUN_004328c0(*(undefined4 *)puVar1,iVar3);
        hWnd = (HWND)FUN_00460b1c();
        SendMessageA(hWnd,UVar6,UVar7,UVar8);
        uVar5 = FUN_004328c0(*(undefined4 *)puVar1,iVar3);
        FUN_0051cb88(uVar5,param_1);
        uVar5 = FUN_004328c0(*(undefined4 *)puVar1,iVar3);
        cVar2 = FUN_00404544(uVar5,PTR_PTR_004701fc);
        if ((cVar2 != '\0') &&
           (iVar4 = FUN_004328c0(*(undefined4 *)puVar1,iVar3), *(char *)(iVar4 + 0x22f) == '\x02'))
        {
          UVar8 = param_1[2];
          UVar7 = param_1[1];
          UVar6 = *param_1;
          iVar4 = FUN_004328c0(*(undefined4 *)puVar1,iVar3);
          SendMessageA(*(HWND *)(iVar4 + 0x254),UVar6,UVar7,UVar8);
        }
      }
    }
  }
  return;
}

