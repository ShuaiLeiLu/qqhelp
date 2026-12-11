// rea decompile_all
// name: FUN_004f76dc
// address: 0x4f76dc
// body: available
// range: 0x4f76dc-0x4f78f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f770c (push 0x4f78f4 followed by fs-segment stack chaining); handler 0x4f78f4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f76dc(void)

{
  uint uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  HWND pHVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  int in_stack_00000004;
  HWND in_stack_00000008;
  int *in_stack_0000000c;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 local_24 [24];
  int *local_c;
  undefined4 local_8;
  
  local_2c = 0;
  puStack_3c = (undefined1 *)0x4f7701;
  FUN_00405e38(&local_28,PTR_DAT_004d4a90);
  puStack_40 = &LAB_004f78f4;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = local_24 + 0x20;
  local_8 = CallNextHookEx(DAT_0078cbb8,in_stack_00000004,(WPARAM)in_stack_00000008,
                           (LPARAM)in_stack_0000000c);
  if ((*(byte *)(*(int *)PTR_DAT_007870d0 + 0x1c) & 8) == 0) {
    if (in_stack_00000004 == 3) {
      if (in_stack_00000008 != (HWND)0x0) {
        local_c = in_stack_0000000c;
        uVar1 = *(uint *)(*in_stack_0000000c + 0x28);
        if ((int)uVar1 < 0x8002) {
          if ((uVar1 == 0x8001) || (uVar1 < 0x8000)) goto LAB_004f78d0;
          if (uVar1 == 0x8000) {
            if (((*(int *)PTR_DAT_00786e3c != 0) &&
                (*(char *)(*(int *)PTR_DAT_00786e3c + 0x58) != '\0')) &&
               (cVar3 = FUN_0051ca84(in_stack_00000008,7), cVar3 == '\0')) {
              iVar4 = FUN_00406858(DAT_0078cbc0);
              FUN_00406a34(&DAT_0078cbc0,PTR_DAT_004f7144,1,iVar4 + 1);
              FUN_00405374(local_24,s_MAINMENU_004f7910);
              local_28 = 0;
              iVar5 = FUN_004e5c98(PTR_PTR_004d558c,1,in_stack_00000008,0,&local_28,
                                   *(undefined4 *)PTR_DAT_00786e3c,0);
              *(int *)(DAT_0078cbc0 + iVar4 * 4) = iVar5;
              *(HWND *)(iVar5 + 0x54) = in_stack_00000008;
            }
            goto LAB_004f78d0;
          }
          uVar7 = false;
        }
        else {
          if (uVar1 == 0x8002) {
            FUN_004f7a3c(in_stack_00000008,0);
            goto LAB_004f78d0;
          }
          uVar7 = uVar1 == 0x10000;
          if (uVar1 - 0x8003 < 0x7ffd) goto LAB_004f78d0;
        }
        FUN_0051cd54(in_stack_00000008,&local_2c);
        FUN_004056e8(local_2c,s_TPUtilWindow_004f7924);
        if (((((!(bool)uVar7) && (*(int *)(*local_c + 0x2c) != 0)) &&
             (*(int *)(*local_c + 0x20) != 0)) &&
            ((*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == 0 ||
             ((cVar3 = FUN_00460e20(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x44)), cVar3 != '\0'
              && (pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x44)),
                 in_stack_00000008 != pHVar6)))))) &&
           (pHVar6 = GetParent(in_stack_00000008), pHVar6 == (HWND)0x0)) {
          FUN_004f7a3c(in_stack_00000008,0);
        }
      }
    }
    else if (in_stack_00000004 == 4) {
      if (*PTR_PTR_00787338 == '\0') {
        FUN_004f7678();
      }
    }
    else if (in_stack_00000004 == 5) {
      FUN_004f7a3c(in_stack_00000008,0);
    }
  }
LAB_004f78d0:
  puVar2 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004f78fb;
  puStack_40 = (undefined1 *)0x4f78e5;
  FUN_004052dc(&local_2c,uStack_44,puVar2);
  puStack_40 = (undefined1 *)0x4f78f3;
  FUN_00405f08(&local_28,PTR_DAT_004d4a90);
  return;
}

