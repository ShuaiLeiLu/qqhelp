// rea decompile_all
// name: FUN_0044c640
// address: 0x44c640
// body: available
// range: 0x44c640-0x44c7f4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44c65e (push 0x44c7f5 followed by fs-segment stack chaining); handler 0x44c7f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044c640(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  LPARAM LVar3;
  HWND pHVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  UINT UVar7;
  WPARAM WVar8;
  undefined4 *puVar9;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  WPARAM local_c;
  undefined4 uStack_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  local_c = 0;
  uStack_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_0044c7f5;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar2 = FUN_0040559c(param_2);
  if (iVar2 == 0) {
    uStack_8 = uStack_8 & 0xffffff;
    (**(code **)(*param_1 + 0xd0))(param_1,0xffffffff);
    FUN_004045b4(param_1);
  }
  else {
    LVar3 = FUN_0040579c(param_2);
    WVar8 = 0xffffffff;
    UVar7 = 0x14c;
    pHVar4 = (HWND)FUN_00460b1c(param_1);
    local_c = SendMessageA(pHVar4,UVar7,WVar8,LVar3);
    uStack_8 = CONCAT13(local_c != 0xffffffff,(undefined3)uStack_8);
    if (local_c != 0xffffffff) {
      WVar8 = (**(code **)(*param_1 + 0xcc))();
      uStack_10 = CONCAT13(WVar8 != local_c,(undefined3)uStack_10);
      if ((char)param_1[0xa4] != '\0') {
        iVar2 = (**(code **)(*(int *)param_1[0x8f] + 0x54))((int *)param_1[0x8f],param_2);
        if (iVar2 != -1) {
          LVar3 = 0;
          WVar8 = 0;
          UVar7 = 0x14f;
          pHVar4 = (HWND)FUN_00460b1c(param_1);
          SendMessageA(pHVar4,UVar7,WVar8,LVar3);
        }
      }
      LVar3 = 0;
      UVar7 = 0x14e;
      WVar8 = local_c;
      pHVar4 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar4,UVar7,WVar8,LVar3);
      if (*(byte *)((int)param_1 + 0x276) < 2) {
        puVar9 = &local_18;
        (**(code **)(*(int *)param_1[0x8f] + 0xc))((int *)param_1[0x8f],local_c,&local_1c,puVar9);
        uVar5 = local_1c;
        iVar2 = FUN_0040559c(param_2);
        FUN_004057fc(uVar5,iVar2 + 1,0x7fffffff,puVar9);
        FUN_004055e8(&local_14,param_2,local_18);
        FUN_0045a1e0(param_1,local_14);
        FUN_0045a1b0(param_1,&local_20);
        uVar5 = FUN_0040559c(local_20);
        uVar6 = FUN_0040559c(param_2);
        LVar3 = FUN_00408bd0(uVar6,uVar5);
        WVar8 = 0;
        UVar7 = 0x142;
        pHVar4 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar4,UVar7,WVar8,LVar3);
      }
      else {
        (**(code **)(*param_1 + 0xd0))(param_1,local_c);
        FUN_00405330(param_1 + 0x9c,param_2);
      }
      if (uStack_10._3_1_ != '\0') {
        FUN_004045b4(param_1);
        FUN_004045b4(param_1);
      }
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0044c7fc;
  puStack_34 = (undefined1 *)0x44c7e7;
  FUN_004052dc(&local_20,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x44c7f4;
  FUN_00405300(&local_1c,3);
  return;
}

