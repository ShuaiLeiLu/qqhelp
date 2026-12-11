// rea decompile_all
// name: FUN_00461664
// address: 0x461664
// body: available
// range: 0x461664-0x461792 inclusive
// range: 0x461826-0x46182f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4616ea (push 0x461793 followed by fs-segment stack chaining); handler 0x461793 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00461664(int *param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined1 uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  int local_3c;
  int local_38;
  int local_2c;
  int local_28;
  int local_1c;
  int local_18;
  undefined1 local_11;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_11 = 1;
  puStack_4c = (undefined1 *)0x461682;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  cVar3 = FUN_00460e20(param_1);
  if ((cVar3 == '\0') || (*(char *)((int)local_8 + 0x5b) == '\x05')) {
    return local_11;
  }
  if ((*(byte *)(local_8 + 7) & 0x10) != 0) {
    puStack_4c = (undefined1 *)0x4616a8;
    iVar5 = FUN_0045d814(local_8);
    if (iVar5 < 1) {
      return local_11;
    }
  }
  puStack_4c = (undefined1 *)0x4616be;
  (**(code **)(*local_8 + 0xb4))(local_8,&local_2c);
  puStack_4c = (undefined1 *)0x4616c9;
  (**(code **)(*local_8 + 0x44))(local_8,&local_3c);
  puStack_4c = (undefined1 *)0x4616d7;
  (**(code **)(*local_8 + 0x8c))(local_8,&local_3c);
  puStack_4c = (undefined1 *)0x4616df;
  FUN_0045d374(local_8);
  puStack_50 = &LAB_00461793;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = FUN_0045d814(local_8);
  if (-1 < iVar5 + -1) {
    local_18 = 0;
    do {
      piVar6 = (int *)FUN_0045d7d8(local_8,local_18);
      if ((*(char *)((int)piVar6 + 0x57) != '\0') ||
         (((*(byte *)(piVar6 + 7) & 0x10) != 0 && ((*(byte *)((int)piVar6 + 0x51) & 4) == 0)))) {
        bVar1 = *(byte *)((int)local_8 + 0x5b);
        if ((bVar1 == 0) || ((byte)(bVar1 - 3) < 2)) {
          iVar7 = local_2c - local_3c;
        }
        else {
          iVar7 = 0;
        }
        if (bVar1 < 3) {
          local_1c = local_28 - local_38;
        }
        else {
          local_1c = 0;
        }
        (**(code **)(*piVar6 + 0x84))
                  (piVar6,piVar6[0x10] - iVar7,piVar6[0x11] - local_1c,piVar6[0x13],piVar6[0x12]);
      }
      local_18 = local_18 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puVar2 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &DAT_0046179a;
  *(ushort *)(local_8 + 0x15) = *(ushort *)(local_8 + 0x15) & 0xffef;
  puStack_50 = (undefined1 *)0x461792;
  uVar4 = FUN_0045d37c(local_8,uStack_54,puVar2);
  return uVar4;
}

