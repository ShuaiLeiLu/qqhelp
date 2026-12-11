// rea decompile_all
// name: FUN_005b5ac8
// address: 0x5b5ac8
// body: available
// range: 0x5b5ac8-0x5b5e13 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b5ae5 (push 0x5b5e14 followed by fs-segment stack chaining); handler 0x5b5e14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005b5ac8(void)

{
  undefined1 *puVar1;
  char cVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  int in_stack_00000004;
  double local_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 5;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_005b5e14;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  FUN_00405374(&local_8,**(undefined4 **)(in_stack_00000004 + -4));
  iVar5 = FUN_0040559c(local_8);
  uStack_28 = 0x5b5b16;
  cVar2 = FUN_00597ce4(local_8,4,1);
  if (cVar2 == '\0') goto LAB_005b5df9;
  *(undefined2 *)(in_stack_00000004 + -10) = 1;
  *(undefined2 *)(in_stack_00000004 + -0xc) = 1;
  *(undefined2 *)(in_stack_00000004 + -0xe) = 0;
  *(undefined2 *)(in_stack_00000004 + -0x10) = 0;
  *(undefined2 *)(in_stack_00000004 + -0x12) = 0;
  *(undefined2 *)(in_stack_00000004 + -0x14) = 0;
  FUN_004057fc(local_8,1,4);
  uVar3 = FUN_00599554(local_c);
  *(undefined2 *)(in_stack_00000004 + -0x16) = uVar3;
  iVar6 = 5;
  if (4 < iVar5) {
    uStack_28 = 0x5b5b92;
    cVar2 = FUN_0059a4b8(local_8,5,0x2d);
    if (cVar2 == '\0') goto LAB_005b5df9;
    uStack_28 = 0x5b5baa;
    cVar2 = FUN_00597ce4(local_8,2,6);
    if (cVar2 == '\0') goto LAB_005b5df9;
    FUN_004057fc(local_8,6,2);
    uVar3 = FUN_00599554(unaff_EBX);
    *(undefined2 *)(in_stack_00000004 + -0xc) = uVar3;
    iVar6 = 8;
    if (7 < iVar5) {
      uStack_28 = 0x5b5bec;
      cVar2 = FUN_0059a4b8(local_8,8,0x2d);
      if (cVar2 == '\0') goto LAB_005b5df9;
      uStack_28 = 0x5b5c04;
      cVar2 = FUN_00597ce4(local_8,2,9);
      if (cVar2 == '\0') goto LAB_005b5df9;
      FUN_004057fc(local_8,9,2);
      uVar3 = FUN_00599554(unaff_ESI);
      *(undefined2 *)(in_stack_00000004 + -10) = uVar3;
      iVar6 = 0xb;
      if (10 < iVar5) {
        uStack_28 = 0x5b5c46;
        cVar2 = FUN_0059a4b8(local_8,0xb,0x54);
        if (cVar2 == '\0') goto LAB_005b5df9;
        uStack_28 = 0x5b5c5e;
        cVar2 = FUN_00597ce4(local_8,2,0xc);
        if (cVar2 == '\0') goto LAB_005b5df9;
        uStack_28 = 0x5b5c73;
        cVar2 = FUN_0059a4b8(local_8,0xe,0x3a);
        if (cVar2 == '\0') goto LAB_005b5df9;
        FUN_004057fc(local_8,0xc,2);
        uVar3 = FUN_00599554(unaff_EDI);
        *(undefined2 *)(in_stack_00000004 + -0xe) = uVar3;
        uStack_28 = 0x5b5cb0;
        cVar2 = FUN_00597ce4(local_8,2,0xf);
        if (cVar2 == '\0') goto LAB_005b5df9;
        FUN_004057fc(local_8,0xf,2);
        uStack_28 = 0x5b5cd3;
        uVar3 = FUN_00599554(local_1c);
        *(undefined2 *)(in_stack_00000004 + -0x10) = uVar3;
        iVar6 = 0x11;
        if (iVar5 < 0x11) goto LAB_005b5df9;
        cVar2 = FUN_0059a4b8(local_8,0x11,0x3a);
        if (cVar2 != '\0') {
          uStack_28 = 0x5b5d09;
          cVar2 = FUN_00597ce4(local_8,2,0x12);
          if (cVar2 == '\0') goto LAB_005b5df9;
          FUN_004057fc(local_8,0x12,2);
          uStack_28 = 0x5b5d2d;
          uVar3 = FUN_00599554(local_20);
          *(undefined2 *)(in_stack_00000004 + -0x12) = uVar3;
          iVar6 = 0x14;
          if (iVar5 < 0x14) goto LAB_005b5df9;
          cVar2 = FUN_0059a4b8(local_8,0x14,0x2e);
          if (cVar2 != '\0') {
            uStack_28 = 0x15;
            iVar6 = FUN_005bee04(s_0123456789_005b5e2c,local_8,0xffffffff);
            if (iVar6 == 0) goto LAB_005b5df9;
            FUN_004057fc(local_8,0x15,iVar6 + -0x15,&local_24);
            uVar3 = FUN_00599554(local_24);
            *(undefined2 *)(in_stack_00000004 + -0x14) = uVar3;
            iVar6 = iVar6 + 1;
          }
        }
      }
    }
  }
  uVar3 = (undefined2)((uint)in_stack_00000004 >> 0x10);
  FUN_0040fd98(CONCAT22(uVar3,*(undefined2 *)(in_stack_00000004 + -0x16)),
               *(undefined2 *)(in_stack_00000004 + -0xc),*(undefined2 *)(in_stack_00000004 + -10));
  uVar4 = CONCAT22(uVar3,*(undefined2 *)(in_stack_00000004 + -0x14));
  uStack_28 = (undefined4)((ulonglong)(double)in_ST0 >> 0x20);
  local_2c = (double)CONCAT44(uStack_28,uVar4);
  FUN_0040fbf0(CONCAT22(uVar3,*(undefined2 *)(in_stack_00000004 + -0xe)),
               CONCAT22(extraout_var_00,*(undefined2 *)(in_stack_00000004 + -0x10)),
               CONCAT22(extraout_var,*(undefined2 *)(in_stack_00000004 + -0x12)),uVar4);
  **(double **)(in_stack_00000004 + -0x1c) = (double)(in_ST1 + (float10)local_2c);
  FUN_004057fc(local_8,iVar6,0x7fffffff,*(undefined4 *)(in_stack_00000004 + -4));
LAB_005b5df9:
  puVar1 = local_20;
  *in_FS_OFFSET = uStack_28;
  local_20 = &LAB_005b5e1b;
  local_24 = 0x5b5e13;
  FUN_00405300(&local_24,8,puVar1);
  return;
}

