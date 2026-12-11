// rea decompile_all
// name: FUN_005042d8
// address: 0x5042d8
// body: available
// range: 0x5042d8-0x50442a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x504301 (push 0x50442b followed by fs-segment stack chaining); handler 0x50442b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005042d8(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  HWND pHVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  HWND hWndChildAfter;
  char *lpszClass;
  LPCSTR lpszWindow;
  undefined4 uVar6;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c [24];
  
  local_24 = 0;
  puStack_34 = (undefined1 *)0x5042f6;
  FUN_00405e38(&local_20,PTR_DAT_004d4a90);
  puStack_38 = &LAB_0050442b;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = local_1c + 0x18;
  if (((*(byte *)(param_1 + 0x1c) & 1) == 0) &&
     (puStack_34 = local_1c + 0x18, (*(byte *)(param_1 + 0x54) & 0x40) == 0)) {
    puStack_34 = local_1c + 0x18;
    cVar2 = FUN_00460e20(param_1);
    if (cVar2 != '\0') {
      cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
      if (cVar2 == '\0') {
        if (*(int *)(param_1 + 0x2e0) != 0) {
          FUN_00414340(param_1 + 0x2e0);
        }
      }
      else {
        lpszWindow = (LPCSTR)0x0;
        lpszClass = s_msctls_updown32_0050443c;
        hWndChildAfter = (HWND)0x0;
        pHVar3 = (HWND)FUN_00460b1c(param_1);
        pHVar3 = FindWindowExA(pHVar3,hWndChildAfter,lpszClass,lpszWindow);
        if (pHVar3 != (HWND)0x0) {
          if (*(char *)(param_1 + 0x2a0) == '\0') {
            DestroyWindow(pHVar3);
          }
          else {
            if ((*(int *)(param_1 + 0x2e0) != 0) &&
               (pHVar3 != *(HWND *)(*(int *)(param_1 + 0x2e0) + 0x54))) {
              FUN_00414340(param_1 + 0x2e0);
            }
            if (*(int *)(param_1 + 0x2e0) == 0) {
              FUN_00505a1c(param_1,&local_24);
              FUN_00405374(local_1c,local_24);
              local_20 = 0;
              uVar6 = 0;
              uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
              iVar5 = FUN_004e5c98(PTR_PTR_004d5018,1,pHVar3,1,&local_20,uVar4,uVar6);
              *(int *)(param_1 + 0x2e0) = iVar5;
              FUN_004d615c(pHVar3,iVar5 + 0x3c,iVar5 + 0xc,iVar5 + 0x24,iVar5 + 0x1c,iVar5 + 0x2c);
            }
          }
        }
      }
    }
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00504432;
  puStack_38 = (undefined1 *)0x50441c;
  FUN_004052dc(&local_24,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x50442a;
  FUN_00405f08(&local_20,PTR_DAT_004d4a90);
  return;
}

