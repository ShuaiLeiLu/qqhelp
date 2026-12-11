// rea decompile_all
// name: FUN_0054ae58
// address: 0x54ae58
// body: available
// range: 0x54ae58-0x54afd9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054ae58(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  HRGN pHVar4;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  byte bVar9;
  int in_stack_00000004;
  undefined4 auStackY_17f4 [1504];
  int *piVar10;
  int local_58 [4];
  undefined1 local_48 [4];
  int local_44;
  undefined1 local_38 [8];
  int local_30;
  undefined1 local_28 [12];
  int local_1c;
  int local_18;
  undefined4 auStack_14 [4];
  
  bVar9 = 0;
  piVar6 = (int *)(in_stack_00000004 + -0x18);
  piVar5 = (int *)(in_stack_00000004 + -4);
  FUN_0054bb70(*piVar5,local_28);
  iVar1 = (*(int *)(*(int *)(*piVar5 + 0x18) + 0x4c) - local_1c) + 1;
  piVar10 = &local_18;
  FUN_0054bb70(*piVar5,local_38);
  iVar2 = (*(int *)(*(int *)(*piVar5 + 0x18) + 0x48) - local_30) + 1;
  FUN_0054bb70(*piVar5,local_48);
  iVar3 = local_44 + -1;
  FUN_0054bb70(*piVar5,local_58);
  FUN_00407b64(local_58[0] + -1,iVar3,iVar2,piVar10,iVar1);
  puVar7 = (undefined4 *)(in_stack_00000004 + -0x14 + (uint)bVar9 * -8);
  *piVar6 = local_18;
  puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
  *puVar7 = auStack_14[(uint)bVar9 * -2];
  *puVar8 = auStack_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  puVar8[(uint)bVar9 * -2 + 1] =
       (auStack_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  pHVar4 = CreateRectRgn(*piVar6,*(int *)(in_stack_00000004 + -0x14),
                         *(int *)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -0xc));
  *(HRGN *)(in_stack_00000004 + -8) = pHVar4;
  iVar1 = FUN_0056d940(*(undefined4 *)(*piVar5 + 0x34));
  iVar1 = *(int *)(*(int *)(iVar1 + 0x7888) + 0x3c);
  FUN_00407b64(*piVar6,*(undefined4 *)(in_stack_00000004 + -0x14),*piVar6 + iVar1,&local_18,
               *(int *)(in_stack_00000004 + -0x14) + iVar1);
  puVar7 = (undefined4 *)(in_stack_00000004 + -0x24 + (uint)bVar9 * -8);
  *(int *)(in_stack_00000004 + -0x28) = local_18;
  puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
  *puVar7 = auStack_14[(uint)bVar9 * -2];
  *puVar8 = auStack_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  puVar8[(uint)bVar9 * -2 + 1] =
       (auStack_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  FUN_0054ada4(in_stack_00000004 + -0x28);
  FUN_00407b64(*(int *)(in_stack_00000004 + -0x10) - iVar1,
               *(undefined4 *)(in_stack_00000004 + -0x14),*(int *)(in_stack_00000004 + -0x10),
               &local_18,*(int *)(in_stack_00000004 + -0x14) + iVar1);
  puVar7 = (undefined4 *)(in_stack_00000004 + -0x24 + (uint)bVar9 * -8);
  *(int *)(in_stack_00000004 + -0x28) = local_18;
  puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
  *puVar7 = auStack_14[(uint)bVar9 * -2];
  *puVar8 = auStack_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  puVar8[(uint)bVar9 * -2 + 1] =
       (auStack_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  FUN_0054ada4(in_stack_00000004 + -0x28);
  FUN_00407b64(*piVar6,*(int *)(in_stack_00000004 + -0xc) - iVar1,*piVar6 + iVar1,&local_18,
               *(undefined4 *)(in_stack_00000004 + -0xc));
  puVar7 = (undefined4 *)(in_stack_00000004 + -0x24 + (uint)bVar9 * -8);
  *(int *)(in_stack_00000004 + -0x28) = local_18;
  puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
  *puVar7 = auStack_14[(uint)bVar9 * -2];
  *puVar8 = auStack_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  puVar8[(uint)bVar9 * -2 + 1] =
       (auStack_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  FUN_0054ada4(in_stack_00000004 + -0x28);
  FUN_00407b64(*(int *)(in_stack_00000004 + -0x10) - iVar1,
               *(int *)(in_stack_00000004 + -0xc) - iVar1,*(int *)(in_stack_00000004 + -0x10),
               &local_18,*(undefined4 *)(in_stack_00000004 + -0xc));
  puVar7 = (undefined4 *)(in_stack_00000004 + -0x24 + (uint)bVar9 * -8);
  *(int *)(in_stack_00000004 + -0x28) = local_18;
  puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
  *puVar7 = auStack_14[(uint)bVar9 * -2];
  *puVar8 = auStack_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  puVar8[(uint)bVar9 * -2 + 1] =
       (auStack_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  FUN_0054ada4(in_stack_00000004 + -0x28);
  return;
}

