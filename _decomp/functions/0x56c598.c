// rea decompile_all
// name: FUN_0056c598
// address: 0x56c598
// body: available
// range: 0x56c598-0x56c7c5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x56c5c1 (push 0x56c7c6 followed by fs-segment stack chaining); handler 0x56c7c6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056c598(int param_1,int param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  WPARAM WVar3;
  HWND pHVar4;
  LRESULT LVar5;
  int iVar6;
  int iVar7;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  UINT UVar8;
  undefined4 in_stack_ffffffcc;
  LPARAM lParam;
  int *lParam_00;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18 [3];
  int local_c;
  int local_8;
  
  puStack_28 = (undefined1 *)0x56c5b6;
  local_8 = param_2;
  FUN_00405e38(local_18,PTR_LAB_004b2f50);
  puStack_2c = &LAB_0056c7c6;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_c = local_8;
  puStack_28 = (undefined1 *)(local_18 + 5);
  if ((param_1 != 0) && (puStack_28 = (undefined1 *)(local_18 + 5), *(int *)(param_1 + 0x30) != 0))
  {
    in_stack_ffffffcc = 0x56c5e4;
    puStack_28 = (undefined1 *)(local_18 + 5);
    cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x30));
    if (cVar2 != '\0') {
      lParam = 0;
      WVar3 = FUN_00408bc8(0,CONCAT22(extraout_var,0x25));
      UVar8 = 0xa100;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x30));
      LVar5 = SendMessageA(pHVar4,UVar8,WVar3,lParam);
      if (((LVar5 == 0) || (*(int *)(LVar5 + 0x34) < 0)) ||
         (iVar6 = FUN_00406858(*(undefined4 *)(param_3 + 0x7894)), iVar6 <= *(int *)(LVar5 + 0x34)))
      {
        in_stack_ffffffcc = 0x56c6fd;
        cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x30));
        if (cVar2 != '\0') {
          local_18[0] = -1;
          lParam_00 = local_18;
          WVar3 = FUN_00408bc8(0,CONCAT22(extraout_var_00,0x1a));
          UVar8 = 0xa100;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x30));
          SendMessageA(pHVar4,UVar8,WVar3,(LPARAM)lParam_00);
          in_stack_ffffffcc = 0x56c739;
          cVar2 = FUN_005606e4(param_3,local_18[0]);
          iVar6 = local_18[0];
          if (cVar2 != '\0') {
            in_stack_ffffffcc = 0x56c75b;
            iVar7 = FUN_0043da8c(0 < param_4,
                                 *(int *)(*(int *)(param_3 + 0x7894) + 8 + local_18[0] * 300) + -1);
            if ((*(int *)(*(int *)(param_3 + 0x7894) + iVar6 * 300 + 0x40 + iVar7 * 0x38) < 0x33) ||
               (*(int *)(param_1 + 0x30) == 0)) {
              if (*(char *)(*(int *)(param_3 + 0x7894) + 0x7c + local_18[0] * 300) == '\0') {
                local_c = local_8;
              }
              else {
                local_c = local_18[0];
              }
            }
            else {
              in_stack_ffffffcc = 0;
              local_c = FUN_0056c598(*(undefined4 *)(param_1 + 0x30),local_8,param_3);
            }
          }
        }
      }
      else {
        in_stack_ffffffcc = 0x56c653;
        iVar6 = FUN_0043da8c(0 < param_4,
                             *(int *)(*(int *)(param_3 + 0x7894) + 8 + *(int *)(LVar5 + 0x34) * 300)
                             + -1);
        if (((*(int *)(*(int *)(param_3 + 0x7894) + *(int *)(LVar5 + 0x34) * 300 + 0x40 +
                      iVar6 * 0x38) < 0x33) ||
            ((-1 < *(int *)(*(int *)(param_3 + 0x7894) + 0x88 + *(int *)(LVar5 + 0x34) * 300) &&
             ((*(ushort *)
                (*(int *)(param_3 + 0x788c) + 0x22 +
                *(int *)(*(int *)(param_3 + 0x7894) + 0x88 + *(int *)(LVar5 + 0x34) * 300) * 0x38) &
              4) == 4)))) || (*(int *)(*(int *)(param_1 + 0x30) + 0x30) == 0)) {
          local_c = *(int *)(LVar5 + 0x34);
          if (*(char *)(*(int *)(param_3 + 0x7894) + 0x7c + local_c * 300) == '\0') {
            local_c = local_8;
          }
        }
        else {
          in_stack_ffffffcc = 0;
          local_c = FUN_0056c598(*(undefined4 *)(param_1 + 0x30),local_8,param_3);
        }
      }
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = in_stack_ffffffcc;
  puStack_2c = &LAB_0056c7cd;
  uStack_30 = 0x56c7c5;
  FUN_00405f08(local_18,PTR_LAB_004b2f50,puVar1);
  return;
}

