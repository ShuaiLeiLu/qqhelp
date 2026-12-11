// rea decompile_all
// name: FUN_00649838
// address: 0x649838
// body: available
// range: 0x649838-0x649a97 inclusive
// range: 0x649a9f-0x649af1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x649856 (push 0x649af2 followed by fs-segment stack chaining); handler 0x649af2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6498df (push 0x649a98 followed by fs-segment stack chaining); handler 0x649a98 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00649838(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_ESI;
  undefined4 *unaff_EDI;
  int *in_FS_OFFSET;
  int in_stack_00000004;
  int *piVar5;
  undefined4 *puVar6;
  int *piVar7;
  undefined4 *puVar8;
  undefined *puVar9;
  int iStack_58;
  undefined1 *puStack_54;
  int iStack_50;
  int *piStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined *local_38;
  undefined4 local_34;
  int *local_30;
  undefined4 local_2c;
  int local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_20 = (int *)((int)register0x00000010 + -4);
  local_10 = 6;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = (int *)&LAB_00649af2;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_2c = 0x649861;
  local_2c = FUN_00407300(&local_2c);
  local_30 = (int *)0x64986d;
  iVar2 = FUN_0064a5ec(*(undefined4 *)(in_stack_00000004 + -4));
  local_30 = (int *)0x64987d;
  FUN_00407344(&local_30,*(undefined4 *)(iVar2 + 0x30),&DAT_00649b00);
  local_34 = 0x649886;
  (**(code **)(*local_30 + 0xc))();
  local_34 = 0x64988b;
  FUN_00407410();
  local_34 = 0x64989b;
  FUN_00407344((int)register0x00000010 + -0x1c,local_2c,&DAT_00649b10);
  local_34 = 0x6498a3;
  local_34 = FUN_00407300(&local_20);
  local_38 = &DAT_00649b20;
  uStack_40 = 0x6498b1;
  (**(code **)*unaff_EDI)();
  uStack_40 = 0;
  puStack_44 = (undefined1 *)0x0;
  uStack_48 = 0;
  piStack_4c = local_20;
  iStack_50 = 0x6498c0;
  (**(code **)(*local_20 + 0x14))();
  puVar1 = puStack_44;
  if (local_20 == (int *)0x0) {
    *in_FS_OFFSET = (int)piStack_4c;
    puStack_44 = &LAB_00649af9;
    uStack_48 = 0x649ab9;
    FUN_00405300(&local_38,2,puVar1);
    uStack_48 = 0x649ac1;
    FUN_00407300(&local_30);
    uStack_48 = 0x649ac9;
    FUN_00407300(&local_2c);
    uStack_48 = 0x649ad1;
    FUN_00407300(&local_24);
    uStack_48 = 0x649ad9;
    FUN_00407300(&local_20);
    uStack_48 = 0x649ae1;
    FUN_00407300((int)register0x00000010 + -0x1c);
    uStack_48 = 0x649ae9;
    FUN_00407300((int)register0x00000010 + -0x18);
    uStack_48 = 0x649af1;
    FUN_004059e8((int)register0x00000010 + -0x14);
    return;
  }
  local_c = 0;
  local_10 = 0;
  puStack_54 = &LAB_00649a98;
  iStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_58;
  iStack_50 = (int)register0x00000010 + -4;
  uVar3 = FUN_00407300(&local_24);
  puVar9 = &DAT_00649b30;
  (**(code **)*unaff_EDI)();
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 0xc))();
  }
  puVar8 = &local_10;
  piVar7 = &local_c;
  puVar6 = &local_8;
  piVar5 = local_20;
  iVar2 = (**(code **)(*local_20 + 0xc))();
  if ((iVar2 == 0) && (-1 < local_8 + -1)) {
    local_28 = local_8;
    iVar2 = 0;
    do {
      iVar4 = local_c + iVar2 * 0x18;
      if (*(int *)(iVar4 + 8) == 0) {
        FUN_0040d0a8(iVar2 + 1,&local_38);
        FUN_004055e8(&local_34,s_Param_00649b48,local_38,piVar5,puVar6,piVar7,puVar8);
        FUN_00405b74((int)register0x00000010 + -0x14,local_34);
      }
      else {
        FUN_00405b38((int)register0x00000010 + -0x14,*(int *)(iVar4 + 8));
      }
      if (*(short *)(iVar4 + 0x14) == 0x80) {
        *(undefined2 *)(iVar4 + 0x14) = 0xcc;
      }
      if (*(short *)(iVar4 + 0x14) == 0x81) {
        *(undefined2 *)(iVar4 + 0x14) = 200;
      }
      if (*(short *)(iVar4 + 0x14) == 0x82) {
        *(undefined2 *)(iVar4 + 0x14) = 0xca;
      }
      FUN_00407300((int)register0x00000010 + -0x18);
      iVar4 = FUN_0064a5ec(*(undefined4 *)(in_stack_00000004 + -4));
      (**(code **)(**(int **)(iVar4 + 0x30) + 0x48))();
      FUN_00407410();
      (**(code **)(*unaff_ESI + 0x40))();
      FUN_00407410();
      (**(code **)(*unaff_ESI + 0x48))();
      FUN_00407410();
      (**(code **)(*unaff_ESI + 0x60))();
      FUN_00407410();
      iVar4 = FUN_00649e3c(*(undefined4 *)(in_stack_00000004 + -4));
      FUN_00407318(iVar4 + 0xc,unaff_ESI);
      iVar2 = iVar2 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  *in_FS_OFFSET = (int)piVar5;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 0x10))
              (*local_24,piVar5,piVar7,local_24,0x649a9f,puVar8,unaff_EDI,puVar9,uVar3);
  }
  if (local_c != 0) {
    (**(code **)(*DAT_0078d90c + 0x14))();
  }
  if (local_10 != 0) {
    (**(code **)(*DAT_0078d90c + 0x14))();
  }
  return;
}

