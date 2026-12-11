// rea decompile_all
// name: FUN_0067c014
// address: 0x67c014
// body: available
// range: 0x67c014-0x67c4b1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67c033 (push 0x67c4b2 followed by fs-segment stack chaining); handler 0x67c4b2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067c014(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  undefined4 uVar9;
  int extraout_EDX;
  undefined4 unaff_EBX;
  int iVar10;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  local_1c = local_8 + 4;
  iVar8 = 6;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_20 = &LAB_0067c4b2;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = 0x67c044;
  iVar8 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
  if (iVar8 == 1) {
    local_28 = 0x67c052;
    cVar2 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0x50))();
    if (cVar2 == '\0') goto LAB_0067c056;
LAB_0067c07c:
    uVar9 = 1;
  }
  else {
LAB_0067c056:
    local_28 = 0x67c064;
    iVar8 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0xcc))();
    if (iVar8 == 5) {
      local_28 = 0x67c074;
      cVar2 = (**(code **)(**(int **)(param_1 + 0x9c0) + 0x50))();
      if (cVar2 != '\0') goto LAB_0067c07c;
    }
    uVar9 = 0;
  }
  local_28 = 0x67c089;
  (**(code **)(**(int **)(param_1 + 0x9cc) + 100))(*(int **)(param_1 + 0x9cc),uVar9);
  iVar10 = 1;
  piVar3 = *(int **)(param_1 + 0x9b8);
  local_28 = 0x67c09e;
  uVar9 = (**(code **)(*piVar3 + 0xcc))();
  piVar3 = (int *)piVar3[0x8f];
  local_28 = 0x67c0ab;
  piVar3 = (int *)(**(code **)(*piVar3 + 0x18))(piVar3,uVar9);
  iVar8 = *piVar3;
  if (0 < iVar8) {
    local_28 = 0x67c0c8;
    iVar4 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
    local_28 = 0x67c0dd;
    iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x9b8) + 0x23c) + 0x14))();
    if (iVar4 + 1 < iVar5) {
      piVar3 = *(int **)(param_1 + 0x9b8);
      local_28 = 0x67c0f5;
      iVar4 = (**(code **)(*piVar3 + 0xcc))();
      piVar3 = (int *)piVar3[0x8f];
      local_28 = 0x67c104;
      puVar6 = (undefined4 *)(**(code **)(*piVar3 + 0x18))(piVar3,iVar4 + 1);
      local_c = *puVar6;
      while( true ) {
        local_28 = 0x67c1b9;
        FUN_0040d0a8(local_c,&local_1c);
        local_28 = 0x67c1c6;
        FUN_004055a4(&local_1c,s__cache_SameToPre_0067c4e4);
        local_28 = 0x67c1d1;
        FUN_00405b74(local_8 + -0x10,local_1c);
        local_28 = 0x67c1e3;
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EDI);
        if (cVar2 == '\0') break;
        local_28 = 0x67c11c;
        local_2c = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
        local_28 = local_2c >> 0x1f;
        local_30 = 0x67c12a;
        FUN_0040d0a8(local_c,local_8 + -0xc);
        local_30 = 0x67c137;
        FUN_004055a4(local_8 + -0xc,s__cache_LandSetCmb_0067c4c8);
        local_30 = 0x67c142;
        FUN_00405b74(local_8 + -8,unaff_ESI);
        local_30 = 0x67c154;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EBX);
        if (iVar8 < 1) break;
        local_28 = 0x67c16c;
        iVar4 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
        local_28 = 0x67c181;
        iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x9b8) + 0x23c) + 0x14))();
        if (iVar5 <= iVar4 + iVar10) break;
        local_28 = 0x67c193;
        iVar4 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
        piVar3 = *(int **)(*(int *)(param_1 + 0x9b8) + 0x23c);
        local_28 = 0x67c1a8;
        puVar6 = (undefined4 *)(**(code **)(*piVar3 + 0x18))(piVar3,iVar4 + iVar10);
        local_c = *puVar6;
        iVar10 = iVar10 + 1;
      }
    }
  }
  local_28 = 0x67c1f9;
  local_2c = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
  local_28 = local_2c >> 0x1f;
  local_30 = 0x67c207;
  FUN_0040d0a8(iVar8,&local_24);
  local_30 = 0x67c214;
  FUN_004055a4(&local_24,s__cache_LandSetCmb_0067c4c8);
  local_30 = 0x67c21f;
  FUN_00405b74(&local_20,local_24);
  local_30 = 0x67c231;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_20);
  local_30 = 0x67c23f;
  cVar2 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
  if (cVar2 != '\0') {
    local_30 = 0x67c255;
    uVar7 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
    if ((uVar7 < 2) || (uVar7 - 7 < 3)) {
      local_30 = 0x67c273;
      (**(code **)(**(int **)(param_1 + 0x9c0) + 100))(*(int **)(param_1 + 0x9c0),1);
      local_30 = 0x67c27e;
      uVar9 = (**(code **)(**(int **)(param_1 + 0x9c0) + 0x50))();
      local_30 = 0x67c28b;
      (**(code **)(**(int **)(param_1 + 0x9d0) + 100))(*(int **)(param_1 + 0x9d0),uVar9);
      local_30 = 0x67c299;
      iVar10 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0xcc))();
      if (iVar10 != 5) {
        local_30 = 0x67c2ac;
        iVar10 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
        if (iVar10 != 1) {
          local_30 = 0x67c387;
          (**(code **)(**(int **)(param_1 + 0x9cc) + 100))(*(int **)(param_1 + 0x9cc),0);
          goto LAB_0067c3c1;
        }
      }
      local_30 = 0x67c2c0;
      (**(code **)(**(int **)(param_1 + 0x9cc) + 100))(*(int **)(param_1 + 0x9cc),1);
      local_30 = 0x67c2cb;
      FUN_0040d0a8(iVar8,&local_2c);
      local_30 = 0x67c2d8;
      FUN_004055a4(&local_2c,s__cache_SeedID_0067c500);
      local_30 = 0x67c2e3;
      FUN_00405b74(&local_28,local_2c);
      local_30 = 0x67c2f5;
      iVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_28);
      if ((extraout_EDX == 0) && (iVar10 == 0)) {
        local_30 = 0x67c30c;
        FUN_00556a24(*(undefined4 *)(param_1 + 0x9cc),0);
        local_30 = 0x67c31f;
        uVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),0);
        local_30 = 0x67c329;
        FUN_00495f98(uVar9,&DAT_0067c518);
        local_30 = 0x67c334;
        iVar10 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9cc));
        local_34 = **(int **)(iVar10 + 0xc);
        local_30 = local_34 >> 0x1f;
        FUN_0040d0a8(iVar8,&local_34);
        FUN_004055a4(&local_34,s__cache_SeedID_0067c500);
        FUN_00405b74(&local_30,local_34);
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_30);
      }
      local_30 = 0x67c378;
      FUN_00682ccc(param_1);
      goto LAB_0067c3c1;
    }
  }
  local_30 = 0x67c396;
  (**(code **)(**(int **)(param_1 + 0x9c0) + 100))(*(int **)(param_1 + 0x9c0),0);
  local_30 = 0x67c3a3;
  (**(code **)(**(int **)(param_1 + 0x9d0) + 100))(*(int **)(param_1 + 0x9d0),0);
  local_30 = 0x67c3b1;
  iVar8 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
  if (iVar8 != 1) {
    local_30 = 0x67c3c1;
    (**(code **)(**(int **)(param_1 + 0x9cc) + 100))(*(int **)(param_1 + 0x9cc),0);
  }
