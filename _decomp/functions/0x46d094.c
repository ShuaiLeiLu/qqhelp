// rea decompile_all
// name: FUN_0046d094
// address: 0x46d094
// body: available
// range: 0x46d094-0x46d1b5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46d0b8 (push 0x46d1b6 followed by fs-segment stack chaining); handler 0x46d1b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046d094(int *param_1,undefined4 param_2,int param_3)

{
  bool bVar1;
  undefined1 *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 *puVar7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_0046d1b6;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  bVar1 = false;
  local_c = param_3;
  local_8 = param_2;
  iVar3 = FUN_0040559c(*param_1);
  if (0 < iVar3) {
    iVar5 = 1;
    do {
      uVar4 = (uint)*(byte *)(*param_1 + -1 + iVar5);
      if (((byte)PTR_DAT_00787708[(int)uVar4 >> 3] >> (uVar4 & 7) & 1) != 0) {
        bVar1 = true;
        break;
      }
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (bVar1) {
    puVar7 = &local_10;
    iVar3 = FUN_0040559c(*param_1);
    uVar6 = iVar3 + -2 == 0;
    FUN_004057fc(*param_1,iVar3 + -2,3,puVar7);
    FUN_004056e8(local_10,&DAT_0046d1cc);
    if ((bool)uVar6) {
      puVar7 = &local_14;
      iVar3 = FUN_0040559c(*param_1);
      FUN_004057fc(*param_1,1,iVar3 + -3,puVar7);
      FUN_0040565c(param_1,6);
    }
    else {
      FUN_0040565c(param_1,5);
    }
  }
  else if (local_c != 0) {
    FUN_00405884(&DAT_0046d1e4,param_1,local_c);
  }
  puVar2 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0046d1bd;
  puStack_28 = (undefined1 *)0x46d1b5;
  FUN_00405300(&local_14,2,puVar2);
  return;
}

