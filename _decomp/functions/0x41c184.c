// rea decompile_all
// name: FUN_0041c184
// address: 0x41c184
// body: available
// range: 0x41c184-0x41c1b6 inclusive
// range: 0x41c20b-0x41c3da inclusive
// range: 0x41c42f-0x41c5a4 inclusive
// range: 0x41c5c3-0x41c5cc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41c19b (push 0x41c5a5 followed by fs-segment stack chaining); handler 0x41c5a5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041c184(ushort *param_1)

{
  ushort uVar1;
  char cVar2;
  uint uVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = &LAB_0041c5a5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar1 = *param_1;
  local_8 = param_1;
  switch(uVar1) {
  case 0:
    local_c = 0;
    break;
  case 1:
    if ((char)PTR_LAB_00776108 != '\0') {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041abfc(1,3);
    }
    local_c = 0;
    break;
  case 2:
    local_c = (int)(short)param_1[4];
    break;
  case 3:
    local_c = *(uint *)(param_1 + 4);
    break;
  case 4:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_004034f4();
    if ((int)local_c >> 0x1f != extraout_EDX) {
      local_c = thunk_FUN_004030dc();
    }
    break;
  case 5:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_004034f4();
    if ((int)local_c >> 0x1f != extraout_EDX_00) {
      local_c = thunk_FUN_004030dc();
    }
    break;
  case 6:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_004034f4();
    if ((int)local_c >> 0x1f != extraout_EDX_01) {
      local_c = thunk_FUN_004030dc();
    }
    break;
  case 7:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_004034f4();
    if ((int)local_c >> 0x1f != extraout_EDX_02) {
      local_c = thunk_FUN_004030dc();
    }
    break;
  case 8:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_0041bfec(param_1);
    break;
  case 9:
  case 0xd:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_0041c0a0(param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      local_c = FUN_0041bfec(param_1);
    }
    else if (uVar1 == 0x101) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      local_c = FUN_0041c0dc(param_1);
    }
    else if ((uVar1 & 0x4000) == 0) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      cVar2 = FUN_0041c140(param_1,&local_c);
      if (cVar2 == '\0') {
        local_c = FUN_0041c0a0(local_8);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_0041c0a0(param_1);
        break;
      case 2:
        local_c = (uint)**(short **)(param_1 + 4);
        break;
      case 3:
        local_c = **(uint **)(param_1 + 4);
        break;
      case 4:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_004034f4();
        if ((int)local_c >> 0x1f != extraout_EDX_03) {
          local_c = thunk_FUN_004030dc();
        }
        break;
      case 5:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_004034f4();
        if ((int)local_c >> 0x1f != extraout_EDX_04) {
          local_c = thunk_FUN_004030dc();
        }
        break;
      case 6:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_004034f4();
        if ((int)local_c >> 0x1f != extraout_EDX_05) {
          local_c = thunk_FUN_004030dc();
        }
        break;
      case 7:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_004034f4();
        if ((int)local_c >> 0x1f != extraout_EDX_06) {
          local_c = thunk_FUN_004030dc();
        }
        break;
      case 8:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_0041bfec(param_1);
        break;
      case 0xb:
        local_c = (uint)**(short **)(param_1 + 4);
        break;
      case 0xc:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_0041c184(*(undefined4 *)(param_1 + 4));
        break;
      case 0x10:
        local_c = (uint)**(char **)(param_1 + 4);
        break;
      case 0x11:
        local_c = (uint)**(byte **)(param_1 + 4);
        break;
      case 0x12:
        local_c = (uint)**(ushort **)(param_1 + 4);
        break;
      case 0x13:
        uVar3 = **(uint **)(param_1 + 4);
        if ((int)uVar3 < 0) {
          puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = thunk_FUN_004030dc(uVar3,param_1);
        }
        local_c = uVar3;
        break;
      case 0x14:
        local_c = **(uint **)(param_1 + 4);
        if ((int)local_c >> 0x1f != (*(uint **)(param_1 + 4))[1]) {
          puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
          local_c = thunk_FUN_004030dc();
        }
      }
    }
    break;
  case 0xb:
    local_c = (int)(short)param_1[4];
    break;
  case 0xc:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_0041c184(*(undefined4 *)(param_1 + 4));
    break;
  case 0x10:
    local_c = (int)(char)param_1[4];
    break;
  case 0x11:
    local_c = (uint)(byte)param_1[4];
    break;
  case 0x12:
    local_c = (uint)param_1[4];
    break;
  case 0x13:
    local_c = *(uint *)(param_1 + 4);
    if ((int)local_c < 0) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      local_c = thunk_FUN_004030dc();
    }
    break;
  case 0x14:
    local_c = *(uint *)(param_1 + 4);
    if ((int)local_c >> 0x1f != *(int *)(param_1 + 6)) {
      local_c = thunk_FUN_004030dc();
    }
  }
  *in_FS_OFFSET = uStack_24;
  return local_c;
}

