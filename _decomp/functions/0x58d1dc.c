// rea decompile_all
// name: FUN_0058d1dc
// address: 0x58d1dc
// body: available
// range: 0x58d1dc-0x58d30b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58d1f6 (push 0x58d30c followed by fs-segment stack chaining); handler 0x58d30c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058d1dc(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_24 = &LAB_0058d30c;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  FUN_005909fc(param_2,0x3c,&local_8);
  FUN_00592000(local_8,&local_10,&local_14,&local_c);
  cVar2 = FUN_0058b48c(param_1);
  if (cVar2 != '\0') {
    iVar3 = FUN_0040559c(local_10);
    if (0 < iVar3) {
      iVar3 = FUN_0058920c(PTR_PTR_0058669c,1,param_1[1]);
      uVar4 = FUN_00589c0c(param_1,local_10);
      *(undefined4 *)(iVar3 + 0xc) = uVar4;
      (**(code **)(*param_1 + 0x9c))(param_1,iVar3);
    }
  }
  iVar3 = FUN_0040559c(local_c);
  if (0 < iVar3) {
    iVar3 = FUN_0058920c(PTR_PTR_00586458,1,param_1[1]);
    uVar4 = FUN_00589c0c(param_1,local_c);
    *(undefined4 *)(iVar3 + 0xc) = uVar4;
    (**(code **)(*param_1 + 0x9c))(param_1,iVar3);
    if (param_1[4] == -1) {
      param_1[4] = *(int *)(param_1[6] + 8) + -1;
    }
    FUN_0058b4c4(param_1,iVar3);
    FUN_0058b4b4(param_1,iVar3);
  }
  cVar2 = FUN_0058b48c(param_1);
  if (cVar2 != '\0') {
    iVar3 = FUN_0040559c(local_14);
    if (0 < iVar3) {
      iVar3 = FUN_0058920c(PTR_PTR_0058669c,1,param_1[1]);
      uVar4 = FUN_00589c0c(param_1,local_14);
      *(undefined4 *)(iVar3 + 0xc) = uVar4;
      (**(code **)(*param_1 + 0x9c))(param_1,iVar3);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0058d313;
  puStack_24 = (undefined1 *)0x58d30b;
  FUN_00405300(&local_14,4,puVar1);
  return;
}

