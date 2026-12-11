// rea decompile_all
// name: FUN_00682ccc
// address: 0x682ccc
// body: available
// range: 0x682ccc-0x68301c inclusive
// range: 0x683027-0x683074 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x682cec (push 0x683075 followed by fs-segment stack chaining); handler 0x683075 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x682cfa (push 0x68301d followed by fs-segment stack chaining); handler 0x68301d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00682ccc(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int iVar8;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 4;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_00683075;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_0068301d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  piVar3 = *(int **)(param_1 + 0x9b8);
  uVar2 = (**(code **)(*piVar3 + 0xcc))();
  piVar3 = (int *)piVar3[0x8f];
  piVar3 = (int *)(**(code **)(*piVar3 + 0x18))(piVar3,uVar2);
  if (*piVar3 == 0) {
    local_8 = 0;
  }
  else {
    piVar3 = *(int **)(param_1 + 0x9b8);
    iVar5 = (**(code **)(*piVar3 + 0xcc))();
    piVar3 = (int *)piVar3[0x8f];
    puVar4 = (undefined4 *)
             (**(code **)(*piVar3 + 0x18))(piVar3,iVar5 - *(int *)(*(int *)(param_1 + 0x9d4) + 0xc))
    ;
    local_8 = *puVar4;
  }
  iVar5 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9cc));
  if (iVar5 != 0) {
    uVar2 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9cc));
    FUN_00495f98(uVar2,0);
    uVar2 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9cc));
    FUN_004960e0(uVar2,3,0);
    FUN_00499cec(*(undefined4 *)(param_1 + 0x9cc),0);
  }
  iVar5 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
  if ((iVar5 == 1) &&
     (iVar5 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c)), -1 < iVar5 + -1)) {
    iVar8 = 0;
    do {
      FUN_0040d0a8(local_8,&local_10);
      FUN_004055a4(&local_10,s__cache_SeedID_0068308c);
      FUN_00405b74(&local_c,local_10);
      iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_c);
      if (extraout_EDX == 0) {
        if (iVar6 != 0) {
LAB_00682e16:
          FUN_0040d0a8(local_8,(int)register0x00000010 + -0x18);
          FUN_004055a4((int)register0x00000010 + -0x18,s__cache_SeedID_0068308c);
          FUN_00405b74((int)register0x00000010 + -0x14,unaff_ESI);
          iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EBX);
          iVar7 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar8);
          if (**(int **)(iVar7 + 0xc) >> 0x1f == extraout_EDX_00 && **(int **)(iVar7 + 0xc) == iVar6
             ) {
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar8);
            FUN_004960e0(uVar2,3,1);
            FUN_00556a24(*(undefined4 *)(param_1 + 0x9cc),iVar8);
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar8);
            FUN_00495f98(uVar2,&DAT_006830a4);
            (**(code **)(**(int **)(param_1 + 0x9cc) + 0x80))();
            break;
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_00682e16;
      iVar8 = iVar8 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  iVar5 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0xcc))();
  if ((iVar5 == 5) &&
     (iVar5 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c)), -1 < iVar5 + -1)) {
    iVar8 = 0;
    do {
      FUN_0040d0a8(local_8,&local_20);
      FUN_004055a4(&local_20,s__cache_SeedIDTwo_006830b0);
      FUN_00405b74((int)register0x00000010 + -0x1c,local_20);
      iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EDI);
      if (extraout_EDX_01 == 0) {
        if (iVar6 != 0) {
LAB_00682f55:
          FUN_0040d0a8(local_8,&local_28);
          FUN_004055a4(&local_28,s__cache_SeedIDTwo_006830b0);
          FUN_00405b74(&local_24,local_28);
          iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_24);
          iVar7 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar8);
          if (**(int **)(iVar7 + 0xc) >> 0x1f == extraout_EDX_02 && **(int **)(iVar7 + 0xc) == iVar6
             ) {
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar8);
            FUN_004960e0(uVar2,3,1);
            FUN_00556a24(*(undefined4 *)(param_1 + 0x9cc),iVar8);
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar8);
            FUN_00495f98(uVar2,&DAT_006830a4);
            (**(code **)(**(int **)(param_1 + 0x9cc) + 0x80))();
            break;
          }
        }
      }
      else if (0 < extraout_EDX_01) goto LAB_00682f55;
      iVar8 = iVar8 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puVar1 = local_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0068307c;
  local_24 = (undefined1 *)0x68303c;
  FUN_004052dc(&local_28,local_28,puVar1);
  local_24 = (undefined1 *)0x683044;
  FUN_004059e8(&local_24);
  local_24 = (undefined1 *)0x68304c;
  FUN_004052dc(&local_20);
  local_24 = (undefined1 *)0x683054;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (undefined1 *)0x68305c;
  FUN_004052dc((int)register0x00000010 + -0x18);
  local_24 = (undefined1 *)0x683064;
  FUN_004059e8((int)register0x00000010 + -0x14);
  local_24 = (undefined1 *)0x68306c;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x683074;
  FUN_004059e8(&local_c);
  return;
}

