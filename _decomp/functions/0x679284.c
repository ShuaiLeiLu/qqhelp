// rea decompile_all
// name: FUN_00679284
// address: 0x679284
// body: available
// range: 0x679284-0x6794d6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6792a8 (push 0x67950e followed by fs-segment stack chaining); handler 0x67950e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6792ca (push 0x6794d7 followed by fs-segment stack chaining); handler 0x6794d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00679284(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int extraout_EDX;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined1 local_c [8];
  
  local_20 = local_c + 8;
  iVar7 = 4;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_24 = &LAB_0067950e;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_2c = (undefined1 *)0x6792bf;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x428) + 0x22c));
  puStack_30 = &LAB_006794d7;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = local_c + 8;
  (**(code **)(**(int **)(param_1 + 0x428) + 0xd8))();
  local_10 = *(int *)(*(int *)PTR_DAT_007876d8 + 8);
  if (-1 < local_10 + -1) {
    iVar7 = 0;
    do {
      piVar3 = (int *)FUN_00428d5c(*(undefined4 *)PTR_DAT_007876d8,iVar7);
      if (piVar3[7] <= *(int *)(*(int *)PTR_DAT_0078692c + 0x19c)) {
        iVar4 = FUN_004964f8(*(undefined4 *)(*(int *)(param_1 + 0x428) + 0x22c));
        iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_00679520);
        if (*piVar3 >> 0x1f == extraout_EDX && *piVar3 == iVar5) {
          FUN_00556a24(*(undefined4 *)(param_1 + 0x428),iVar7);
          FUN_00495f98(iVar4,&DAT_00679544);
        }
        FUN_00496048(iVar4,piVar3);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),piVar3[4]);
        FUN_0040d0a8(piVar3[7],local_c + -8);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),unaff_EBX);
        uVar6 = FUN_0072bbbc(*(undefined4 *)PTR_DAT_0078692c,*piVar3);
        FUN_0040d0a8(uVar6,local_c + -0xc);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),unaff_ESI);
        cVar2 = FUN_00711928(*(undefined4 *)PTR_DAT_0078692c,*piVar3,1);
        if (cVar2 == '\0') {
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),0);
        }
        else {
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),&DAT_00679544);
        }
        iVar5 = FUN_0071057c(*(undefined4 *)PTR_DAT_0078692c,*piVar3);
        if (iVar5 == 0) {
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),0);
        }
        else {
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),&DAT_00679544);
        }
        FUN_0040d0a8(piVar3[1],local_c + -0x10);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),unaff_EDI);
        FUN_0040d0a8(piVar3[2],&local_20);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_20);
        FUN_0040d0a8(piVar3[8] / 0x3c,&local_24);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_24);
        FUN_0040f848(s_0_0000_00679550,&local_28);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_28);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),piVar3[3]);
      }
      iVar7 = iVar7 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006794de;
  puStack_30 = (undefined1 *)0x6794d6;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x428) + 0x22c),uStack_34,puVar1);
  return;
}

