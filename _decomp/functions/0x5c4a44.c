// rea decompile_all
// name: FUN_005c4a44
// address: 0x5c4a44
// body: available
// range: 0x5c4a44-0x5c4b7b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c4a6a (push 0x5c4b7c followed by fs-segment stack chaining); handler 0x5c4b7c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c4a44(int *param_1,int *param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_005c4b7c;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_3;
  if ((*param_2 < 0) ||
     (iVar3 = (**(code **)(*param_1 + 0x14))(), puVar1 = puStack_30, iVar3 <= *param_2)) {
    puStack_30 = puVar1;
    FUN_004052dc(local_8);
  }
  else {
    (**(code **)(*param_1 + 0xc))(param_1,*param_2,&local_c);
    *param_2 = *param_2 + 1;
    FUN_0040cb5c(param_1[0xc],&local_10);
    iVar3 = (**(code **)PTR_DAT_0078665c)(local_10,local_c);
    puVar5 = &local_14;
    iVar4 = FUN_0040559c(local_10);
    FUN_004057fc(local_c,iVar4 + iVar3,0x7fffffff,puVar5);
    FUN_0040cb28(local_14,local_8);
    if ((char)param_1[0xd] != '\0') {
      while (iVar3 = (**(code **)(*param_1 + 0x14))(), *param_2 < iVar3) {
        (**(code **)(*param_1 + 0xc))(param_1,*param_2,&local_c);
        cVar2 = FUN_0059a498(local_c,1,&DAT_005c4b94);
        if (cVar2 == '\0') break;
        FUN_0040ca88(*local_8,&local_18);
        FUN_0040ca88(local_c,&local_1c);
        FUN_0040565c(local_8,3);
        *param_2 = *param_2 + 1;
      }
    }
    FUN_0040ca88(*local_8,&local_20);
    FUN_00405330(local_8,local_20);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005c4b83;
  puStack_34 = (undefined1 *)0x5c4b7b;
  FUN_00405300(&local_20,6,puVar1);
  return;
}

