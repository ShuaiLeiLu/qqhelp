// rea decompile_all
// name: FUN_004c6ed0
// address: 0x4c6ed0
// body: available
// range: 0x4c6ed0-0x4c7318 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c6ef0 (push 0x4c7319 followed by fs-segment stack chaining); handler 0x4c7319 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c6ed0(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  undefined4 uVar10;
  int iVar11;
  uint uVar12;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar13;
  undefined4 uVar14;
  int *piVar15;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined1 local_30 [16];
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_44 = local_30 + 0x2c;
  local_34 = 0;
  local_10 = 0;
  puStack_48 = &LAB_004c7319;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  FUN_004c7328(param_1,&local_20);
  cVar2 = FUN_004c668c(DAT_0078cb30);
  if (cVar2 == '\0') {
    iVar3 = FUN_004c8bb8(*(undefined4 *)(DAT_0077ad94 + 0xc),1);
    local_20 = local_20 + iVar3;
    iVar3 = FUN_004c8bb8(*(undefined4 *)(DAT_0077ad94 + 0xc),0);
    local_1c = local_1c + iVar3;
    iVar3 = FUN_004c8bb8(*(undefined4 *)(DAT_0077ad94 + 0xc),3);
    local_18 = local_18 - iVar3;
    iVar3 = FUN_004c8bb8(*(undefined4 *)(DAT_0077ad94 + 0xc),2);
    local_14 = local_14 - iVar3;
  }
  else {
    iVar3 = FUN_004c79e4(param_1,0);
    local_20 = iVar3 + local_20 + 4;
    iVar3 = FUN_004c79e4(param_1,1);
    local_1c = iVar3 + local_1c + 4;
    iVar3 = FUN_004c79e4(param_1,2);
    local_18 = (local_18 - iVar3) + -4;
    iVar3 = FUN_004c79e4(param_1,CONCAT31((int3)((uint)local_18 >> 8),3));
    local_14 = (local_14 - iVar3) + -4;
  }
  if (*(int *)(DAT_0078cb30 + 0xc4) == 0) {
    FUN_00407c24(&local_20,0xffffffff,0);
    iVar3 = FUN_0043b8dc(param_2);
    FUN_00436648(*(undefined4 *)(iVar3 + 0x14),1);
    iVar3 = FUN_0043b8dc(param_2);
    FUN_00436328(*(undefined4 *)(iVar3 + 0x10),0);
    if (*(int *)(param_1 + 0x218) == 0) {
      FUN_0045a1b0(param_1,&local_10);
    }
    else {
      FUN_00405374(&local_10,*(undefined4 *)(param_1 + 0x218));
    }
    cVar2 = FUN_004c668c(DAT_0078cb30);
    if (cVar2 != '\0') {
      iVar3 = FUN_0043b8dc(param_2);
      (**(code **)(**(int **)(iVar3 + 0xc) + 8))
                (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)PTR_DAT_007876e4 + 0x80));
    }
    if (*(char *)(DAT_0078cb30 + 0x34) == '\0') {
      cVar2 = FUN_004c668c(DAT_0078cb30);
      if (cVar2 == '\0') {
        uVar9 = FUN_0045c4fc(param_1);
        uVar9 = uVar9 | 0x811;
        FUN_0043b8dc(param_2);
        uVar7 = FUN_00436ed0();
        uVar8 = FUN_0040579c(local_10);
        FUN_004054d4(&local_34,uVar8);
        FUN_00510dcc(uVar7,local_34,&local_20,uVar9);
      }
      else {
        uVar9 = FUN_0045c4fc(param_1);
        uVar12 = uVar9 | 0x151;
        cVar2 = FUN_0047995c(*(undefined4 *)PTR_DAT_007870d0);
        if (cVar2 != '\0') {
          uVar12 = uVar9 | 0x20151;
        }
        piVar15 = &local_20;
        uVar7 = *(undefined4 *)(param_1 + 0x238);
        uVar13 = 0;
        uVar8 = *(undefined4 *)PTR_DAT_00786e3c;
        uVar14 = FUN_0043b8dc(param_2);
        uVar10 = FUN_0040579c(local_10);
        FUN_00511c24(uVar14,uVar10,1,uVar8,uVar13,uVar7,uVar12,piVar15);
      }
    }
    else {
      cVar2 = FUN_004c668c(DAT_0078cb30);
      if (cVar2 != '\0') {
        iVar3 = FUN_0043b8dc(param_2);
        FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),
                     *(undefined4 *)
                      (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) + 0x10 +
                      *(int *)(param_1 + 0x238) * 300));
      }
      local_c = FUN_0040437c(PTR_DAT_004c3a94,1);
      FUN_004c5814(local_c,param_2,local_10,&local_20);
      FUN_004c5650(local_c,0,local_30);
      FUN_00414340(&local_c);
    }
  }
  else {
    FUN_0045a0d0(*(int *)(DAT_0078cb30 + 0xc4),0);
    FUN_00459920(*(undefined4 *)(DAT_0078cb30 + 0xc4),local_20);
    FUN_00459944(*(undefined4 *)(DAT_0078cb30 + 0xc4),local_1c);
    (**(code **)(**(int **)(DAT_0078cb30 + 0xc4) + 0x68))(*(int **)(DAT_0078cb30 + 0xc4),param_1);
    FUN_0045a0d0(*(undefined4 *)(DAT_0078cb30 + 0xc4),1);
    FUN_0043b8dc(param_2);
    pHVar4 = (HDC)FUN_00436ed0();
    local_8 = SaveDC(pHVar4);
    FUN_0043b8dc(param_2);
    FUN_004369bc();
    iVar3 = FUN_0045d814(*(undefined4 *)(DAT_0078cb30 + 0xc4));
    if (-1 < iVar3 + -1) {
      iVar11 = 0;
      do {
        iVar5 = FUN_0045d7d8(*(undefined4 *)(DAT_0078cb30 + 0xc4),iVar11);
        if (*(char *)(iVar5 + 0x57) != '\0') {
          iVar5 = FUN_0045d7d8(*(undefined4 *)(DAT_0078cb30 + 0xc4),iVar11);
          iVar5 = *(int *)(iVar5 + 0x44) + local_1c;
          iVar6 = FUN_0045d7d8(*(undefined4 *)(DAT_0078cb30 + 0xc4),iVar11);
          iVar6 = *(int *)(iVar6 + 0x40) + local_20;
          FUN_0043b8dc(param_2);
          uVar7 = FUN_00436ed0();
          FUN_00458aec(uVar7,iVar6,iVar5);
          uVar14 = 0;
          uVar7 = FUN_0045d7d8(*(undefined4 *)(DAT_0078cb30 + 0xc4),iVar11);
          FUN_0043b8dc(param_2);
          uVar8 = FUN_00436ed0();
          FUN_0045b388(uVar7,0xf,uVar8,uVar14);
          iVar5 = FUN_0045d7d8(*(undefined4 *)(DAT_0078cb30 + 0xc4),iVar11);
          iVar6 = -*(int *)(iVar5 + 0x44) - local_1c;
          iVar5 = FUN_0045d7d8(*(undefined4 *)(DAT_0078cb30 + 0xc4),iVar11);
          iVar5 = -*(int *)(iVar5 + 0x40) - local_20;
          FUN_0043b8dc(param_2);
          uVar7 = FUN_00436ed0();
          FUN_00458aec(uVar7,iVar5,iVar6);
        }
        iVar11 = iVar11 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    FUN_0043c8ec(param_2,7);
    (**(code **)(*param_2 + 0x6c))(param_2,0);
    FUN_0043b8dc(param_2);
    FUN_00436da4();
    iVar3 = local_8;
    FUN_0043b8dc(param_2);
    pHVar4 = (HDC)FUN_00436ed0();
    RestoreDC(pHVar4,iVar3);
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_004c7320;
  puStack_48 = (undefined1 *)0x4c7310;
  FUN_004052dc(&local_34,uStack_4c,puVar1);
  puStack_48 = (undefined1 *)0x4c7318;
  FUN_004052dc(&local_10);
  return;
}

