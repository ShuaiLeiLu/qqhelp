// rea decompile_all
// name: FUN_00608e3c
// address: 0x608e3c
// body: available
// range: 0x608e3c-0x608f1e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x608e60 (push 0x608f1f followed by fs-segment stack chaining); handler 0x608f1f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00608e3c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  char local_11;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_30 = &LAB_00608f1f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_c = param_3;
  local_8 = param_2;
  cVar2 = FUN_00609088(param_1,param_2,param_3,param_4);
  if ((cVar2 != '\0') && (3 < param_4)) {
    FUN_004054d4(param_1 + 0x14,*(undefined4 *)(param_1 + 4));
    iVar3 = FUN_0040559c(*(undefined4 *)(param_1 + 0x14));
    local_11 = *(char *)(iVar3 + *(int *)(param_1 + 0x14));
    FUN_004052dc(param_1 + 0x18);
    if (local_11 == '\0') {
      local_18 = 0;
      puVar7 = &local_1c;
      puVar6 = &local_10;
      iVar3 = FUN_0040559c(*(undefined4 *)(param_1 + 0x14));
      iVar4 = FUN_0040559c(*(undefined4 *)(param_1 + 0x14));
      cVar2 = FUN_00608648(iVar4 + *(int *)(param_1 + 4) + 2,(param_4 - iVar3) + -2,&local_18,puVar6
                           ,puVar7);
      if (cVar2 != '\0') {
        FUN_00405928(param_1 + 0x18,local_1c);
        uVar5 = thunk_FUN_004057a8(param_1 + 0x18);
        FUN_00408b14(uVar5,local_18,local_1c);
      }
      FUN_00402f10(local_18);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00608f26;
  puStack_30 = (undefined1 *)0x608f1e;
  FUN_004052dc(&local_10,uStack_34,puVar1);
  return;
}

