// rea decompile_all
// name: FUN_00653d6c
// address: 0x653d6c
// body: available
// range: 0x653d6c-0x653ea9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x653da2 (push 0x653eaa followed by fs-segment stack chaining); handler 0x653eaa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00653d6c(int param_1,char param_2,undefined4 param_3,char param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int *extraout_ECX;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 local_2c;
  undefined1 local_28 [8];
  undefined1 auStack_12 [14];
  
  iVar4 = 6;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  piVar5 = (int *)0x0;
  UNLOCK();
  if (param_2 != '\0') {
    local_34 = (undefined1 *)0x653d8f;
    param_1 = FUN_00404724();
    piVar5 = extraout_ECX;
  }
  local_38 = &LAB_00653eaa;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  *(int **)(param_1 + 0x14) = piVar5;
  local_34 = auStack_12 + 0xe;
  iVar4 = (**(code **)(*piVar5 + 0x7c))();
  *(int *)(param_1 + 0x20) = iVar4 + -1;
  uVar3 = FUN_00404568(*(undefined4 *)(*(int *)(param_1 + 0x14) + 0x34),PTR_PTR_00645d20);
  *(undefined4 *)(param_1 + 0x18) = uVar3;
  FUN_00423834(auStack_12 + -6);
  FUN_0041b874(param_1 + 0x38,auStack_12 + -6);
  FUN_00423834(local_28);
  FUN_0041b874(param_1 + 0x28,local_28);
  cVar2 = FUN_0064dfec(*(undefined4 *)(param_1 + 0x18),param_1 + 0x1c);
  if (cVar2 != '\0') {
    if (param_4 != '\0') {
      if (*(char *)(*(int *)(param_1 + 0x14) + 0x41) != '\0') {
        uVar3 = *(undefined4 *)(param_1 + 0x18);
        FUN_00636704(*(undefined4 *)(param_1 + 0x14),&local_34);
        local_30 = local_34;
        local_2c = 0xb;
        FUN_004077e0(PTR_PTR_00787034,&local_38);
        FUN_006341e0(local_38,&local_30,0,uVar3);
      }
      if (1 < (byte)(*(char *)(*(int *)(param_1 + 0x18) + 0x9d) - 2U)) {
        FUN_004077e0(PTR_PTR_00786d0c,&local_3c);
        FUN_00634134(local_3c,*(undefined4 *)(param_1 + 0x18));
      }
    }
    if (param_4 == '\x01') {
      FUN_00654218(param_1);
    }
    else {
      FUN_00653f7c(param_1);
    }
  }
  puVar1 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_00653eb1;
  local_38 = (undefined1 *)0x653e96;
  FUN_00405300(&local_3c,3,puVar1);
  local_38 = (undefined1 *)0x653ea9;
  FUN_00405f54(local_28,PTR_DAT_00401160,2);
  return;
}