LAB_0067c3c1:
  local_30 = 0x67c3cf;
  iVar8 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
  if (iVar8 == 1) {
    local_30 = 0x67c411;
    iVar8 = (**(code **)(**(int **)(*(int *)(param_1 + 0x9d0) + 0x23c) + 0x14))();
    if (5 < iVar8) {
      piVar3 = *(int **)(*(int *)(param_1 + 0x9d0) + 0x23c);
      local_30 = 0x67c429;
      iVar8 = (**(code **)(*piVar3 + 0x14))();
      local_30 = 0x67c433;
      (**(code **)(*piVar3 + 0x48))(piVar3,iVar8 + -1);
    }
  }
  else {
    local_30 = 0x67c3e3;
    iVar8 = (**(code **)(**(int **)(*(int *)(param_1 + 0x9d0) + 0x23c) + 0x14))();
    if (iVar8 == 5) {
      piVar3 = *(int **)(*(int *)(param_1 + 0x9d0) + 0x23c);
      local_30 = 0x67c3fe;
      (**(code **)(*piVar3 + 0x38))(piVar3,&DAT_0067c524);
    }
  }
  local_30 = 0x67c441;
  iVar8 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0xcc))();
  if (iVar8 == -1) {
    local_30 = 0x67c454;
    (**(code **)(**(int **)(param_1 + 0x9d0) + 0xd0))(*(int **)(param_1 + 0x9d0),0);
  }
  puVar1 = local_24;
  *in_FS_OFFSET = local_2c;
  local_24 = &LAB_0067c4b9;
  local_28 = 0x67c469;
  FUN_004052dc(&local_34,local_2c,puVar1);
  local_28 = 0x67c471;
  FUN_004059e8(&local_30);
  local_28 = 0x67c479;
  FUN_004052dc(&local_2c);
  local_28 = 0x67c481;
  FUN_004059e8(&local_28);
  local_28 = 0x67c489;
  FUN_004052dc(&local_24);
  local_28 = 0x67c491;
  FUN_004059e8(&local_20);
  local_28 = 0x67c499;
  FUN_004052dc(&local_1c);
  local_28 = 0x67c4a1;
  FUN_004059e8(local_8 + -0x10);
  local_28 = 0x67c4a9;
  FUN_004052dc(local_8 + -0xc);
  local_28 = 0x67c4b1;
  FUN_004059e8(local_8 + -8);
  return;
}

