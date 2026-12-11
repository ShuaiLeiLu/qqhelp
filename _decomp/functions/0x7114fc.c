// rea decompile_all
// name: FUN_007114fc
// address: 0x7114fc
// body: available
// range: 0x7114fc-0x711828 inclusive
// range: 0x711844-0x711849 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x711511 (push 0x71183a followed by fs-segment stack chaining); handler 0x71183a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x711542 (push 0x711829 followed by fs-segment stack chaining); handler 0x711829 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007114fc(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1c = &LAB_0071183a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (*(char *)(param_1 + 0x195) == '\0') {
    *(undefined1 *)(param_1 + 0x195) = 1;
    puStack_28 = &LAB_00711829;
    uStack_2c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2c;
    if (*(char *)(param_1 + 0x655) == '\0') {
      if ((*(char *)(param_1 + 0x140) == '\0') && (*(char *)(param_1 + 0x196) != '\0')) {
        FUN_00711088(param_1);
        if (*(int *)(param_1 + 0x1a0) == 3) {
          FUN_0070fb3c(param_1);
        }
        if (*(int *)(param_1 + 0x198) < 1) {
          FUN_00404cfc();
          *in_FS_OFFSET = uStack_20;
        }
        else {
          iVar2 = FUN_0043da8c(*(int *)(param_1 + 0x198),2);
          iVar3 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
          (**(code **)(iVar3 + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_00711850,iVar3,
                     iVar2,iVar2 >> 0x1f);
          iVar3 = FUN_0043da94();
          if (((*(int *)(param_1 + 0x1a0) == 4) &&
              (cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                 (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WorkUseCDTool_00711878),
              cVar1 != '\0')) && (0 < *(int *)(param_1 + 0x198))) {
            uVar4 = 0;
            iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_Work_00711898);
            if (iVar2 == 0) {
              uVar4 = FUN_00711d10(param_1);
              iVar2 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
              (**(code **)(iVar2 + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_WorkEdt_007118bc,iVar2
                         ,iVar3,iVar3 >> 0x1f);
              FUN_0072bbbc(param_1,uVar4);
              iVar3 = FUN_0043da94();
            }
            else if (iVar2 == 1) {
              uVar4 = FUN_00711b28(param_1);
            }
            else if (iVar2 == 2) {
              uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_007118e8);
            }
            cVar1 = FUN_00711928(param_1,uVar4,iVar3);
            if (cVar1 == '\0') {
              if ((1 < iVar3) && (cVar1 = FUN_00711928(param_1,uVar4,1), cVar1 != '\0')) {
                FUN_007149f8(param_1);
              }
            }
            else {
              FUN_007149f8(param_1);
            }
          }
          cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_00711908);
          if (cVar1 == '\0') {
            FUN_00404cfc();
            *in_FS_OFFSET = uStack_20;
          }
          else {
            if (*(int *)(param_1 + 0x1a0) == 1) {
              uVar4 = 0;
              iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_Work_00711898)
              ;
              if (iVar2 == 0) {
                uVar4 = FUN_00711d10(param_1);
                iVar2 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
                (**(code **)(iVar2 + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_WorkEdt_007118bc,
                           iVar2,iVar3,iVar3 >> 0x1f);
                FUN_0072bbbc(param_1,uVar4);
                iVar3 = FUN_0043da94();
              }
              else if (iVar2 == 1) {
                uVar4 = FUN_00711b28(param_1);
              }
              else if (iVar2 == 2) {
                uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_007118e8);
              }
              cVar1 = FUN_00711928(param_1,uVar4,iVar3);
              if (cVar1 == '\0') {
                if ((1 < iVar3) && (cVar1 = FUN_00711928(param_1,uVar4,1), cVar1 != '\0')) {
                  FUN_00710bb0(param_1,uVar4,1);
                }
              }
              else {
                FUN_00710bb0(param_1,uVar4,iVar3);
              }
              *in_FS_OFFSET = uStack_2c;
              *(undefined1 *)(param_1 + 0x195) = 0;
              return;
            }
            FUN_00404cfc();
            *in_FS_OFFSET = uStack_20;
          }
        }
      }
      else {
        puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_20;
      }
    }
    else {
      puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00714080(param_1);
      FUN_00404cfc();
      *in_FS_OFFSET = uStack_20;
    }
  }
  else {
    *in_FS_OFFSET = uStack_20;
  }
  return;
}

