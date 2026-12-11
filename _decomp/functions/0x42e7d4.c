// rea decompile_all
// name: FUN_0042e7d4
// address: 0x42e7d4
// body: available
// range: 0x42e7d4-0x42ea12 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e802 (push 0x42eaef followed by fs-segment stack chaining); handler 0x42eaef lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e827 (push 0x42eacd followed by fs-segment stack chaining); handler 0x42eacd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e835 (push 0x42ea8e followed by fs-segment stack chaining); handler 0x42ea8e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e90b (push 0x42ea33 followed by fs-segment stack chaining); handler 0x42ea33 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e953 (push 0x42ea13 followed by fs-segment stack chaining); handler 0x42ea13 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042e7d4(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  undefined1 local_15;
  int local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_34 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  puStack_48 = &LAB_0042eaef;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x42e80d;
  local_c = param_2;
  local_8 = param_1;
  FUN_0042ebc0(param_1);
  local_10 = (int *)0x0;
  puStack_50 = (undefined1 *)0x42e81c;
  (**(code **)(*DAT_0078abfc + 0x14))();
  puStack_54 = &LAB_0042eacd;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_60 = &LAB_0042ea8e;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  uStack_68 = 0x42e846;
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0x24))(local_8,&local_15,&local_14);
  if (local_c == (int *)0x0) {
    uStack_68 = 0x42e857;
    FUN_0042ebe4(local_8,&local_20);
    uStack_68 = 0x42e85f;
    iVar2 = FUN_00427fdc(local_20);
    uStack_68 = 0x42e866;
    local_10 = (int *)(**(code **)(iVar2 + 0x2c))(iVar2,1,0);
    uStack_68 = 0x42e874;
    FUN_0042ebe4(local_8,&local_24);
    uStack_68 = 0x42e87f;
    (**(code **)(*local_10 + 0x18))(local_10,local_24);
  }
  else {
    local_10 = local_c;
    uStack_68 = 0x42e892;
    FUN_0042ebe4(local_8,&local_28);
    if ((*(byte *)(local_10 + 7) & 0x10) == 0) {
      *(ushort *)(local_10 + 7) = *(ushort *)(local_10 + 7) | 1;
      *(ushort *)(local_10 + 7) = *(ushort *)(local_10 + 7) | 2;
      uStack_68 = 0x42e8c3;
      FUN_0042ebe4(local_8,&local_34);
      uStack_68 = 0x42e8ce;
      FUN_0042e774(local_34,&local_30);
      uStack_68 = 0x42e8d9;
      (**(code **)(*local_10 + 0x18))(local_10,local_30);
    }
    else {
      uStack_68 = 0x42e8a6;
      FUN_0042ebe4(local_8,&local_2c);
    }
  }
  local_8[6] = (int)local_10;
  uStack_68 = 1;
  puStack_6c = (undefined1 *)0x42e8ec;
  uVar3 = FUN_004042f0(local_10);
  puStack_6c = (undefined1 *)0x42e8fa;
  iVar2 = FUN_00427d2c(PTR_DAT_00426d4c,1,uVar3);
  local_8[0x1d] = iVar2;
  puStack_70 = &LAB_0042ea33;
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  local_8[7] = (int)local_10;
  puStack_78 = (undefined1 *)0x42e91c;
  puStack_6c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00407a64();
  local_1c = *(int *)(iVar2 + 8);
  if (local_1c == 0) {
    puStack_78 = (undefined1 *)0x42e942;
    iVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    local_8[0xd] = iVar2;
  }
  else {
    local_8[0xd] = local_1c;
  }
  puStack_7c = &LAB_0042ea13;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puStack_78 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00428dc0(local_8[0xd],local_8[6]);
  if (iVar2 < 0) {
    FUN_00428b94(local_8[0xd],local_8[6]);
  }
  local_8[10] = local_8[6];
  *(ushort *)(local_8[6] + 0x1c) = *(ushort *)(local_8[6] + 0x1c) | 1;
  *(ushort *)(local_8[6] + 0x1c) = *(ushort *)(local_8[6] + 0x1c) | 2;
  (**(code **)(*(int *)local_8[6] + 0x14))((int *)local_8[6],local_8);
  *(ushort *)(local_8[6] + 0x1c) = *(ushort *)(local_8[6] + 0x1c) & 0xfffd;
  if ((local_1c == 0) && (iVar2 = *(int *)(local_8[0xd] + 8), -1 < iVar2 + -1)) {
    local_14 = 0;
    do {
      piVar4 = (int *)FUN_00428d5c(local_8[0xd],local_14);
      (**(code **)(*piVar4 + 0xc))();
      local_14 = local_14 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_78;
  *in_FS_OFFSET = uStack_80;
  puStack_78 = &LAB_0042ea1a;
  if (local_1c == 0) {
    puStack_7c = (undefined1 *)0x42ea0a;
    FUN_004043ac(local_8[0xd],uStack_80,puVar1);
  }
  local_8[0xd] = 0;
  return;
}

