// rea decompile_all
// name: FUN_004a7624
// address: 0x4a7624
// body: available
// range: 0x4a7624-0x4a774c inclusive
// range: 0x4a7752-0x4a7a40 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a767b (push 0x4a7a41 followed by fs-segment stack chaining); handler 0x4a7a41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a7624(char *param_1,char *param_2,char *param_3,int param_4)

{
  undefined4 *puVar1;
  char cVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  uint *puVar6;
  char cVar7;
  uint uVar8;
  int extraout_EDX;
  uint uVar9;
  uint uVar10;
  undefined4 *in_FS_OFFSET;
  bool bVar11;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  int local_3c;
  int local_38;
  int local_34;
  undefined1 local_2c [8];
  undefined1 local_24 [4];
  uint *local_20;
  undefined1 local_1c [8];
  undefined1 local_14 [8];
  char *local_c;
  undefined4 local_8;
  
  puStack_4c = (undefined1 *)0x4a7646;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405e38(local_14,PTR_LAB_004a5d10);
  puStack_4c = (undefined1 *)0x4a7654;
  FUN_00405e38(local_1c,PTR_LAB_004a5d10);
  puStack_4c = (undefined1 *)0x4a7662;
  FUN_00405e38(local_24,PTR_LAB_004a5d10);
  puStack_4c = (undefined1 *)0x4a7670;
  FUN_00405e38(local_2c,PTR_LAB_004a5d10);
  puStack_50 = &LAB_004a7a41;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  cVar2 = *local_8;
  cVar3 = *local_c;
  puStack_4c = local_14 + 0x10;
  FUN_004a6d68(local_8);
  FUN_004a6d68(local_c);
  FUN_004a6d6c(local_8,param_4);
  FUN_004a6d6c(local_c,local_24);
  cVar7 = FUN_004a6730(local_8,local_c);
  if (cVar7 == '\x01') {
    FUN_004a64a4(&DAT_004a7a5c,param_3);
  }
  else {
    local_34 = **(int **)(local_8 + 4) - **(int **)(local_c + 4);
    FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,local_34 + 2);
    piVar4 = *(int **)(param_3 + 4);
    *piVar4 = local_34 + 1;
    piVar4[1] = local_34 + 1 >> 0x1f;
    if (0 < local_34) {
      local_38 = 1;
      local_3c = local_34;
      do {
        FUN_004a7598(local_24);
        iVar5 = *(int *)(param_3 + 4);
        *(undefined4 *)(iVar5 + local_38 * 8) = 0;
        *(undefined4 *)(iVar5 + 4 + local_38 * 8) = 0;
        local_38 = local_38 + 1;
        local_3c = local_3c + -1;
      } while (local_3c != 0);
    }
    local_34 = local_34 + 1;
    iVar5 = *(int *)(param_3 + 4);
    *(undefined4 *)(iVar5 + local_34 * 8) = 0;
    *(undefined4 *)(iVar5 + 4 + local_34 * 8) = 0;
LAB_004a7903:
    while (cVar7 = FUN_004a6730(param_4,local_c), cVar7 != '\x01') {
      while (cVar7 = FUN_004a6730(param_4,local_24), cVar7 != '\x01') {
        uVar10 = (*(uint **)(param_4 + 4))[1];
        if (uVar10 == local_20[1]) {
          if (**(uint **)(param_4 + 4) <= *local_20) goto LAB_004a77cb;
LAB_004a776a:
          uVar8 = FUN_004063fc(0x80000000,0,local_20,
                               *(undefined4 *)(*(int *)(param_4 + 4) + **(int **)(param_4 + 4) * 8),
                               *(undefined4 *)
                                (*(int *)(param_4 + 4) + 4 + **(int **)(param_4 + 4) * 8));
          puVar6 = (uint *)(*(int *)(param_4 + 4) + (**(int **)(param_4 + 4) + -1) * 8);
          uVar10 = *puVar6;
          uVar10 = FUN_00406420(uVar10 + uVar8,puVar6[1] + extraout_EDX + (uint)CARRY4(uVar10,uVar8)
                               );
        }
        else {
          if ((int)local_20[1] < (int)uVar10) goto LAB_004a776a;
LAB_004a77cb:
          uVar10 = local_20[*local_20 * 2];
          puVar1 = (undefined4 *)(*(int *)(param_4 + 4) + **(int **)(param_4 + 4) * 8);
          uVar10 = FUN_00406420(*puVar1,puVar1[1],local_20,uVar10 + 1,
                                (local_20 + *local_20 * 2)[1] + (uint)(0xfffffffe < uVar10));
        }
        if (uVar10 == 0) {
          puVar6 = (uint *)(*(int *)(param_3 + 4) + local_34 * 8);
          uVar10 = puVar6[1];
          uVar8 = *puVar6;
          iVar5 = *(int *)(param_3 + 4);
          *(uint *)(iVar5 + local_34 * 8) = uVar8 + 1;
          *(uint *)(iVar5 + 4 + local_34 * 8) = uVar10 + (0xfffffffe < uVar8);
          FUN_004a6df8(param_4,local_24);
        }
        else {
          FUN_004a6d6c(local_24,local_2c);
          FUN_004a6b7c(local_2c);
          FUN_004a6df8(param_4,local_2c);
          puVar6 = (uint *)(*(int *)(param_3 + 4) + local_34 * 8);
          uVar8 = puVar6[1];
          uVar9 = *puVar6;
          iVar5 = *(int *)(param_3 + 4);
          *(uint *)(iVar5 + local_34 * 8) = uVar9 + uVar10;
          *(uint *)(iVar5 + 4 + local_34 * 8) =
               uVar8 + ((int)uVar10 >> 0x1f) + (uint)CARRY4(uVar9,uVar10);
          cVar7 = FUN_004a6730(param_4,local_2c);
          if (cVar7 != '\x01') {
            puVar6 = (uint *)(*(int *)(param_3 + 4) + local_34 * 8);
            uVar8 = puVar6[1];
            uVar9 = *puVar6;
            iVar5 = *(int *)(param_3 + 4);
            *(uint *)(iVar5 + local_34 * 8) = uVar9 + uVar10;
            *(uint *)(iVar5 + 4 + local_34 * 8) =
                 uVar8 + ((int)uVar10 >> 0x1f) + (uint)CARRY4(uVar9,uVar10);
            FUN_004a6df8(param_4,local_2c);
          }
        }
      }
      uVar10 = (*(uint **)(param_4 + 4))[1];
      if (uVar10 != local_20[1]) goto LAB_004a78e7;
      if (**(uint **)(param_4 + 4) <= *local_20) goto LAB_004a78e9;
    }
  }
  for (uVar10 = **(uint **)(param_3 + 4); 1 < (int)uVar10; uVar10 = uVar10 - 1) {
    bVar11 = false;
    if (*(int *)(*(int *)(param_3 + 4) + 4 + uVar10 * 8) == 0) {
      bVar11 = *(int *)(*(int *)(param_3 + 4) + uVar10 * 8) == 0;
    }
    if (!bVar11) break;
  }
  uVar9 = (int)uVar10 >> 0x1f;
  uVar8 = (*(uint **)(param_3 + 4))[1];
  if (uVar8 == uVar9) {
    if (**(uint **)(param_3 + 4) <= uVar10) goto LAB_004a7981;
  }
  else if ((int)uVar8 <= (int)uVar9) goto LAB_004a7981;
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,uVar10 + 1);
  puVar6 = *(uint **)(param_3 + 4);
  *puVar6 = uVar10;
  puVar6[1] = uVar9;
  uVar10 = uVar9;
