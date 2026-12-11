// rea decompile_all
// name: FUN_004efb48
// address: 0x4efb48
// body: available
// range: 0x4efb48-0x4efbff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4efb60 (push 0x4efc00 followed by fs-segment stack chaining); handler 0x4efc00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004efb48(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int *in_FS_OFFSET;
  byte bVar7;
  int in_stack_00000004;
  undefined4 *apuStackY_1800 [1515];
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 *puStack_40;
  int iStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 auStack_20 [7];
  
  bVar7 = 0;
  puStack_34 = (undefined1 *)(auStack_20 + 7);
  local_28 = 0;
  puStack_38 = &LAB_004efc00;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  puVar2 = auStack_20 + 7;
  if (*(char *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x78) + 0x227) != '\0') {
    puStack_40 = auStack_20 + 7;
    FUN_004ef8e4(&local_24);
    auStack_20[3] = local_24;
    auStack_20[(uint)bVar7 * -2 + 4] = auStack_20[(uint)bVar7 * -2];
    auStack_20[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 5] =
         auStack_20[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    (auStack_20 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 5)[(uint)bVar7 * -2 + 1] =
         (auStack_20 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
    puStack_40 = auStack_20 + 3;
    uVar10 = 0x25;
    uVar9 = 0;
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c));
    uVar3 = FUN_0056c598(*(undefined4 *)(in_stack_00000004 + -4),
                         *(undefined4 *)(in_stack_00000004 + -0x14),uVar3,uVar9,uVar10);
    uVar4 = (uint)(0 < *(int *)(in_stack_00000004 + -0xc));
    uVar8 = 0;
    FUN_0045a1b0(*(undefined4 *)(in_stack_00000004 + -4),&local_28);
    uVar5 = FUN_0040579c(local_28);
    uVar6 = FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x10));
    FUN_00511c24(uVar6,uVar5,1,uVar8,uVar4,uVar3,uVar9,uVar10);
    puVar2 = (undefined4 *)puStack_34;
  }
  puStack_34 = (undefined1 *)puVar2;
  puVar1 = puStack_38;
  *in_FS_OFFSET = (int)puStack_40;
  puStack_38 = &LAB_004efc07;
  iStack_3c = 0x4efbff;
  FUN_004052dc(&local_28,puStack_40,puVar1);
  return;
}

