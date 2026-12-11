// rea decompile_all
// name: FUN_0050e4f8
// address: 0x50e4f8
// body: available
// range: 0x50e4f8-0x50e847 inclusive
// range: 0x50e84f-0x50e880 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50e53f (push 0x50e881 followed by fs-segment stack chaining); handler 0x50e881 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50e729 (push 0x50e848 followed by fs-segment stack chaining); handler 0x50e848 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050e4f8(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
                 int *param_6,int *param_7,undefined4 param_8,int *param_9)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int cx;
  undefined4 uVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  int aiStackY_186c [30];
  int aiStackY_17f1 [478];
  int aiStackY_1078 [30];
  int aiStackY_ffd [963];
  undefined1 *puVar13;
  DWORD DVar14;
  undefined1 *puVar15;
  undefined4 uStack_c0;
  undefined1 *puStack_bc;
  undefined1 *puStack_b8;
  undefined1 local_a8 [8];
  undefined1 local_a0 [16];
  int local_90;
  int aiStack_8c [4];
  int local_7c;
  int local_78;
  undefined4 local_74;
  int local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int local_64;
  undefined4 local_60;
  undefined1 local_5c [56];
  undefined4 local_24;
  undefined1 local_1d;
  undefined4 local_1c;
  int local_15;
  int local_11 [3];
  
  bVar12 = 0;
  puVar15 = (undefined1 *)((int)local_11 + 0xd);
  local_68 = 0;
  local_6c = 0;
  local_7c = *param_6;
  local_78 = param_6[1];
  local_90 = *param_7;
  aiStack_8c[0] = param_7[1];
  aiStack_8c[1] = param_7[2];
  aiStack_8c[2] = param_7[3];
  puStack_b8 = (undefined1 *)0x50e534;
  local_74 = param_2;
  FUN_00405e38(local_5c,PTR_DAT_004b5dc4);
  puStack_bc = &LAB_0050e881;
  uStack_c0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c0;
  if (param_4 == 0) {
    param_4 = *(int *)PTR_DAT_00786e3c;
  }
  puStack_b8 = (undefined1 *)((int)local_11 + 0xd);
  if (*(int *)PTR_DAT_00786e3c != 0) {
    puStack_b8 = (undefined1 *)((int)local_11 + 0xd);
    cVar1 = FUN_005606e4(param_4,param_1);
    if (cVar1 != '\0') {
      local_15 = local_90;
      local_11[(uint)bVar12 * -2] = aiStack_8c[(uint)bVar12 * -2];
      local_11[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
           aiStack_8c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
      (local_11 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
           (aiStack_8c + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
      local_1d = 0;
      iVar2 = FUN_0043da8c(param_8,1);
      local_60 = *(undefined4 *)(*(int *)(param_4 + 0x7894) + param_1 * 300 + 0xc + iVar2 * 0x38);
      local_1c = *(undefined4 *)(*(int *)(param_4 + 0x7894) + param_1 * 300 + 0x30 + iVar2 * 0x38);
      local_64 = *(int *)(*(int *)(param_4 + 0x7894) + param_1 * 300 + 0x24 + iVar2 * 0x38);
      local_70 = *(int *)(*(int *)(param_4 + 0x7894) + param_1 * 300 + 0x40 + iVar2 * 0x38);
      local_24 = local_74;
      if (local_64 != 0) {
        FUN_00405374(&local_68,
                     *(undefined4 *)
                      (*(int *)(param_4 + 0x7894) + param_1 * 300 + 0x28 + iVar2 * 0x38));
        FUN_00406b9c(&local_6c,
                     *(undefined4 *)
                      (*(int *)(param_4 + 0x7894) + param_1 * 300 + 0x2c + iVar2 * 0x38),
                     PTR_DAT_004ae694);
      }
      if (((char)param_9[8] == '\0') || (local_70 != 100)) {
        if (((char)param_9[8] == '\0') || (local_70 == 0)) {
          FUN_0050e050(&param_5);
        }
        else if (((char)param_9[8] != '\0') && (0 < local_70)) {
          uVar9 = FUN_0055aa68(&local_15,1);
          uVar10 = FUN_0055aa54(&local_15,1);
          aiStack_8c[3] = FUN_00515d88(uVar10,uVar9);
          uVar9 = *in_FS_OFFSET;
          *in_FS_OFFSET = local_a8 + -0x24;
          FUN_00407c24(&local_15,-local_15,-local_11[0]);
          FUN_0050e050(aiStack_8c + 3);
          local_15 = local_90;
          local_11[(uint)bVar12 * -2] = aiStack_8c[(uint)bVar12 * -2];
          local_11[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
               aiStack_8c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          (local_11 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
               (aiStack_8c + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
          if (((char)param_9[8] != '\0') && ((*param_9 != 0 && (*param_9 != param_5)))) {
            DVar14 = 0xcc0020;
            iVar4 = param_9[2] + local_78;
            iVar6 = param_9[1] + local_7c;
            FUN_0043b8dc(*param_9);
            pHVar5 = (HDC)FUN_00436ed0();
            iVar7 = FUN_0055aa68(&local_15,1);
            cx = FUN_0055aa54(&local_15,1);
            iVar2 = local_15;
            iVar3 = local_11[0];
            FUN_0043b8dc(param_5);
            pHVar8 = (HDC)FUN_00436ed0();
            BitBlt(pHVar8,iVar2,iVar3,cx,iVar7,pHVar5,iVar6,iVar4,DVar14);
          }
          uVar10 = FUN_0055aa68(&local_15,1);
          puVar13 = local_a0;
          uVar11 = FUN_0055aa54(&local_15,1);
          FUN_00407b64(0,0,uVar11,puVar13,uVar10);
          puVar13 = local_a0;
          FUN_00407b80(local_15,local_11[0],local_a8,puVar13);
          FUN_00512efc(param_5,aiStack_8c[3],(local_70 * 0xff) / 100,local_a8,puVar13);
          *in_FS_OFFSET = uVar9;
          FUN_00414340(aiStack_8c + 3,uVar9,puVar15);
          return;
        }
      }
      else if (*param_9 != param_5) {
        DVar14 = 0xcc0020;
        iVar3 = param_9[2] + local_78;
        iVar4 = param_9[1] + local_7c;
        FUN_0043b8dc(*param_9);
        pHVar5 = (HDC)FUN_00436ed0();
        iVar6 = FUN_0055aa68(&local_15,1);
        iVar7 = FUN_0055aa54(&local_15,1);
        iVar2 = local_15;
        FUN_0043b8dc(param_5);
        pHVar8 = (HDC)FUN_00436ed0();
        BitBlt(pHVar8,iVar2,local_11[0],iVar7,iVar6,pHVar5,iVar4,iVar3,DVar14);
      }
    }
  }
  puVar15 = puStack_b8;
  *in_FS_OFFSET = uStack_c0;
  puStack_b8 = &LAB_0050e888;
  puStack_bc = (undefined1 *)0x50e86a;
  FUN_00406b60(&local_6c,PTR_DAT_004ae694,puVar15);
  puStack_bc = (undefined1 *)0x50e872;
  FUN_004052dc(&local_68);
  puStack_bc = (undefined1 *)0x50e880;
  FUN_00405f08(local_5c,PTR_DAT_004b5dc4);
  return;
}

