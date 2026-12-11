// rea decompile_all
// name: FUN_005e400c
// address: 0x5e400c
// body: available
// range: 0x5e400c-0x5e4147 inclusive
// range: 0x5e4184-0x5e41fc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e4025 (push 0x5e423d followed by fs-segment stack chaining); handler 0x5e423d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e40d2 (push 0x5e4220 followed by fs-segment stack chaining); handler 0x5e4220 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e410d (push 0x5e41fd followed by fs-segment stack chaining); handler 0x5e41fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e411b (push 0x5e4148 followed by fs-segment stack chaining); handler 0x5e4148 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e400c(void)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  short *psVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_50;
  undefined4 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  bool local_e;
  char local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_005e423d;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_d = '\x01';
  local_e = true;
  if ((*(byte *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x139) & 0x80) == 0) {
    if ((-1 < *(int *)(in_stack_00000004 + -8)) && (-1 < *(int *)(in_stack_00000004 + -8))) {
      iVar4 = *(int *)(in_stack_00000004 + -8) + 1;
      psVar3 = *(short **)(in_stack_00000004 + -0x10);
      do {
        if (*(int *)(in_stack_00000004 + -0xc) == (int)*psVar3) {
          local_d = '\0';
          local_e = (*(byte *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x13a) & 4) == 0;
          break;
        }
        psVar3 = psVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  else {
    local_d = '\0';
    local_e = (*(byte *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x13a) & 4) == 0;
  }
  if (local_d == '\0') {
    local_8 = 0;
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    puStack_30 = (undefined1 *)0x5e40bd;
    local_8 = FUN_0040437c(PTR_PTR_00426a34,1);
  }
  puStack_34 = &LAB_005e4220;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  if (local_d == '\0' && local_e == false) {
    local_c = 0;
  }
  else {
    iVar4 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0xc);
    local_c = *(undefined4 *)(iVar4 + 0xb8);
    *(undefined4 *)(iVar4 + 0xb8) = local_8;
  }
  puStack_40 = &LAB_005e41fd;
  local_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_44;
  puStack_4c = (undefined4 *)&LAB_005e4148;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005e1d20(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 4),
               *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 8),
               *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xc));
  puVar2 = puStack_48;
  uVar1 = uStack_50;
  *in_FS_OFFSET = uStack_50;
  if (local_d != '\0') {
    puStack_48 = (undefined1 *)0x0;
    puStack_4c = (undefined4 *)0x0;
    uStack_50 = 0x5e4196;
    FUN_0042bae8(local_8,uVar1,puVar2);
    iVar4 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0xc);
    puStack_48 = *(undefined1 **)(iVar4 + 0xb0);
    puStack_4c = &local_14;
    uStack_50 = 0x5e41ba;
    FUN_005bef3c(local_8,*(undefined4 *)(iVar4 + 0x10),0);
    uStack_50 = local_14;
    FUN_005e0318(PTR_PTR_005e027c,1,*(undefined4 *)(in_stack_00000004 + -0xc));
    puStack_4c = (undefined4 *)0x5e41d5;
    FUN_00404c50();
  }
  *in_FS_OFFSET = local_44;
  if (local_d != '\0' || local_e != false) {
    *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xc) + 0xb8) = local_c;
  }
  return;
}

