// rea decompile_all
// name: FUN_0062b57c
// address: 0x62b57c
// body: available
// range: 0x62b57c-0x62b700 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62b5a4 (push 0x62b701 followed by fs-segment stack chaining); handler 0x62b701 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062b57c(undefined4 param_1,short param_2)

{
  undefined1 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar6;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 local_10 [2];
  undefined1 auStack_e [2];
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = auStack_e + 10;
  iVar5 = 4;
  do {
    local_c = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_0062b701;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  uVar1 = *PTR_DAT_0078765c;
  uVar2 = (uint)PTR_DAT_0078765c >> 8;
  local_8 = param_1;
  FUN_00405330(0,param_1);
  while (*pcRam00000000 == '0') {
    uVar4 = 0;
    iVar5 = FUN_0040559c(pcRam00000000);
    FUN_004057fc(pcRam00000000,2,iVar5 + -1,uVar4);
  }
  if (param_2 == 0) {
    FUN_004055e8(0,&DAT_0062b718,pcRam00000000);
  }
  else if (param_2 < 1) {
    iVar5 = FUN_0040559c(pcRam00000000);
    if (-(int)param_2 < iVar5) {
      iVar5 = FUN_0040559c(pcRam00000000);
      if (-(int)param_2 < iVar5) {
        FUN_004057fc(pcRam00000000,1,-(int)param_2,&local_20);
        FUN_004054c4(&local_24,CONCAT31((int3)uVar2,uVar1));
        puVar6 = &local_28;
        uVar4 = FUN_0040559c(pcRam00000000);
        FUN_004057fc(pcRam00000000,1 - param_2,uVar4,puVar6);
        FUN_0040565c(0,3);
      }
    }
    else {
      iVar5 = FUN_0040559c(pcRam00000000);
      FUN_0040598c(0x30,-iVar5 - (int)param_2,local_10 + -0xc);
      FUN_004055a4(0,unaff_EDI);
    }
  }
  else {
    FUN_00403990(local_10,&DAT_0062b71c);
    FUN_00403960(local_10,local_10 + -4,2);
    FUN_00405540(&local_c,local_10);
    FUN_0040598c(0x30,(int)param_2,local_10 + -8,local_c);
    FUN_0040565c(0,3);
  }
  puVar3 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0062b708;
  local_24 = (undefined1 *)0x62b6f8;
  FUN_00405300(&local_28,5,puVar3);
  local_24 = (undefined1 *)0x62b700;
  FUN_004052dc(&local_c);
  return;
}

