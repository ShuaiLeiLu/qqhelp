// rea decompile_all
// name: FUN_0042d920
// address: 0x42d920
// body: available
// range: 0x42d920-0x42dace inclusive
// range: 0x42daf1-0x42db10 inclusive
// range: 0x42db18-0x42db40 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d945 (push 0x42db41 followed by fs-segment stack chaining); handler 0x42db41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d989 (push 0x42db11 followed by fs-segment stack chaining); handler 0x42db11 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d9c3 (push 0x42dacf followed by fs-segment stack chaining); handler 0x42dacf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042d920(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int *local_18;
  int *local_14;
  byte local_d;
  int *local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  puVar6 = (undefined1 *)((int)register0x00000010 + -4);
  puVar7 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_20 = 0;
  local_8 = 0;
  puStack_40 = &LAB_0042db41;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x42d956;
  local_14 = param_2;
  local_c = param_1;
  (**(code **)(*param_1 + 0x24))(param_1,&local_d,&local_24);
  puStack_48 = (undefined1 *)0x42d961;
  FUN_0042ebe4(local_c,&local_1c);
  puStack_48 = (undefined1 *)0x42d96c;
  FUN_0042ebe4(local_c,&local_20);
  iVar1 = local_c[0xb];
  iVar2 = local_c[7];
  puStack_4c = &LAB_0042db11;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  local_18 = local_14;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  if (local_14 == (int *)0x0) {
    if ((local_d & 1) == 0) {
      puStack_58 = (undefined1 *)0x42d9ad;
      puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
      puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0042d6cc();
    }
    else {
      puStack_58 = (undefined1 *)0x42d9a4;
      puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
      puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0042d87c();
    }
  }
  if (local_18 != (int *)0x0) {
    puStack_58 = &LAB_0042dacf;
    uStack_5c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_5c;
    puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0042d56c(local_18);
    *(ushort *)(local_18 + 7) = *(ushort *)(local_18 + 7) | 1;
    FUN_0042d5e4(DAT_0042db54,1,puVar5);
    if ((local_d & 1) == 0) {
      puVar4 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0042d7dc();
    }
    puVar5 = puStack_54;
    if (local_18 == (int *)0x0) {
      *in_FS_OFFSET = uStack_5c;
      puStack_54 = (undefined1 *)0x42da07;
      FUN_00404cfc(0,uStack_5c,puVar5);
      puVar4 = puStack_3c;
      *in_FS_OFFSET = uStack_44;
      puStack_3c = &LAB_0042db48;
      puStack_40 = (undefined1 *)0x42db32;
      FUN_00405300(&local_20,2,puVar4);
      puStack_40 = (undefined1 *)0x42db40;
      FUN_00406b60(&local_8,PTR_DAT_0042d50c);
      return;
    }
    if ((*(byte *)((int)local_18 + 0x1d) & 2) != 0) {
      local_c[7] = (int)local_18;
    }
    *(ushort *)(local_18 + 7) = *(ushort *)(local_18 + 7) | 2;
    FUN_0042d5e4(DAT_0042db58,1,puVar4,(int)register0x00000010 + -4);
    (**(code **)(*local_18 + 0x14))(local_18,local_c);
    *(ushort *)(local_18 + 7) = *(ushort *)(local_18 + 7) & 0xfffd;
    FUN_0042d5e4(DAT_0042db58,0);
    if ((local_d & 2) != 0) {
      FUN_004045b4(local_c[0xb],local_18,local_24);
    }
    if (((local_d & 1) == 0) && ((*(byte *)((int)local_18 + 0x1d) & 2) == 0)) {
      FUN_0042d530(local_18);
      FUN_00428b94(local_c[0xd],local_18,puVar7);
    }
    else {
      iVar3 = FUN_00428dc0(local_c[0xd],local_18);
      if (iVar3 < 0) {
        FUN_0042d530(local_18);
        FUN_00428b94(local_c[0xd],local_18,puVar6);
      }
    }
    *in_FS_OFFSET = uStack_5c;
  }
  *in_FS_OFFSET = uStack_50;
  local_c[0xb] = iVar1;
  local_c[7] = iVar2;
  return;
}

