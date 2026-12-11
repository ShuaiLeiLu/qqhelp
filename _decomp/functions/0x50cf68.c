// rea decompile_all
// name: FUN_0050cf68
// address: 0x50cf68
// body: available
// range: 0x50cf68-0x50d3df inclusive
// range: 0x50d3e7-0x50d554 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50d2cb (push 0x50d3e0 followed by fs-segment stack chaining); handler 0x50d3e0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0050cf68(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  short sVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  int aiStackY_17f8 [1511];
  undefined1 *puVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  undefined4 uVar13;
  int iStack_4c;
  undefined8 local_48;
  undefined1 local_34 [8];
  undefined1 local_2c [16];
  undefined4 local_1c;
  int aiStack_18 [3];
  int *local_c;
  undefined4 *local_8;
  
  bVar9 = 0;
  *(undefined1 *)(param_4 + -1) = 0;
  local_8 = param_1;
  if ((((*(int *)(param_4 + -8) + *(int *)(param_4 + -0xc) == 100) &&
       (*(int *)(param_4 + -0xc) - 1U < 99)) &&
      (*(short *)(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + 0x22 +
                 *(int *)(param_4 + -0x10) * 0x38) == 0)) &&
     (*(int *)(*(int *)(param_4 + -0x14) + 9) < 2)) {
    local_48 = (double)CONCAT44(0x50cfe6,(undefined4)local_48);
    cVar2 = FUN_005606c0(*(undefined4 *)(param_4 + 0x14),*(undefined4 *)(param_4 + -0x10));
    if (cVar2 != '\0') {
      iVar3 = *(int *)(param_4 + -0x10);
      iVar6 = *(int *)(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + iVar3 * 0x38);
      if (iVar6 == 0) {
        local_48 = (double)CONCAT44(*(undefined4 *)(*(int *)(param_4 + 0x14) + 0x7a80),
                                    *(int *)(*(int *)(param_4 + 0x14) + 0x788c) + 0xc + iVar3 * 0x38
                                   );
        iStack_4c = (*(int *)(param_4 + -8) * 0xff) / 100;
        iVar3 = FUN_004b6854(*local_8,param_4 + -0x24,*(undefined4 *)(param_4 + -0x14),0xff);
        return iVar3;
      }
      local_48 = (double)CONCAT44(iVar6,*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + 0xc +
                                        iVar3 * 0x38);
      iStack_4c = (*(int *)(param_4 + -8) * 0xff) / 100;
      iVar3 = FUN_004b6854(*local_8,param_4 + -0x24,*(undefined4 *)(param_4 + -0x14),0xff);
      return iVar3;
    }
  }
  piVar7 = (int *)(param_4 + -0x20 + (uint)bVar9 * -8);
  local_1c = *(undefined4 *)(param_4 + -0x24);
  piVar8 = piVar7 + (uint)bVar9 * -2 + 1;
  aiStack_18[(uint)bVar9 * -2] = *piVar7;
  aiStack_18[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = *piVar8;
  (aiStack_18 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
       piVar8[(uint)bVar9 * -2 + 1];
  if (0 < *(int *)(param_4 + -8)) {
    if (*(char *)(param_4 + -0x25) == '\0') {
      if (-1 < *(int *)(param_4 + -0x10)) {
        local_48 = (double)CONCAT44(0x50d15d,(undefined4)local_48);
        iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + 0x14) + 0x788c));
        if (*(int *)(param_4 + -0x10) < iVar3) {
          iVar3 = *(int *)(param_4 + -0x10);
          if ((char)*(undefined2 *)
                     (*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + 0x1e + iVar3 * 0x38) == '\0') {
            iVar3 = *(int *)(param_4 + -0x10);
            sVar1 = *(short *)(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + 0x22 + iVar3 * 0x38);
            local_48 = (double)CONCAT44(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + iVar3 * 0x38,
                                        CONCAT31((int3)(char)((ushort)sVar1 >> 8),
                                                 PTR_DAT_00786700[sVar1]));
            iStack_4c = 0x50d216;
            uVar4 = FUN_0043b8dc(*local_8);
            iStack_4c = 0x50d230;
            FUN_00516320(uVar4,&local_1c,
                         *(undefined4 *)(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + iVar3 * 0x38)
                        );
          }
          else {
            sVar1 = *(short *)(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + 0x22 + iVar3 * 0x38);
            local_48 = (double)CONCAT44(*(int *)(*(int *)(param_4 + 0x14) + 0x788c) + iVar3 * 0x38,
                                        CONCAT31((int3)(char)((ushort)sVar1 >> 8),
                                                 PTR_DAT_00786700[sVar1]));
            iStack_4c = 0x50d1cf;
            FUN_00516968(*local_8,&local_1c,*(undefined4 *)(param_4 + -100));
          }
          *(undefined1 *)(param_4 + -1) = 1;
        }
      }
    }
    else if (-1 < *(int *)(param_4 + -0x10)) {
      local_48 = (double)CONCAT44(0x50d0f4,(undefined4)local_48);
      iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + 0x14) + 0x7890));
      if (*(int *)(param_4 + -0x10) < iVar3) {
        local_48 = (double)((ulonglong)(param_4 - 0x60) << 0x20);
        iStack_4c = 0x50d113;
        uVar4 = FUN_0043b8dc(*local_8);
        iStack_4c = 0x50d133;
        FUN_00516320(uVar4,&local_1c,
                     *(undefined4 *)
                      (*(int *)(*(int *)(param_4 + 0x14) + 0x7890) + *(int *)(param_4 + -0x10) * 0xc
                      ));
        *(undefined1 *)(param_4 + -1) = 1;
      }
    }
    if (aiStack_18[1] != -1) {
      local_48 = (double)CONCAT44(0x50d247,(undefined4)local_48);
      cVar2 = FUN_0043b9c8(*local_8);
      if (cVar2 == '\a') {
        local_48 = 5.41111543632919e-312;
        FUN_005239c8(*local_8,&local_1c,*(undefined4 *)(param_4 + -0x68));
      }
      else {
        local_48 = (double)CONCAT44(0x50d26f,(undefined4)local_48);
        FUN_0043b8dc(*local_8);
        local_48 = (double)CONCAT44(0x50d274,(undefined4)local_48);
        uVar4 = FUN_00436ed0();
        local_48 = (double)CONCAT44(0x50d282,(undefined4)local_48);
        FUN_00510860(uVar4,&local_1c,*(undefined4 *)(param_4 + -0x68));
      }
    }
  }
  if (0 < *(int *)(param_4 + -0xc)) {
    if (*(char *)(param_4 + -1) != '\0') {
      local_48 = (double)CONCAT44(0x50d2a9,(undefined4)local_48);
      local_48._4_4_ = FUN_0055aa68(param_4 + -0x24,1);
      local_48._0_4_ = 0x50d2b7;
      uVar5 = FUN_0055aa54(param_4 + -0x24,1);
      uVar4 = local_48._4_4_;
      local_48 = (double)CONCAT44(0x50d2bd,(undefined4)local_48);
      local_c = (int *)FUN_00515d88(uVar5,uVar4);
      local_48 = (double)CONCAT44(aiStack_18 + 5,&LAB_0050d3e0);
      iStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &iStack_4c;
      iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -0x6c));
      if (iVar3 < 1) {
        cVar2 = FUN_0043b9c8(local_c);
        if (cVar2 == '\a') {
          FUN_005239c8(local_c,param_4 + -0x24,*(undefined4 *)(param_4 + -0x68),0xff);
        }
        else {
          FUN_0043b8dc(local_c);
          uVar4 = FUN_00436ed0();
          FUN_00510860(uVar4,param_4 + -0x24,*(undefined4 *)(param_4 + -0x68));
        }
      }
      else {
        uVar13 = 0;
        uVar11 = 0;
        uVar4 = (**(code **)(*local_c + 0x20))();
        puVar10 = local_2c;
        uVar5 = (**(code **)(*local_c + 0x2c))();
        FUN_00407b64(0,0,uVar5,puVar10,uVar4);
        FUN_004b6004(local_c,local_2c,*(undefined4 *)(param_4 + -0x14),uVar11,uVar13);
      }
      uVar4 = (**(code **)(*local_c + 0x20))();
      puVar10 = local_2c;
      uVar5 = (**(code **)(*local_c + 0x2c))();
      FUN_00407b64(0,0,uVar5,puVar10,uVar4);
      puVar10 = local_2c;
      FUN_00407b80(*(undefined4 *)(param_4 + -0x24),*(undefined4 *)(param_4 + -0x20),local_34,
                   puVar10);
      puVar12 = local_34;
      uVar4 = FUN_0043da8c((*(int *)(param_4 + -8) * 0xff) / 100,0xff,100,puVar12);
      uVar4 = FUN_0043db50(uVar4,0);
      FUN_00512efc(*local_8,local_c,uVar4,puVar12,puVar10);
      uVar4 = local_48._4_4_;
      *in_FS_OFFSET = iStack_4c;
      local_48 = 3.744697859680245e-307;
      iVar3 = FUN_00414340(&local_c,iStack_4c,uVar4);
      return iVar3;
    }
    local_48 = (double)CONCAT44(0x50d3f2,(undefined4)local_48);
    iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -0x6c));
    if (iVar3 < 1) {
      local_48 = (double)CONCAT44(0x50d41c,(undefined4)local_48);
      cVar2 = FUN_0043b9c8(*local_8);
      if (cVar2 == '\a') {
        local_48 = 5.41111543866118e-312;
        FUN_005239c8(*local_8,param_4 + -0x24,*(undefined4 *)(param_4 + -0x68));
      }
      else {
        local_48 = (double)CONCAT44(0x50d447,(undefined4)local_48);
        FUN_0043b8dc(*local_8);
        local_48 = (double)CONCAT44(0x50d44c,(undefined4)local_48);
        uVar4 = FUN_00436ed0();
        local_48 = (double)CONCAT44(0x50d45d,(undefined4)local_48);
        FUN_00510860(uVar4,param_4 + -0x24,*(undefined4 *)(param_4 + -0x68));
      }
    }
    else {
      local_48 = 0.0;
      iStack_4c = 0x50d410;
      FUN_004b6004(*local_8,param_4 + -0x24,*(undefined4 *)(param_4 + -0x14));
    }
  }
  iVar3 = *(int *)(param_4 + -0xc) + *(int *)(param_4 + -8);
  if (iVar3 == 0) {
    if ((*(char *)(*(int *)(param_4 + -100) + 0x20) == '\0') && (*(int *)(param_4 + -0x70) != 0)) {
      if (*(int *)(param_4 + -0x70) == 0) {
        *(undefined4 *)(param_4 + -0x74) = *(undefined4 *)(*(int *)(param_4 + -100) + 0xc);
      }
      else if (*(int *)(param_4 + -0x70) == 100) {
        *(undefined4 *)(param_4 + -0x74) = *(undefined4 *)(param_4 + -0x68);
      }
      else {
        local_48 = (double)((float)*(int *)(param_4 + -0x70) / _DAT_0050d558);
        iStack_4c = 0x50d510;
        uVar4 = FUN_00515eb8(*(undefined4 *)(param_4 + -0x68),
                             *(undefined4 *)(*(int *)(param_4 + -100) + 0xc));
        *(undefined4 *)(param_4 + -0x74) = uVar4;
      }
      local_48 = 5.41111543987658e-312;
      iVar6 = FUN_005239c8(*local_8,param_4 + -0x24,*(undefined4 *)(param_4 + -0x74));
    }
    else {
      local_48 = 5.41111544001986e-312;
      iVar6 = FUN_005239c8(*local_8,param_4 + -0x24,*(undefined4 *)(param_4 + -0x68));
    }
  }
  else {
    iVar6 = iVar3 + -100;
    if (iVar3 - 1U < 99) {
      local_48 = (double)CONCAT44(*(undefined4 *)(param_4 + -0x68),0x50d49a);
      iVar6 = FUN_00523824(*local_8,param_4 + -0x24,
                           *(char *)(param_4 + -0xc) + *(char *)(param_4 + -8));
    }
  }
  return iVar6;
}

