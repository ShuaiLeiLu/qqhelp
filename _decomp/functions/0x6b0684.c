// rea decompile_all
// name: FUN_006b0684
// address: 0x6b0684
// body: available
// range: 0x6b0684-0x6b0864 inclusive
// range: 0x6b086f-0x6b0884 inclusive
// range: 0x6b088f-0x6b08cf inclusive
// range: 0x6b08da-0x6b0943 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b06d1 (push 0x6b0944 followed by fs-segment stack chaining); handler 0x6b0944 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b06e3 (push 0x6b08d0 followed by fs-segment stack chaining); handler 0x6b08d0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b0785 (push 0x6b0885 followed by fs-segment stack chaining); handler 0x6b0885 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b07b5 (push 0x6b0865 followed by fs-segment stack chaining); handler 0x6b0865 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b0684(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int extraout_EDX;
  undefined1 *extraout_EDX_00;
  int *in_FS_OFFSET;
  int iStack_c4;
  undefined1 *puStack_c0;
  undefined1 *puStack_bc;
  int iStack_b8;
  undefined1 *puStack_b4;
  undefined1 *puStack_b0;
  int *piStack_ac;
  undefined4 uStack_a8;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  int *local_6c;
  undefined1 local_64 [36];
  undefined4 local_40;
  int local_28;
  int local_24;
  int local_20;
  int *local_1c;
  int *local_18;
  int local_14;
  int local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_80 = 0;
  local_7c = 0;
  local_78 = 0;
  local_74 = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  local_1c = (int *)0x0;
  puStack_90 = (undefined1 *)0x6b06b8;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc510);
  puStack_90 = (undefined1 *)0x6b06c6;
  FUN_00405e38(&local_70,PTR_DAT_005e580c);
  puStack_94 = &LAB_006b0944;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  local_9 = 0;
  puStack_a0 = &LAB_006b08d0;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  uStack_a8 = 0x6b06fc;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BirdHelpList_006b09a0,
               s_http___mc__s_qq_com_cgi_bin_cgi__006b0960);
  local_40 = 5;
  uStack_a8 = 1;
  piStack_ac = &local_10;
  puStack_b0 = (undefined1 *)0x6b0716;
  FUN_0069a0c4(local_8,0x2e,local_64);
  if (local_10 == 0) {
    *in_FS_OFFSET = (int)piStack_ac;
  }
  else {
    puStack_b0 = (undefined1 *)0x6b0734;
    FUN_00405b74(&local_74,local_10);
    puStack_b0 = (undefined1 *)0x6b073f;
    FUN_005e5b04(local_74,&local_18);
    puStack_b0 = (undefined1 *)0x6b074f;
    (**(code **)(*local_18 + 0x24))(local_18,u_BirdList_006b09b4,&local_78);
    puStack_b0 = (undefined1 *)0x6b075a;
    FUN_00407318(&local_18,local_78);
    local_24 = 0;
    puStack_b0 = (undefined1 *)0x6b0767;
    FUN_004052dc(&local_14);
    puStack_b0 = (undefined1 *)0x6b0772;
    cVar2 = FUN_005e5b6c(local_18,&local_70);
    if (cVar2 != '\0') {
      do {
        puStack_b4 = &LAB_006b0885;
        iStack_b8 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_b8;
        puStack_bc = (undefined1 *)0x6b0796;
        puStack_b0 = local_64 + 0x60;
        iVar3 = FUN_00406858(*(undefined4 *)(local_8 + 0xf4));
        if (-1 < iVar3 + -1) {
          local_20 = 0;
          local_28 = iVar3;
          do {
            puStack_c0 = &LAB_006b0865;
            iStack_c4 = *in_FS_OFFSET;
            *in_FS_OFFSET = (int)&iStack_c4;
            puStack_bc = local_64 + 0x60;
            FUN_00405564(&local_7c,local_70);
            iVar4 = FUN_0040d2cc(local_7c);
            iVar3 = *(int *)(*(int *)(local_8 + 0xf4) + local_20 * 4);
            if ((extraout_EDX == *(int *)(iVar3 + 0x2c)) && (iVar4 == *(int *)(iVar3 + 0x28))) {
              if (DAT_0078d9f8 == 0) {
                *in_FS_OFFSET = iStack_c4;
                *in_FS_OFFSET = iStack_b8;
                *in_FS_OFFSET = (int)piStack_ac;
                goto LAB_006b08da;
              }
              (**(code **)(*local_6c + 0x8c))(local_6c,&local_80);
              FUN_005e5b04(local_80,&local_1c);
              iVar3 = (**(code **)(*local_1c + 0x34))(local_1c,u_rank_006b09cc);
              iVar4 = (**(code **)(*local_1c + 0x34))(local_1c,&PTR_LAB_006b09dc);
              iVar4 = iVar3 * 100 + iVar4;
              if (local_24 < iVar4) {
                local_24 = iVar4;
                FUN_00405564(&local_14,local_70);
              }
            }
            *in_FS_OFFSET = iStack_c4;
            local_20 = local_20 + 1;
            local_28 = local_28 + -1;
          } while (local_28 != 0);
        }
        puVar1 = puStack_b0;
        *in_FS_OFFSET = iStack_b8;
        puStack_b0 = (undefined1 *)0x6b0897;
        cVar2 = FUN_005e5c14(&local_70,iStack_b8,puVar1);
      } while (cVar2 != '\0');
      puStack_b0 = (undefined1 *)0x6b08a7;
      FUN_005e5c8c(&local_70);
    }
    if (local_14 != 0) {
      puStack_b0 = (undefined1 *)0x0;
      puStack_b4 = (undefined1 *)0x0;
      iStack_b8 = 0x6b08b9;
      puStack_b4 = (undefined1 *)FUN_0040d2cc(local_14);
      iStack_b8 = 0x6b08c3;
      puStack_b0 = extraout_EDX_00;
      local_9 = FUN_006b1fb4(local_8);
    }
    *in_FS_OFFSET = (int)piStack_ac;
  }
LAB_006b08da:
  puVar1 = puStack_98;
  *in_FS_OFFSET = (int)puStack_a0;
  puStack_98 = &LAB_006b094b;
  puStack_9c = (undefined1 *)0x6b08ef;
  FUN_004059e8(&local_80,puStack_a0,puVar1);
  puStack_9c = (undefined1 *)0x6b08f7;
  FUN_004052dc(&local_7c);
  puStack_9c = (undefined1 *)0x6b08ff;
  FUN_00407300(&local_78);
  puStack_9c = (undefined1 *)0x6b0907;
  FUN_004059e8(&local_74);
  puStack_9c = (undefined1 *)0x6b0915;
  FUN_00405f08(&local_70,PTR_DAT_005e580c);
  puStack_9c = (undefined1 *)0x6b0923;
  FUN_00405f08(local_64,PTR_DAT_006cc510);
  puStack_9c = (undefined1 *)0x6b0936;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,2);
  puStack_9c = (undefined1 *)0x6b0943;
  FUN_00405300(&local_14,2);
  return;
}

