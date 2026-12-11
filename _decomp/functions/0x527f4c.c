// rea decompile_all
// name: FUN_00527f4c
// address: 0x527f4c
// body: available
// range: 0x527f4c-0x52841a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x527f78 (push 0x52841b followed by fs-segment stack chaining); handler 0x52841b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00527f4c(int param_1,int param_2,byte param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  HWND pHVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  int aiStackY_1884 [1512];
  int *piVar9;
  undefined1 *puVar10;
  undefined4 uStack_d0;
  undefined1 *puStack_cc;
  undefined1 *puStack_c8;
  undefined1 local_b8 [16];
  int local_a8;
  int aiStack_a4 [3];
  undefined1 local_98 [8];
  int local_90;
  int local_8c;
  char local_68;
  undefined1 local_67;
  undefined4 local_64;
  int *local_60 [3];
  int local_54;
  int local_50 [3];
  short local_44;
  short local_42;
  short local_34;
  short local_32;
  short local_30;
  short local_2e;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int *local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 uStack_8;
  
  bVar8 = 0;
  puStack_c8 = (undefined1 *)0x527f6d;
  uStack_8._3_1_ = param_3;
  FUN_00405e38(local_60,PTR_DAT_004b5dc4);
  puStack_cc = &LAB_0052841b;
  uStack_d0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d0;
  puStack_c8 = (undefined1 *)(local_50 + 0x13);
  uVar2 = FUN_0056d940(param_1);
  cVar1 = FUN_005606c0(uVar2,*(undefined4 *)(param_1 + 0x30));
  if (((cVar1 != '\0') && (*(int *)(param_1 + 0x4c) != 0)) && (*(int *)(param_1 + 0x44) != 0)) {
    iVar3 = FUN_0056d940(param_1);
    FUN_0040616c(local_60,*(int *)(iVar3 + 0x788c) + *(int *)(param_1 + 0x30) * 0x38,
                 PTR_DAT_004b5dc4);
    if (local_2c != 0) {
      local_67 = 0;
      local_64 = 0;
      iVar3 = *(int *)(param_1 + 0x44);
      if (*(int *)(iVar3 + 0x30) == 0) {
        cVar1 = FUN_00404544(iVar3,PTR_LAB_00455f20);
        if (cVar1 == '\0') goto LAB_005283ff;
        pHVar4 = (HWND)FUN_00460b1c(iVar3);
        pHVar4 = GetParent(pHVar4);
        FUN_0050c810(local_98,pHVar4,0);
      }
      else {
        FUN_0050c97c(local_98,*(int *)(iVar3 + 0x30),0);
      }
      local_10 = *(int *)(*(int *)(param_1 + 0x44) + 0x48);
      local_14 = *(int *)(*(int *)(param_1 + 0x44) + 0x4c);
      iVar3 = (int)local_34;
      local_20 = (int)local_32;
      local_24 = (int)local_30;
      local_28 = (int)local_2e;
      if ((local_44 == 0) && (local_60[0] != (int *)0x0)) {
        local_42 = 1;
        local_44 = 3;
        uVar2 = (**(code **)(*local_60[0] + 0x20))();
        piVar9 = &local_a8;
        uVar5 = (**(code **)(*local_60[0] + 0x2c))();
        FUN_00407b64(0,0,uVar5,piVar9,uVar2);
        local_54 = local_a8;
        local_50[(uint)bVar8 * -2] = aiStack_a4[(uint)bVar8 * -2];
        local_50[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
             aiStack_a4[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
        (local_50 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
             (aiStack_a4 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
      }
      if (local_68 == '\x02') {
        local_90 = local_90 + *(int *)(*(int *)(param_1 + 0x44) + 0x40);
        local_8c = local_8c + *(int *)(*(int *)(param_1 + 0x44) + 0x44);
      }
      if (local_44 <= param_2) {
        param_2 = local_44 + -1;
      }
      iVar6 = FUN_004b5f40(local_60);
      iVar7 = (int)((longlong)iVar6 * (longlong)param_2);
      local_18 = FUN_004b5f78(local_60,(int)((ulonglong)((longlong)iVar6 * (longlong)param_2) >>
                                            0x20));
      iVar6 = FUN_004b5f40(local_60);
      local_c = (iVar6 - iVar3) - local_24;
      if (local_60[0] == (int *)0x0) {
        iVar6 = FUN_0056d940(param_1);
        local_1c = *(int **)(iVar6 + 0x7a80);
      }
      else {
        local_1c = local_60[0];
      }
      if (local_42 == 0) {
        if ((uStack_8._3_1_ & 1) != 0) {
          FUN_00407b64(local_54 + iVar7,local_50[0],local_54 + iVar7 + iVar3 + -1,&local_a8,
                       local_50[0] + local_20 + -1);
          FUN_005279d0(local_1c,0,0,param_1,local_98,&local_a8);
        }
        if ((uStack_8._3_1_ & 2) != 0) {
          FUN_00407b64(local_54 + iVar7,local_50[2] - local_28,local_54 + iVar7 + iVar3 + -1,
                       &local_a8,local_50[2] + -1);
          FUN_005279d0(local_1c,0,local_14 - local_28,param_1,local_98,&local_a8);
        }
        if ((uStack_8._3_1_ & 8) != 0) {
          FUN_00407b64(local_54 + iVar7 + iVar3 + local_c,local_50[2] - local_28,
                       local_54 + iVar7 + iVar3 + local_c + local_24 + -1,&local_a8,local_50[2] + -1
                      );
          FUN_005279d0(local_1c,local_10 - local_24,local_14 - local_28,param_1,local_98,&local_a8);
        }
        if ((uStack_8._3_1_ & 4) != 0) {
          FUN_00407b64(local_54 + iVar7 + iVar3 + local_c,local_50[0],
                       local_54 + iVar7 + iVar3 + local_c + local_24 + -1,&local_a8,
                       local_50[0] + local_20 + -1);
          FUN_005279d0(local_1c,local_10 - local_24,0,param_1,local_98,&local_a8);
        }
      }
      else {
        if ((uStack_8._3_1_ & 1) != 0) {
          puVar10 = local_98;
          iVar6 = param_1;
          FUN_00407b64(local_54 + iVar7,local_50[0],local_54 + iVar7 + iVar3,&local_a8,
                       local_50[0] + local_20);
          piVar9 = &local_a8;
          FUN_00407b64(0,0,iVar3 + 1,local_b8,local_20 + 1);
          FUN_00527c50(local_b8,piVar9,local_1c,iVar6,puVar10);
        }
        if ((uStack_8._3_1_ & 2) != 0) {
          puVar10 = local_98;
          iVar6 = param_1;
          FUN_00407b64(local_54 + iVar7,(local_50[0] + local_18) - local_28,local_54 + iVar7 + iVar3
                       ,&local_a8,local_50[0] + local_18);
          piVar9 = &local_a8;
          FUN_00407b64(0,local_14 - local_28,iVar3,local_b8,local_14);
          FUN_00527c50(local_b8,piVar9,local_1c,iVar6,puVar10);
        }
        if ((uStack_8._3_1_ & 8) != 0) {
          puVar10 = local_98;
          iVar6 = param_1;
          FUN_00407b64(local_54 + iVar7 + iVar3 + local_c,(local_50[0] + local_18) - local_28,
                       local_54 + iVar7 + iVar3 + local_c + local_24,&local_a8,
                       local_50[0] + local_18);
          piVar9 = &local_a8;
          FUN_00407b64(local_10 - local_24,local_14 - local_28,local_10,local_b8,local_14);
          FUN_00527c50(local_b8,piVar9,local_1c,iVar6,puVar10);
        }
        if ((uStack_8._3_1_ & 4) != 0) {
          puVar10 = local_98;
          FUN_00407b64(local_54 + iVar7 + iVar3 + local_c,local_50[0],
                       local_54 + iVar7 + iVar3 + local_c + local_24,&local_a8,
                       local_50[0] + local_20);
          piVar9 = &local_a8;
          FUN_00407b64(local_10 - local_24,0,local_10,local_b8,local_20);
          FUN_00527c50(local_b8,piVar9,local_1c,param_1,puVar10);
        }
      }
    }
  }
LAB_005283ff:
  puVar10 = puStack_c8;
  *in_FS_OFFSET = uStack_d0;
  puStack_c8 = &LAB_00528422;
  puStack_cc = (undefined1 *)0x52841a;
  FUN_00405f08(local_60,PTR_DAT_004b5dc4,puVar10);
  return;
}

