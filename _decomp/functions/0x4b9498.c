// rea decompile_all
// name: FUN_004b9498
// address: 0x4b9498
// body: available
// range: 0x4b9498-0x4b95e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b94dd (push 0x4b98d1 followed by fs-segment stack chaining); handler 0x4b98d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b957f (push 0x4b95e8 followed by fs-segment stack chaining); handler 0x4b95e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b9498(int *param_1,undefined4 *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  char *pcStack_6c;
  int *piStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined1 local_4c [48];
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 *local_c;
  undefined4 local_8;
  
  uStack_60 = 0;
  uStack_64 = 0;
  piStack_68 = param_1 + 0x11;
  pcStack_6c = s_Transfering____004b98e8;
  puStack_70 = (undefined1 *)0x4b94c8;
  local_c = param_2;
  local_8 = param_1;
  FUN_004045b4(param_1,param_1,0);
  local_1c = 0;
  local_18 = 0;
  puStack_74 = &LAB_004b98d1;
  uStack_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_78;
  puStack_7c = (undefined1 *)0x4b94e8;
  puStack_70 = local_4c + 0x48;
  cVar1 = FUN_0043b9c8(local_8);
  if (cVar1 == '\0') {
    puStack_7c = (undefined1 *)0x4b9502;
    iVar2 = FUN_004b9ce8(local_8,*(undefined1 *)((int)local_c + 9),*(undefined1 *)(local_c + 2));
    local_8[0x21] = iVar2;
  }
  if (*(char *)(local_c + 2) == '\x10') {
    local_14 = local_8[0x21] >> 1;
    if (local_14 < 0) {
      local_14 = local_14 + (uint)((local_8[0x21] & 1U) != 0);
    }
  }
  else {
    local_14 = local_8[0x21];
  }
  if (local_8[0x22] != 0) {
    puStack_7c = (undefined1 *)0x4b954c;
    (**(code **)(*local_8 + 0x38))(local_8,local_8[0x22]);
  }
  puStack_7c = (undefined1 *)0x4b9559;
  (**(code **)(*local_8 + 0x40))(local_8,*local_c);
  puStack_7c = (undefined1 *)0x4b9567;
  (**(code **)(*local_8 + 0x34))(local_8,local_c[1]);
  puStack_7c = (undefined1 *)0x4b956f;
  FUN_0043b8dc(local_8);
  puStack_7c = (undefined1 *)0x4b9574;
  FUN_004369bc();
  puStack_80 = &LAB_004b95e8;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_7c = local_4c + 0x48;
  iVar2 = FUN_0043b8dc(local_8);
  FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),local_8[0x25]);
  uVar3 = (**(code **)(*local_8 + 0x20))();
  puVar5 = local_4c;
  uVar4 = (**(code **)(*local_8 + 0x2c))();
  FUN_0042742c(0,0,uVar4,puVar5,uVar3);
  puVar5 = local_4c;
  uVar3 = FUN_0043b8dc(local_8);
  FUN_00436904(uVar3,puVar5);
  puVar5 = puStack_7c;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_004b95ef;
  puStack_80 = (undefined1 *)0x4b95e2;
  FUN_0043b8dc(local_8,uStack_84,puVar5);
  puStack_80 = (undefined1 *)0x4b95e7;
  FUN_00436da4();
  return;
}

