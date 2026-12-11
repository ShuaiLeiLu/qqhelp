// rea decompile_all
// name: FUN_0041cc48
// address: 0x41cc48
// body: available
// range: 0x41cc48-0x41cc7a inclusive
// range: 0x41cccf-0x41ce9e inclusive
// range: 0x41cef3-0x41d053 inclusive
// range: 0x41d07b-0x41d087 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41cc5f (push 0x41d054 followed by fs-segment stack chaining); handler 0x41d054 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041cc48(ushort *param_1)

{
  ushort uVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  uint local_14 [3];
  ushort *local_8;
  
  puStack_24 = (undefined1 *)(local_14 + 4);
  puStack_28 = &LAB_0041d054;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uVar1 = *param_1;
  local_8 = param_1;
  switch(uVar1) {
  case 0:
    local_14[0] = 0;
    break;
  case 1:
    if ((char)PTR_LAB_00776108 != '\0') {
      puStack_24 = (undefined1 *)(local_14 + 4);
      FUN_0041abfc(1,0x14);
    }
    local_14[0] = 0;
    break;
  case 2:
    local_14[0] = (uint)(short)param_1[4];
    break;
  case 3:
    local_14[0] = *(uint *)(param_1 + 4);
    break;
  case 4:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_004034f4();
    break;
  case 5:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_004034f4();
    break;
  case 6:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_004034f4();
    break;
  case 7:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_004034f4();
    break;
  case 8:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_0041ca90(param_1);
    break;
  case 9:
  case 0xd:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_0041c9e4(param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      puStack_24 = (undefined1 *)(local_14 + 4);
      local_14[0] = FUN_0041ca90(param_1);
    }
    else if (uVar1 == 0x101) {
      puStack_24 = (undefined1 *)(local_14 + 4);
      local_14[0] = FUN_0041cb90(param_1);
    }
    else if ((uVar1 & 0x4000) == 0) {
      puStack_24 = (undefined1 *)(local_14 + 4);
      cVar2 = FUN_0041cbfc(param_1,local_14);
      if (cVar2 == '\0') {
        local_14[0] = FUN_0041c9e4(local_8);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_0041c9e4(param_1);
        break;
      case 2:
        local_14[0] = (uint)**(short **)(param_1 + 4);
        break;
      case 3:
        local_14[0] = **(uint **)(param_1 + 4);
        break;
      case 4:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_004034f4();
        break;
      case 5:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_004034f4();
        break;
      case 6:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_004034f4();
        break;
      case 7:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_004034f4();
        break;
      case 8:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_0041ca90(param_1);
        break;
      case 0xb:
        local_14[0] = (uint)**(short **)(param_1 + 4);
        break;
      case 0xc:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_0041cc48(*(undefined4 *)(param_1 + 4));
        break;
      case 0x10:
        local_14[0] = (uint)**(char **)(param_1 + 4);
        break;
      case 0x11:
        local_14[0] = (uint)**(byte **)(param_1 + 4);
        break;
      case 0x12:
        local_14[0] = (uint)**(ushort **)(param_1 + 4);
        break;
      case 0x13:
        local_14[0] = **(uint **)(param_1 + 4);
        break;
      case 0x14:
        local_14[0] = **(uint **)(param_1 + 4);
      }
    }
    break;
  case 0xb:
    local_14[0] = (uint)(short)param_1[4];
    break;
  case 0xc:
    local_14[0] = FUN_0041cc48(*(undefined4 *)(param_1 + 4));
    break;
  case 0x10:
    local_14[0] = (uint)(char)param_1[4];
    break;
  case 0x11:
    local_14[0] = (uint)(byte)param_1[4];
    break;
  case 0x12:
    local_14[0] = (uint)param_1[4];
    break;
  case 0x13:
    local_14[0] = *(uint *)(param_1 + 4);
    break;
  case 0x14:
    local_14[0] = *(uint *)(param_1 + 4);
  }
  *in_FS_OFFSET = uStack_2c;
  return local_14[0];
}

