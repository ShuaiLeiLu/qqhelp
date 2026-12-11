// rea decompile_all
// name: FUN_0067bda4
// address: 0x67bda4
// body: available
// range: 0x67bda4-0x67bfcb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67bdc1 (push 0x67bfcc followed by fs-segment stack chaining); handler 0x67bfcc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067bda4(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_38 = &LAB_0067bfcc;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  iVar8 = 1;
  piVar4 = *(int **)(param_1 + 0x9b8);
  uVar3 = (**(code **)(*piVar4 + 0xcc))();
  piVar4 = (int *)piVar4[0x8f];
  piVar4 = (int *)(**(code **)(*piVar4 + 0x18))(piVar4,uVar3);
  local_8 = *piVar4;
  if (0 < local_8) {
    iVar5 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
    iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0x9b8) + 0x23c) + 0x14))();
    if (iVar5 + 1 < iVar6) {
      piVar4 = *(int **)(param_1 + 0x9b8);
      iVar5 = (**(code **)(*piVar4 + 0xcc))();
      piVar4 = (int *)piVar4[0x8f];
      puVar7 = (undefined4 *)(**(code **)(*piVar4 + 0x18))(piVar4,iVar5 + 1);
      local_c = *puVar7;
      while( true ) {
        FUN_0040d0a8(local_c,&local_1c);
        FUN_004055a4(&local_1c,s__cache_SameToPre_0067c000);
        FUN_00405b74(&local_18,local_1c);
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_18);
        if (cVar2 == '\0') break;
        uVar3 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
        FUN_0040d0a8(local_c,&local_14);
        FUN_004055a4(&local_14,s__cache_AutoPlant_0067bfe4);
        FUN_00405b74(&local_10,local_14);
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_10,uVar3);
        if (local_8 < 1) break;
        iVar5 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
        iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0x9b8) + 0x23c) + 0x14))();
        if (iVar6 <= iVar5 + iVar8) break;
        iVar5 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
        piVar4 = *(int **)(*(int *)(param_1 + 0x9b8) + 0x23c);
        puVar7 = (undefined4 *)(**(code **)(*piVar4 + 0x18))(piVar4,iVar5 + iVar8);
        local_c = *puVar7;
        iVar8 = iVar8 + 1;
      }
    }
  }
  uVar3 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
  FUN_0040d0a8(local_8,&local_24);
  FUN_004055a4(&local_24,s__cache_AutoPlant_0067bfe4);
  FUN_00405b74(&local_20,local_24);
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_20,uVar3);
  uVar3 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
  (**(code **)(**(int **)(param_1 + 0x9c4) + 100))(*(int **)(param_1 + 0x9c4),uVar3);
  FUN_0067c014(param_1,param_1);
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0067bfd3;
  puStack_38 = (undefined1 *)0x67bfa3;
  FUN_004052dc(&local_24,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x67bfab;
  FUN_004059e8(&local_20);
  puStack_38 = (undefined1 *)0x67bfb3;
  FUN_004052dc(&local_1c);
  puStack_38 = (undefined1 *)0x67bfbb;
  FUN_004059e8(&local_18);
  puStack_38 = (undefined1 *)0x67bfc3;
  FUN_004052dc(&local_14);
  puStack_38 = (undefined1 *)0x67bfcb;
  FUN_004059e8(&local_10);
  return;
}

