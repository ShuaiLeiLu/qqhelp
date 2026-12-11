// rea decompile_all
// name: FUN_0044ecec
// address: 0x44ecec
// body: available
// range: 0x44ecec-0x44ee49 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044ecec(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  byte bVar5;
  int in_stack_00000004;
  undefined4 auStackY_1870 [1522];
  undefined4 local_94 [4];
  tagRECT local_84;
  undefined4 local_74;
  undefined4 local_70;
  int local_6c;
  undefined4 local_68;
  int local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 auStack_3c [4];
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 *local_24;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 *local_14;
  undefined4 local_c;
  int local_8;
  
  bVar5 = 0;
  piVar4 = (int *)(in_stack_00000004 + -4);
  local_1c = 0xbc2b;
  local_14 = &local_5c;
  local_18 = FUN_00460b1c(*piVar4);
  local_5c = 2;
  local_50 = 1;
  local_4c = 0;
  local_44 = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 4);
  local_58 = FUN_00460b1c(*piVar4);
  local_48 = FUN_00460b1c(*piVar4);
  local_2c = 0xbc2c;
  local_28 = FUN_00460b1c(*piVar4);
  local_24 = &local_74;
  local_74 = 2;
  local_70 = FUN_00460b1c(*piVar4);
  iVar3 = 0;
  iVar1 = FUN_0044e65c(*piVar4);
  GetClipBox(*(HDC *)(*(int *)(in_stack_00000004 + -8) + 4),&local_84);
  local_8 = *(int *)(*piVar4 + 0x4c);
  local_c = *(undefined4 *)(*piVar4 + 0x48);
  if (0 < local_8) {
    do {
      local_6c = iVar1;
      iVar2 = (**(code **)(**(int **)(*piVar4 + 0x218) + 0x14))();
      if (iVar1 < iVar2) {
        local_60 = (**(code **)(**(int **)(*piVar4 + 0x218) + 0x18))
                             (*(int **)(*piVar4 + 0x218),iVar1);
      }
      local_68 = local_c;
      local_64 = *(int *)(*piVar4 + 0x230);
      auStack_3c[3] = local_60;
      local_54 = iVar1;
      (**(code **)(*(int *)*piVar4 + -0x14))((int *)*piVar4,auStack_3c + 4);
      FUN_0042742c(0,iVar3,local_68,local_94,local_64 + iVar3);
      local_40 = local_94[0];
      auStack_3c[(uint)bVar5 * -2] = auStackY_1870[(uint)bVar5 * -2 + 0x5f8];
      auStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           auStackY_1870[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
      (auStack_3c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
           (auStackY_1870 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
      (**(code **)(*(int *)*piVar4 + -0x14))((int *)*piVar4,&local_1c);
      iVar3 = iVar3 + local_64;
      iVar1 = iVar1 + 1;
      iVar2 = (**(code **)(**(int **)(*piVar4 + 0x218) + 0x14))();
    } while ((iVar1 < iVar2) && (iVar3 < local_8));
  }
  return;
}

