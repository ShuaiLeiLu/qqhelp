// rea decompile_all
// name: FUN_005c3278
// address: 0x5c3278
// body: available
// range: 0x5c3278-0x5c3359 inclusive
// range: 0x5c3371-0x5c349d inclusive
// range: 0x5c34b5-0x5c34f2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c3293 (push 0x5c34f3 followed by fs-segment stack chaining); handler 0x5c34f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c3300 (push 0x5c335a followed by fs-segment stack chaining); handler 0x5c335a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c33a3 (push 0x5c349e followed by fs-segment stack chaining); handler 0x5c349e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c3278(int param_1,undefined1 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffbc;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_005c34f3;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x5c32a4;
  FUN_00406b60(&local_c,PTR_DAT_005952f4);
  local_8 = 0;
  *param_2 = 0;
  if (*(int *)(param_1 + 0x20) == 0) {
    puStack_30 = (undefined1 *)0x5c3381;
    iVar1 = FUN_0040559c(*(undefined4 *)(param_1 + 0x24));
    if (0 < iVar1) {
      puStack_30 = (undefined1 *)0x5c3395;
      local_8 = FUN_0040437c(PTR_PTR_00426a34,1);
      puStack_34 = &LAB_005c349e;
      uStack_38 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_38;
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      uVar2 = FUN_0040559c(*(undefined4 *)(param_1 + 0x24));
      uVar3 = thunk_FUN_004057a8(param_1 + 0x24);
      FUN_005999dc(uVar3,uVar2,&local_c);
      iVar1 = FUN_0059766c(*(undefined4 *)(param_1 + 0x18),&PTR_DAT_00781c58,4,0);
      if (iVar1 < 1) {
        FUN_005beeb8(*(undefined4 *)(param_1 + 0x10),&local_10);
        uVar2 = local_10;
        FUN_00597250(&local_14);
        FUN_005957d0(&local_c,uVar2,local_14);
        FUN_00599da8(local_8,local_c,0xffffffff,0);
        uVar2 = 1;
        in_stack_ffffffbc = 0;
        FUN_00599e34(local_8,&DAT_005c350c,0xffffffff,0,0);
      }
      else if ((iVar1 == 1) || (iVar1 == 2)) {
        FUN_00599da8(local_8,local_c,0xffffffff,0);
        uVar2 = 1;
        in_stack_ffffffbc = 0;
        FUN_00599e34(local_8,&DAT_005c350c,0xffffffff,0,0);
      }
      else if (iVar1 == 3) {
        uVar2 = 0x5c346c;
        FUN_005c0f7c(PTR_PTR_005c1b80,local_c,local_8);
      }
      else {
        FUN_005c0f7c(PTR_PTR_005c1860,local_c,local_8);
        uVar2 = 1;
        in_stack_ffffffbc = 0;
        FUN_00599e34(local_8,&DAT_005c350c,0xffffffff,0,0);
      }
      *in_FS_OFFSET = in_stack_ffffffbc;
      FUN_0042bae8(local_8,in_stack_ffffffbc,uVar2,0,0);
      *param_2 = 1;
    }
  }
  else {
    puStack_30 = (undefined1 *)0x0;
    puStack_34 = (undefined1 *)0x0;
    uStack_38 = 0x5c32c0;
    FUN_0042bae8();
    puStack_30 = (undefined1 *)0x0;
    puStack_34 = (undefined1 *)0x5c32d4;
    iVar1 = FUN_0059766c(*(undefined4 *)(param_1 + 0x18),&PTR_DAT_00781c58,4);
    if (iVar1 < 3) {
      local_8 = *(undefined4 *)(param_1 + 0x20);
    }
    else {
      puStack_30 = (undefined1 *)0x5c32f2;
      local_8 = FUN_0040437c(PTR_PTR_00426a34,1);
      puStack_34 = &LAB_005c335a;
      uStack_38 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_38;
      if (iVar1 == 3) {
        puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005c1060(PTR_PTR_005c1b80,*(undefined4 *)(param_1 + 0x20),local_8,0xffffffff);
      }
      else {
        puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005c1060(PTR_PTR_005c1860,*(undefined4 *)(param_1 + 0x20),local_8,0xffffffff);
        in_stack_ffffffbc = 0;
        FUN_00599e34(local_8,&DAT_005c350c,0xffffffff,0,0,1);
      }
      FUN_0042bae8(local_8);
      *in_FS_OFFSET = in_stack_ffffffbc;
      *param_2 = 1;
    }
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005c34fa;
  puStack_34 = (undefined1 *)0x5c34e4;
  FUN_00405f54(&local_14,PTR_DAT_00595348,2);
  puStack_34 = (undefined1 *)0x5c34f2;
  FUN_00406b60(&local_c,PTR_DAT_005952f4);
  return;
}

