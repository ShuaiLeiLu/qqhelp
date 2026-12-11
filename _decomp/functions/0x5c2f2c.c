// rea decompile_all
// name: FUN_005c2f2c
// address: 0x5c2f2c
// body: available
// range: 0x5c2f2c-0x5c307d inclusive
// range: 0x5c30a2-0x5c3212 inclusive
// range: 0x5c321a-0x5c3262 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c2f4f (push 0x5c3263 followed by fs-segment stack chaining); handler 0x5c3263 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c2fe0 (push 0x5c309b followed by fs-segment stack chaining); handler 0x5c309b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c2fff (push 0x5c307e followed by fs-segment stack chaining); handler 0x5c307e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c3187 (push 0x5c3213 followed by fs-segment stack chaining); handler 0x5c3213 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c2f2c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uVar6;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 *local_18;
  uint local_14;
  int local_10;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_34 = 0;
  local_2c = 0;
  local_28 = 0;
  puStack_40 = &LAB_005c3263;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x5c2f60;
  local_8 = param_1;
  FUN_00406b60(&local_28,PTR_DAT_005952f4);
  puStack_48 = (undefined1 *)0x5c2f6b;
  FUN_005c2cb0(local_8,&local_2c);
  puStack_48 = (undefined1 *)0x5c2f73;
  local_14 = FUN_0040559c(local_2c);
  local_10 = (int)local_14 >> 0x1f;
  if (*(int *)(local_8 + 0x20) == 0) {
    puStack_48 = (undefined1 *)0x5c30ad;
    iVar2 = FUN_0040559c(*(undefined4 *)(local_8 + 0x24));
    if (iVar2 < 1) {
      bVar5 = 0xfffffffd < local_14;
      local_14 = local_14 + 2;
      local_10 = local_10 + (uint)bVar5;
    }
    else {
      puStack_48 = (undefined1 *)0x0;
      puStack_4c = (undefined1 *)0x5c30cc;
      iVar2 = FUN_0059766c(*(undefined4 *)(local_8 + 0x18),&PTR_DAT_00781c58,4);
      if (iVar2 < 1) {
        puStack_48 = (undefined1 *)0x5c30dd;
        puStack_48 = (undefined1 *)FUN_0040559c(*(undefined4 *)(local_8 + 0x24));
        puStack_4c = (undefined1 *)0x5c30e9;
        uVar6 = thunk_FUN_004057a8(local_8 + 0x24);
        puVar1 = puStack_48;
        puStack_48 = (undefined1 *)0x5c30f2;
        FUN_005999dc(uVar6,puVar1,&local_28);
        puStack_48 = (undefined1 *)0x5c3100;
        FUN_005beeb8(*(undefined4 *)(local_8 + 0x10),&local_30);
        puStack_48 = (undefined1 *)local_30;
        puStack_4c = (undefined1 *)0x5c310c;
        FUN_00597250(&local_34);
        puVar1 = puStack_48;
        puStack_48 = (undefined1 *)0x5c3118;
        FUN_005957d0(&local_28,puVar1,local_34);
        puStack_48 = (undefined1 *)0x5c3120;
        uVar3 = FUN_00406858(local_28);
        bVar5 = CARRY4(uVar3,local_14);
        uVar4 = uVar3 + local_14;
        local_14 = uVar4 + 2;
        local_10 = ((int)uVar3 >> 0x1f) + local_10 + (uint)bVar5 + (uint)(0xfffffffd < uVar4);
      }
      else {
        if ((iVar2 != 1) && (iVar2 != 2)) {
          puStack_48 = (undefined1 *)0x5c3179;
          local_18 = (undefined4 *)FUN_0040437c(PTR_LAB_005956ec,1);
          puStack_4c = &LAB_005c3213;
          uStack_50 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_50;
          puStack_54 = (undefined1 *)0x5c3195;
          puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
          puStack_54 = (undefined1 *)FUN_0040559c(*(undefined4 *)(local_8 + 0x24));
          puStack_58 = (undefined1 *)0x5c31a1;
          uVar6 = thunk_FUN_004057a8(local_8 + 0x24);
          puVar1 = puStack_54;
          puStack_54 = (undefined1 *)0x5c31aa;
          FUN_005999dc(uVar6,puVar1,&local_28);
          if (iVar2 == 3) {
            puStack_54 = (undefined1 *)0x5c31bf;
            FUN_005c0f7c(PTR_PTR_005c1b80,local_28,local_18);
            puStack_54 = (undefined1 *)0x5c31c6;
            uVar3 = (**(code **)*local_18)();
            bVar5 = CARRY4(uVar3,local_14);
            local_14 = uVar3 + local_14;
            local_10 = extraout_EDX_03 + local_10 + (uint)bVar5;
          }
          else {
            puStack_54 = (undefined1 *)0x5c31e4;
            FUN_005c0f7c(PTR_PTR_005c1860,local_28,local_18);
            puStack_54 = (undefined1 *)0x5c31eb;
            uVar3 = (**(code **)*local_18)();
            bVar5 = CARRY4(uVar3,local_14);
            uVar3 = uVar3 + local_14;
            local_14 = uVar3 + 2;
            local_10 = extraout_EDX_04 + local_10 + (uint)bVar5 + (uint)(0xfffffffd < uVar3);
          }
          puVar1 = puStack_48;
          *in_FS_OFFSET = uStack_50;
          puStack_48 = (undefined1 *)0x5c322c;
          puStack_4c = (undefined1 *)0x5c3212;
          FUN_004043ac(local_18,uStack_50,puVar1);
          return;
        }
        puStack_48 = (undefined1 *)0x5c3151;
        uVar3 = FUN_0040559c(*(undefined4 *)(local_8 + 0x24));
        bVar5 = CARRY4(uVar3,local_14);
        uVar4 = uVar3 + local_14;
        local_14 = uVar4 + 2;
        local_10 = ((int)uVar3 >> 0x1f) + local_10 + (uint)bVar5 + (uint)(0xfffffffd < uVar4);
      }
    }
  }
  else {
    puStack_48 = (undefined1 *)0x0;
    puStack_4c = (undefined1 *)0x5c2f9e;
    iVar2 = FUN_0059766c(*(undefined4 *)(local_8 + 0x18),&PTR_DAT_00781c58,4);
    if (2 < iVar2) {
      puStack_48 = (undefined1 *)0x5c2fd2;
      local_18 = (undefined4 *)FUN_0040437c(PTR_LAB_005956ec,1);
      puStack_4c = &LAB_005c309b;
      uStack_50 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_50;
      puStack_54 = (undefined1 *)0x5c2fee;
      puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
      local_24 = FUN_0042bac8(*(undefined4 *)(local_8 + 0x20));
      puStack_58 = &LAB_005c307e;
      uStack_5c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_5c;
      local_20 = extraout_EDX_00;
      if (iVar2 == 3) {
        uVar6 = 0xffffffff;
        puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005c1060(PTR_PTR_005c1b80,*(undefined4 *)(local_8 + 0x20),local_18);
        uVar3 = (**(code **)*local_18)();
        bVar5 = CARRY4(uVar3,local_14);
        local_14 = uVar3 + local_14;
        local_10 = extraout_EDX_01 + local_10 + (uint)bVar5;
      }
      else {
        uVar6 = 0xffffffff;
        puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005c1060(PTR_PTR_005c1860,*(undefined4 *)(local_8 + 0x20),local_18);
        uVar3 = (**(code **)*local_18)();
        bVar5 = CARRY4(uVar3,local_14);
        uVar3 = uVar3 + local_14;
        local_14 = uVar3 + 2;
        local_10 = extraout_EDX_02 + local_10 + (uint)bVar5 + (uint)(0xfffffffd < uVar3);
      }
      puVar1 = puStack_58;
      *in_FS_OFFSET = uVar6;
      puStack_58 = &LAB_005c3085;
      uStack_5c = local_20;
      FUN_0042bae8(*(undefined4 *)(local_8 + 0x20),uVar6,puVar1,local_24);
      return;
    }
    puStack_48 = (undefined1 *)0x5c2faf;
    uVar3 = (**(code **)**(undefined4 **)(local_8 + 0x20))();
    bVar5 = CARRY4(uVar3,local_14);
    uVar3 = uVar3 + local_14;
    local_14 = uVar3 + 2;
    local_10 = extraout_EDX + local_10 + (uint)bVar5 + (uint)(0xfffffffd < uVar3);
  }
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_005c326a;
  puStack_40 = (undefined1 *)0x5c324c;
  FUN_00405f54(&local_34,PTR_DAT_00595348,2);
  puStack_40 = (undefined1 *)0x5c3254;
  FUN_004052dc(&local_2c);
  puStack_40 = (undefined1 *)0x5c3262;
  FUN_00406b60(&local_28,PTR_DAT_005952f4);
  return;
}

