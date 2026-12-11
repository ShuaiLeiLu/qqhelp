// rea decompile_all
// name: FUN_004eec78
// address: 0x4eec78
// body: available
// range: 0x4eec78-0x4eede6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4eec9c (push 0x4eede7 followed by fs-segment stack chaining); handler 0x4eede7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004eec78(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined1 local_28 [24];
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)0x4eec91;
  FUN_00405e38(&local_2c,PTR_DAT_004d4a90);
  puStack_40 = &LAB_004eede7;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  iVar1 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
  puStack_3c = local_28 + 0x24;
  if (iVar1 != 0) {
    puStack_3c = local_28 + 0x24;
    cVar3 = FUN_00404544(iVar1,PTR_LAB_00489138);
    if (cVar3 != '\0') {
      iVar4 = FUN_00490fbc(iVar1);
      if (-1 < iVar4 + -1) {
        iVar7 = 0;
        local_10 = iVar4;
        do {
          FUN_00490fa4(iVar1,iVar7);
          cVar3 = FUN_00460e20();
          if (cVar3 != '\0') {
            FUN_00490fa4(iVar1,iVar7);
            uVar5 = FUN_00460b1c();
            cVar3 = FUN_0051ca84(uVar5,7);
            if (cVar3 == '\0') {
              if (DAT_0078cbb0 == 0) {
                DAT_0078cbb0 = FUN_0040437c(PTR_PTR_004260e0,1);
              }
              FUN_00405374(local_28,s_CHECKBOX_004eee00);
              local_2c = 0;
              uVar10 = 0;
              uVar5 = *(undefined4 *)(param_1 + 0x58);
              puVar9 = &local_2c;
              uVar8 = 1;
              FUN_00490fa4(iVar1,iVar7);
              uVar6 = FUN_00460b1c();
              local_c = FUN_004e5c98(PTR_PTR_004d5cc8,1,uVar6,uVar8,puVar9,uVar5,uVar10);
              uVar5 = FUN_00490fa4(iVar1,iVar7);
              *(undefined4 *)(local_c + 0x78) = uVar5;
              uVar5 = FUN_00490fa4(iVar1,iVar7);
              *(undefined4 *)(*(int *)(local_c + 0x6c) + 0x44) = uVar5;
              uVar5 = FUN_00490fa4(iVar1,iVar7);
              *(undefined4 *)(*(int *)(local_c + 0x6c) + 0x48) = uVar5;
              FUN_00428b94(DAT_0078cbb0,local_c);
            }
          }
          iVar7 = iVar7 + 1;
          local_10 = local_10 + -1;
        } while (local_10 != 0);
        local_10 = 0;
      }
      goto LAB_004eedcb;
    }
  }
  local_8 = *(undefined4 *)(param_1 + 0x54);
  EnumChildWindows(*(HWND *)(param_1 + 0x54),(WNDENUMPROC)&LAB_004ee1ac,(LPARAM)&local_8);
LAB_004eedcb:
  puVar2 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004eedee;
  puStack_40 = (undefined1 *)0x4eede6;
  FUN_00405f08(&local_2c,PTR_DAT_004d4a90,puVar2);
  return;
}

