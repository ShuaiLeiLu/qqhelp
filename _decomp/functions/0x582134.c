// rea decompile_all
// name: FUN_00582134
// address: 0x582134
// body: available
// range: 0x582134-0x582202 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58217c (push 0x582227 followed by fs-segment stack chaining); handler 0x582227 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58218a (push 0x582203 followed by fs-segment stack chaining); handler 0x582203 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00582134(int *param_1,int param_2,int param_3,uint param_4,uint *param_5,int *param_6)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  int local_3c [4];
  int local_2c;
  int local_28;
  undefined1 auStack_24 [32];
  
  puStack_4c = auStack_24 + 0x20;
  puStack_58 = auStack_24 + 0x20;
  piVar5 = local_3c;
  for (iVar3 = 0xe; iVar3 != 0; iVar3 = iVar3 + -1) {
    *piVar5 = *param_1;
    param_1 = param_1 + 1;
    piVar5 = piVar5 + 1;
  }
  uVar4 = param_3 + 0xffU & 0xffffff00;
  if (param_4 == 0) {
    *param_5 = uVar4;
  }
  else {
    *param_5 = param_4;
  }
  *param_6 = 0;
  puStack_50 = &LAB_00582227;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_5c = &LAB_00582203;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  iVar3 = 0;
  local_3c[0] = param_2;
  local_3c[1] = param_3;
  do {
    puVar1 = puStack_58;
    if ((iVar3 == 1) || (local_3c[1] < 1)) {
      *in_FS_OFFSET = uStack_60;
      puStack_58 = &LAB_0058220a;
      puStack_5c = (undefined1 *)0x5821fb;
      uVar2 = FUN_00581fc8(local_3c,uStack_60,puVar1);
      puStack_5c = (undefined1 *)0x582202;
      FUN_00581f00(uVar2,1);
      return;
    }
    do {
      FUN_00402f30(param_6,*param_5);
      local_3c[3] = *param_6 + local_28;
      local_2c = *param_5 - local_28;
      uVar2 = FUN_00581fb8(local_3c,0);
      iVar3 = FUN_00581f00(uVar2,0);
      *param_5 = *param_5 + uVar4;
      if (iVar3 == 1) break;
    } while (local_2c < 1);
  } while( true );
}

