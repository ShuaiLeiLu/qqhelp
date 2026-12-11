// rea decompile_all
// name: FUN_005eebd0
// address: 0x5eebd0
// body: available
// range: 0x5eebd0-0x5eef8b inclusive
// range: 0x5eefd3-0x5eefdc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eec2e (push 0x5eefcc followed by fs-segment stack chaining); handler 0x5eefcc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eec3c (push 0x5eef9d followed by fs-segment stack chaining); handler 0x5eef9d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eecb7 (push 0x5eef8c followed by fs-segment stack chaining); handler 0x5eef8c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_005eebd0(int *param_1)

{
  HGDIOBJ ho;
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2ec;
  undefined1 *puStack_2e8;
  undefined1 *puStack_2e4;
  undefined1 *puStack_2e0;
  undefined1 *puStack_2dc;
  undefined4 uStack_2d8;
  undefined4 uStack_2d4;
  undefined4 uStack_2d0;
  undefined1 *puStack_2cc;
  undefined1 *puStack_2c8;
  undefined4 uStack_2c4;
  undefined1 *puStack_2c0;
  undefined1 *puStack_2bc;
  undefined1 local_2ac [16];
  undefined1 local_29c [172];
  undefined4 local_1f0;
  char local_1ec;
  undefined4 local_1e8;
  undefined1 local_1e4 [8];
  int local_1dc;
  int local_1b8;
  int local_1a4;
  undefined4 local_19c;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_174;
  uint local_170;
  undefined4 local_164;
  int local_15c;
  uint local_158;
  undefined4 local_154;
  char local_11;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_c = (int *)param_1[0xb];
  if (local_c != (int *)0x0) {
    return local_c;
  }
  puStack_2bc = (undefined1 *)0x5eec02;
  local_8 = param_1;
  iVar4 = FUN_0043b30c(PTR_LAB_00434d90,1);
  local_8[0xb] = iVar4;
  local_c = (int *)local_8[0xb];
  local_11 = '\x01';
  puStack_2bc = (undefined1 *)0x5eec23;
  FUN_005ee408(local_8,local_29c);
  puStack_2c0 = &LAB_005eefcc;
  uStack_2c4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c4;
  puStack_2cc = &LAB_005eef9d;
  uStack_2d0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2d0;
  uStack_2d4 = 0x5eec4c;
  puStack_2c8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2bc = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0043c548(local_8[0xb],0);
  if ((*(char *)((int)local_8 + 0x3e) == '\x01') || (local_1b8 == 1)) {
    uStack_2d4 = 0x5eec6b;
    FUN_0043c8ec(local_8[0xb],3);
  }
  else {
    uStack_2d4 = 0x5eec7a;
    FUN_0043c8ec(local_8[0xb],6);
  }
  uStack_2d4 = 0;
  uStack_2d8 = 0;
  puStack_2dc = (undefined1 *)0x0;
  puStack_2e0 = local_2ac;
  puStack_2e4 = (undefined1 *)0x5eec92;
  FUN_0042742c(0,0,0);
  puStack_2dc = local_2ac;
  puStack_2e0 = (undefined1 *)0x0;
  puStack_2e4 = (undefined1 *)0x5eecac;
  FUN_004045b4(local_8,local_8,0);
  puStack_2e8 = &LAB_005eef8c;
  uStack_2ec = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2ec;
  ho = (HGDIOBJ)local_8[0xe];
  puStack_2e4 = (undefined1 *)((int)register0x00000010 + -4);
  if (ho != (HGDIOBJ)0x0) {
    if (*(char *)((int)local_8 + 0x3e) == '\x01') {
      puStack_2e4 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_005eeb48(local_1e4,ho);
      uVar5 = FUN_0043b09c(local_8[0xe]);
      (**(code **)(*(int *)local_8[0xb] + 0x38))((int *)local_8[0xb],uVar5);
      local_11 = '\0';
    }
    else {
      puStack_2e4 = (undefined1 *)((int)register0x00000010 + -4);
      DeleteObject(ho);
      local_8[0xe] = 0;
    }
  }
  FUN_005f0c74(local_1e4);
  piVar1 = (int *)local_8[0xb];
  FUN_0043c548(piVar1,0);
  (**(code **)(*piVar1 + 0x40))(piVar1,local_174);
  (**(code **)(*piVar1 + 0x34))(piVar1,local_170);
  local_10 = FUN_0043ba4c(piVar1,0);
  iVar4 = FUN_0043ba4c(piVar1,1);
  uVar7 = iVar4 - local_10;
  if (((int)uVar7 < 1) || ((uVar7 & 3) != 0)) {
    uVar5 = 1;
  }
  else {
    uVar5 = local_164;
  }
  if (local_1a4 != 0) {
    while (iVar4 = FUN_005ef7d0(local_1e4), iVar4 != 2) {
      FUN_005f0f38(local_1e4,local_154);
      if ((((*(int *)(local_1dc + 0xc) == 0) && (local_15c != 0)) &&
          (cVar3 = FUN_0043b9c8(local_8[0xb]), cVar3 == '\x03')) && (local_11 != '\0')) {
        uVar6 = FUN_005eeaa0(local_1e4);
        (**(code **)(*(int *)local_8[0xb] + 0x38))((int *)local_8[0xb],uVar6);
        *(undefined1 *)((int)local_8 + 0x22) = 1;
      }
      local_10 = FUN_0043ba4c(local_8[0xb],0);
      while (local_158 < local_170) {
        iVar4 = FUN_005f0dfc(local_1e4,&local_10,uVar5);
        local_10 = local_10 + uVar7 * iVar4;
      }
      FUN_005f0f98(local_1e4);
    }
    local_19c = local_1f0;
    local_18c = local_1e8;
    if (local_1ec != '\0') {
      local_188 = 0xffffffff;
      local_15c = 0;
    }
    FUN_005f0f38(local_1e4,local_154);
    local_10 = FUN_0043ba4c(local_8[0xb],0);
  }
  if (((local_1a4 == 0) || (local_1ec != '\0')) && ((local_15c != 0 && (local_11 != '\0')))) {
    uVar6 = FUN_005eeaa0(local_1e4);
    (**(code **)(*(int *)local_8[0xb] + 0x38))((int *)local_8[0xb],uVar6);
    *(undefined1 *)((int)local_8 + 0x22) = 1;
    local_10 = FUN_0043ba4c(local_8[0xb],0);
  }
  while (local_158 < local_170) {
    iVar4 = FUN_005f0dfc(local_1e4,&local_10,uVar5);
    local_10 = local_10 + uVar7 * iVar4;
  }
  if (local_1a4 != 0) {
    FUN_005f0f98(local_1e4);
  }
  FUN_005ef8e4(local_1e4);
  puVar2 = puStack_2e4;
  *in_FS_OFFSET = uStack_2ec;
  puStack_2e4 = &LAB_005eef93;
  puStack_2e8 = (undefined1 *)0x5eef32;
  iVar4 = FUN_00402fe8(0,uStack_2ec,puVar2);
  if (iVar4 == 0) {
    puStack_2e8 = (undefined1 *)0x64;
  }
  else {
    puStack_2e8 = (undefined1 *)0x0;
  }
  uStack_2ec = CONCAT31((int3)((uint)local_8 >> 8),*(undefined1 *)((int)local_8 + 0x22));
  FUN_0042742c(0,0,0,local_2ac,0);
  FUN_004045b4(local_8,local_8,2,0,local_2ac);
  if (*(char *)((int)local_8 + 0x22) != '\0') {
    local_8 = (int *)(**(code **)(*local_8 + 0x10))(local_8,local_8);
  }
  return local_8;
}

