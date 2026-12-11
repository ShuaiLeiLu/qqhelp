// rea decompile_all
// name: FUN_004b7f4c
// address: 0x4b7f4c
// body: available
// range: 0x4b7f4c-0x4b80d0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b7f7c (push 0x4b80d1 followed by fs-segment stack chaining); handler 0x4b80d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b7f4c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined1 param_5,int param_6,int param_7)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 **ppuVar4;
  undefined1 *puVar5;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 local_14;
  undefined1 auStack_10 [12];
  
  local_24 = auStack_10 + 0xc;
  iVar3 = 4;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_004b80d1;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  if (param_7 < param_6) {
    local_24 = auStack_10 + 0xc;
    bVar1 = FUN_004b7aac(param_1,1);
    local_14 = param_7 + -1;
    if ((bVar1 & 1) != 0) {
      local_14 = -1;
    }
    FUN_004057fc(param_2,1,local_14,param_4);
    param_6 = param_6 - param_7;
    if (0 < param_6) {
      do {
        FUN_004054c4(auStack_10 + -8,param_5);
        FUN_004055a4(param_4,unaff_EBX);
        param_6 = param_6 + -1;
      } while (param_6 != 0);
    }
    puVar5 = auStack_10 + -0xc;
    uVar2 = FUN_0040559c(param_2);
    FUN_004057fc(param_2,local_14 + 1,uVar2,puVar5);
    FUN_004055a4(param_4,unaff_ESI);
  }
  else if (param_6 < param_7) {
    local_24 = auStack_10 + 0xc;
    bVar1 = FUN_004b7aac(param_1,1);
    if ((bVar1 & 1) == 0) {
      ppuVar4 = &local_28;
      uVar2 = FUN_0040559c(param_2);
      FUN_004057fc(param_2,param_7,uVar2,ppuVar4);
      puVar5 = local_28;
      FUN_004057fc(param_2,1,param_6 + -1,&local_2c);
      FUN_004055e8(param_4,local_2c,puVar5);
    }
    else {
      puVar5 = auStack_10 + -0x10;
      uVar2 = FUN_0040559c(param_2);
      FUN_004057fc(param_2,param_7 - param_6,uVar2,puVar5);
      FUN_004057fc(param_2,1,0xffffffff,&local_24);
      FUN_004055e8(param_4,local_24,unaff_EDI);
    }
  }
  else {
    FUN_00405330(param_4,param_2);
  }
  puVar5 = local_24;
  *in_FS_OFFSET = local_2c;
  local_24 = &LAB_004b80d8;
  local_28 = (undefined1 *)0x4b80d0;
  FUN_00405300(&local_2c,6,puVar5);
  return;
}

