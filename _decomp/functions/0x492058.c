// rea decompile_all
// name: FUN_00492058
// address: 0x492058
// body: available
// range: 0x492058-0x4921b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x492078 (push 0x4921b8 followed by fs-segment stack chaining); handler 0x4921b8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00492058(int param_1,undefined4 param_2,char param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  WPARAM wParam;
  HWND pHVar4;
  undefined4 uVar5;
  LPARAM lParam;
  uint uVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  UINT UVar8;
  RECT *pRVar9;
  BOOL bErase;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  RECT local_1c;
  undefined4 local_c;
  char local_5;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_30 = &LAB_004921b8;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_5 = param_3;
  cVar2 = FUN_00460e20(param_1);
  if (cVar2 != '\0') {
    iVar3 = FUN_004919f8(*(undefined4 *)(param_1 + 0x208),param_2);
    if (local_5 == '\0') {
      *(undefined1 *)(iVar3 + 0x19) = 1;
      pRVar9 = &local_1c;
      wParam = FUN_00429868(iVar3);
      UVar8 = 0x40a;
      pHVar4 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar4,UVar8,wParam,(LPARAM)pRVar9);
      bErase = -1;
      pRVar9 = &local_1c;
      pHVar4 = (HWND)FUN_00460b1c(param_1);
      InvalidateRect(pHVar4,pRVar9,bErase);
    }
    else if (*(char *)(iVar3 + 0x19) != '\0') {
      *(undefined1 *)(iVar3 + 0x19) = 0;
      uVar7 = 0;
      if (*(char *)(iVar3 + 0x15) == '\0') {
        uVar7 = 0x100;
      }
      else if (*(char *)(iVar3 + 0x15) == '\x02') {
        uVar7 = 0x200;
      }
      cVar2 = FUN_004918d0(iVar3);
      if (cVar2 != '\0') {
        uVar7 = uVar7 | 0x400;
      }
      if (*(char *)(iVar3 + 0x18) == '\x01') {
        uVar7 = uVar7 | 0x1000;
      }
      FUN_00405374(&local_c,*(undefined4 *)(iVar3 + 0xc));
      cVar2 = FUN_004918e8(iVar3);
      if (cVar2 == '\0') {
        if (*(char *)(iVar3 + 0x14) == '\x01') {
          FUN_00405884(&DAT_004921dc,&local_c,1);
        }
        else if (*(char *)(iVar3 + 0x14) == '\x02') {
          FUN_00405884(&DAT_004921d0,&local_c,1);
        }
      }
      else {
        uVar5 = FUN_004918e8(iVar3);
        FUN_00491ce0(param_1,&local_c,*(undefined1 *)(iVar3 + 0x14),uVar5);
      }
      lParam = FUN_0040579c(local_c);
      uVar6 = FUN_00429868(iVar3);
      uVar7 = uVar7 | uVar6;
      UVar8 = 0x401;
      pHVar4 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar4,UVar8,uVar7,lParam);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004921bf;
  puStack_30 = (undefined1 *)0x4921b7;
  FUN_004052dc(&local_c,uStack_34,puVar1);
  return;
}