LAB_004a7981:
  *param_3 = '\x01';
  FUN_004a671c(local_24,uVar10);
  FUN_004a64a4(&DAT_004a7a5c,local_1c);
  FUN_004a64a4(&DAT_004a7a68,local_14);
  if (cVar2 == '\0') {
    cVar7 = FUN_004a6730(param_4,local_1c);
    if (cVar7 != '\x02') {
      FUN_004a6800(param_3,local_14,local_24);
      FUN_004a6d6c(local_24,param_3);
      FUN_004a671c(local_24);
      FUN_004a6b54(local_c,param_4,local_24);
      FUN_004a6d6c(local_24,param_4);
    }
    if (cVar3 == '\x01') {
      *param_3 = '\0';
    }
  }
  else {
    *param_3 = cVar3;
  }
  FUN_004a671c(local_14);
  FUN_004a671c(local_1c);
  *local_8 = cVar2;
  *local_c = cVar3;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_004a7a48;
  puStack_50 = (undefined1 *)0x4a7a40;
  FUN_00405f54(local_2c,PTR_LAB_004a5d10,4);
  return;
LAB_004a78e7:
  if ((int)uVar10 <= (int)local_20[1]) {
LAB_004a78e9:
    cVar7 = FUN_004a6730(local_24,local_c);
    if (cVar7 != '\x02') {
      FUN_004a6dac(local_24);
      local_34 = local_34 + -1;
    }
  }
  goto LAB_004a7903;
}

