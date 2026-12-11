// rea decompile_all
// name: FUN_00469cb0
// address: 0x469cb0
// body: available
// range: 0x469cb0-0x469e98 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x469ccc (push 0x469e99 followed by fs-segment stack chaining); handler 0x469e99 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00469cb0(ushort param_1,undefined4 param_2)

{
  uint uVar1;
  undefined1 *puVar2;
  uint uVar3;
  uint uVar4;
  undefined2 uVar5;
  byte bVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  int local_c;
  undefined4 uStack_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  uVar1 = (uint)param_1;
  uStack_8 = uVar1 << 0x10;
  uVar3 = uStack_8;
  puStack_20 = &LAB_00469e99;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uStack_8._2_1_ = (byte)param_1;
  uVar4 = uVar1 & 0xff;
  uStack_8 = uVar3;
  if (uStack_8._2_1_ < 0x2d) {
    if (uVar4 - 8 < 2) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405374(&local_c,*(undefined4 *)(&DAT_00776e8c + (uVar1 & 0xff) * 4));
      goto LAB_00469e25;
    }
    if (uVar4 == 0xd) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405374(&local_c,DAT_00776eb8);
      goto LAB_00469e25;
    }
    if (uVar4 == 0x1b) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405374(&local_c,DAT_00776eb4);
      goto LAB_00469e25;
    }
    uVar5 = (undefined2)(uVar4 - 0x29 >> 0x10);
    if (uVar4 - 0x20 < 9) {
      bVar6 = uStack_8._2_1_ + 4;
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405374(&local_c,*(undefined4 *)(&DAT_00776e2c + (uint)bVar6 * 4));
      goto LAB_00469e25;
    }
  }
  else if (uStack_8._2_1_ < 0x41) {
    if (uVar4 - 0x2d < 2) {
      bVar6 = uStack_8._2_1_ + 0xd;
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405374(&local_c,*(undefined4 *)(&DAT_00776df8 + (uint)bVar6 * 4));
      goto LAB_00469e25;
    }
    uVar5 = (undefined2)(uVar4 - 0x3a >> 0x10);
    if (uVar4 - 0x30 < 10) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004054c4(&local_c,uVar1 & 0xff);
      goto LAB_00469e25;
    }
  }
  else {
    if (uVar4 - 0x41 < 0x1a) {
      FUN_004054c4(&local_c,uVar1 & 0xff);
      goto LAB_00469e25;
    }
    if (uVar4 - 0x60 < 10) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004054c4(&local_c,(uVar1 & 0xff) - 0x30);
      goto LAB_00469e25;
    }
    uVar5 = (undefined2)(uVar4 - 0x88 >> 0x10);
    if (uVar4 - 0x70 < 0x18) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0040d0a8((uVar1 & 0xff) - 0x6f,&local_10);
      FUN_004055e8(&local_c,&DAT_00469eb0,local_10);
      goto LAB_00469e25;
    }
  }
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00469c5c(CONCAT22(uVar5,param_1),&local_c);
LAB_00469e25:
  if (local_c == 0) {
    FUN_004052dc(param_2);
  }
  else {
    FUN_004052dc(param_2);
    if ((uStack_8 & 0x20000000) != 0) {
      FUN_004055a4(param_2,DAT_00776ee8);
    }
    if ((uStack_8 & 0x40000000) != 0) {
      FUN_004055a4(param_2,DAT_00776eec);
    }
    if ((uStack_8 & 0x80000000) != 0) {
      FUN_004055a4(param_2,DAT_00776ef0);
    }
    FUN_004055a4(param_2,local_c);
  }
  puVar2 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00469ea0;
  puStack_20 = (undefined1 *)0x469e98;
  FUN_00405300(&local_10,2,puVar2);
  return;
}

