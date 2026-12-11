// rea decompile_all
// name: FUN_00536d44
// address: 0x536d44
// body: available
// range: 0x536d44-0x53704a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x536d5e (push 0x53704b followed by fs-segment stack chaining); handler 0x53704b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00536d44(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  char *pcVar13;
  undefined4 uVar14;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c [8];
  undefined1 local_14 [16];
  
  puStack_2c = local_14 + 0x10;
  local_24 = 0;
  local_20 = 0;
  puStack_30 = &LAB_0053704b;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  pcVar13 = (char *)0x536d6e;
  iVar2 = FUN_00532494(*(undefined4 *)(in_stack_00000004 + -0x14),1);
  if ((iVar2 != 0) && (*(char *)(*(int *)(in_stack_00000004 + -0x14) + 0x68) != '\0')) {
    uVar3 = FUN_0053d384(*(undefined4 *)(in_stack_00000004 + -0x14));
    *(undefined4 *)(in_stack_00000004 + -0x44) = uVar3;
    cVar1 = FUN_005606e4(*(undefined4 *)(in_stack_00000004 + -0x48),
                         *(undefined4 *)(in_stack_00000004 + -0x44));
    if ((cVar1 != '\0') && (*(char *)(in_stack_00000004 + -0x49) == '\0')) {
      if (*(char *)(in_stack_00000004 + -0x4a) == '\0') {
        uVar14 = 1;
        iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0));
        uVar4 = FUN_0043da8c(*(undefined1 *)(*(int *)(in_stack_00000004 + -0x14) + 0x25c),
                             *(int *)(*(int *)(iVar2 + 0x7894) + 8 +
                                     *(int *)(in_stack_00000004 + -0x44) * 300) + -1);
        FUN_00407b64(*(undefined4 *)(in_stack_00000004 + -0x80),
                     *(undefined4 *)(in_stack_00000004 + -0x7c),
                     *(undefined4 *)(in_stack_00000004 + -0x78),local_14,
                     *(undefined4 *)(in_stack_00000004 + -0x84));
        puVar11 = local_14;
        FUN_00407b80(0,0,local_1c,puVar11,uVar4,uVar14);
        puVar12 = local_1c;
        uVar3 = *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0) + 0x4c);
        uVar6 = *(undefined4 *)(in_stack_00000004 + -0x48);
        uVar10 = 0xffffffff;
        uVar9 = 0xffffffff;
        FUN_0053b3bc(*(undefined4 *)(in_stack_00000004 + -0x14),&local_24);
        FUN_0050e9fc(*(undefined4 *)(in_stack_00000004 + -0x44),local_24,in_stack_00000004 + -0x70,
                     uVar9,uVar10,uVar6,uVar3,puVar12,puVar11,uVar4,uVar14);
      }
      else {
        uVar14 = 1;
        iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0));
        uVar4 = FUN_0043da8c(*(undefined1 *)(*(int *)(in_stack_00000004 + -0x14) + 0x25c),
                             *(int *)(*(int *)(iVar2 + 0x7894) + 8 +
                                     *(int *)(in_stack_00000004 + -0x44) * 300) + -1);
        FUN_00407b64(*(undefined4 *)(in_stack_00000004 + -0x80),
                     *(undefined4 *)(in_stack_00000004 + -0x7c),
                     *(undefined4 *)(in_stack_00000004 + -0x78),local_14,
                     *(undefined4 *)(in_stack_00000004 + -0x74));
        puVar11 = local_14;
        FUN_00407b80(0,0,local_1c,puVar11,uVar4,uVar14);
        puVar12 = local_1c;
        uVar3 = *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0) + 0x4c);
        uVar6 = *(undefined4 *)(in_stack_00000004 + -0x48);
        uVar10 = 0xffffffff;
        uVar9 = 0xffffffff;
        FUN_0053b3bc(*(undefined4 *)(in_stack_00000004 + -0x14),&local_20);
        FUN_0050e9fc(*(undefined4 *)(in_stack_00000004 + -0x44),local_20,in_stack_00000004 + -0x70,
                     uVar9,uVar10,uVar6,uVar3,puVar12,puVar11,uVar4,uVar14);
      }
    }
    FUN_00531ccc(*(undefined4 *)(in_stack_00000004 + -0x14));
    pcVar13 = (char *)0x536f3e;
    iVar2 = FUN_00532384(*(undefined4 *)(in_stack_00000004 + -0x14));
    if (0 < iVar2) {
      pcVar13 = s_TITLEBAR_00537060;
      iVar2 = *(int *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0);
      uVar3 = FUN_00566f04(*(undefined4 *)(in_stack_00000004 + -0x48),*(undefined4 *)(iVar2 + 0x34),
                           *(undefined4 *)(iVar2 + 8));
      *(undefined4 *)(in_stack_00000004 + -0x88) = uVar3;
      cVar1 = FUN_005606c0(*(undefined4 *)(in_stack_00000004 + -0x48),
                           *(undefined4 *)(in_stack_00000004 + -0x88));
      if (cVar1 != '\0') {
        iVar2 = *(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x788c) +
                *(int *)(in_stack_00000004 + -0x88) * 0x38;
        uVar3 = *(undefined4 *)(in_stack_00000004 + -0x94);
        uVar4 = 1;
        iVar5 = *(int *)(in_stack_00000004 + -0x8c) - *(int *)(in_stack_00000004 + -0x90);
        puVar11 = local_14;
        uVar6 = (**(code **)(**(int **)(*(int *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0) + 0x4c)
                            + 0x2c))();
        iVar7 = FUN_005322a0(*(undefined4 *)(in_stack_00000004 + -0x14),
                             *(undefined4 *)(in_stack_00000004 + -0x88));
        iVar8 = FUN_0053afd0(*(undefined4 *)(in_stack_00000004 + -0x14));
        FUN_00407b64(iVar8 - iVar7,0,uVar6,puVar11,iVar5);
        FUN_00523da0(*(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -0x14) + 0xc0) + 0x4c),
                     local_14,PTR_DAT_00786d20,uVar4,uVar3,iVar2);
      }
    }
  }
  puVar11 = puStack_30;
  *in_FS_OFFSET = pcVar13;
  puStack_30 = &LAB_00537052;
  uStack_34 = 0x53704a;
  FUN_00405300(&local_24,2,puVar11);
  return;
}

