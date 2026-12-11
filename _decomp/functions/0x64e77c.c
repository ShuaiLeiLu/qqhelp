// rea decompile_all
// name: FUN_0064e77c
// address: 0x64e77c
// body: available
// range: 0x64e77c-0x64e903 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64e7a8 (push 0x64e904 followed by fs-segment stack chaining); handler 0x64e904 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064e77c(int param_1,char param_2,undefined4 param_3,int *param_4)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  int *local_3c;
  undefined4 local_38;
  int *local_34;
  undefined4 local_30;
  int *piStack_2c;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  int *local_10;
  int *local_c;
  undefined3 local_8;
  char cStack_5;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  piVar3 = (int *)&DAT_00000006;
  do {
    piVar3 = (int *)((int)piVar3 + -1);
  } while (piVar3 != (int *)0x0);
  LOCK();
  UNLOCK();
  local_c = (int *)0x0;
  local_8 = 0;
  local_24 = (int *)&LAB_0064e904;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  piStack_2c = (int *)0x64e7b2;
  cStack_5 = param_2;
  cVar1 = FUN_00641974(param_1);
  if ((cVar1 == '\0') && ((byte)(*(char *)(param_1 + 0x9d) - 1U) < 2)) {
    piStack_2c = (int *)0x64e7d4;
    FUN_006418cc(param_1);
    if (cStack_5 == '\b') {
      piStack_2c = (int *)0x64e7eb;
      piStack_2c = (int *)FUN_0041b448(param_4);
      local_30 = 0x64e7f4;
      local_30 = FUN_00407300(&local_10);
      local_34 = (int *)0x64e7fd;
      iVar2 = (**(code **)(*local_c + 0x7c))();
      local_34 = (int *)0x64e80a;
      FUN_0041f9a4(&local_20,iVar2 + -1,0xfc);
      local_3c = unaff_ESI;
      local_38 = unaff_EBX;
      local_34 = piVar3;
      FUN_00407300(&local_24);
      (**(code **)(**(int **)(param_1 + 0x178) + 0x54))();
      FUN_00407410();
      (**(code **)(*local_24 + 0x28))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x4c))();
      local_30 = 0x64e84c;
      FUN_00407410();
    }
    else if (cStack_5 == '\t') {
      piStack_2c = (int *)0x64e855;
      piStack_2c = (int *)FUN_0041b448(param_4);
      local_30 = 0x64e85e;
      local_30 = FUN_00407300(&local_28);
      local_34 = (int *)0x64e867;
      iVar2 = (**(code **)(*local_c + 0x7c))();
      local_34 = (int *)0x64e874;
      FUN_0041f9a4(&local_38,iVar2 + -1,0xfc);
      local_34 = piStack_2c;
      local_38 = local_30;
      local_3c = piStack_2c;
      FUN_00407300(&local_3c);
      (**(code **)(**(int **)(param_1 + 0x178) + 0x54))();
      FUN_00407410();
      (**(code **)(*local_3c + 0x28))();
      FUN_00407410();
      (**(code **)(*local_28 + 0x50))();
      local_30 = 0x64e8b6;
      FUN_00407410();
    }
    else {
      piStack_2c = param_4;
      local_30 = 0x64e8c6;
      FUN_0064075c(param_1,cStack_5,local_c);
    }
  }
  else {
    piStack_2c = (int *)0x64e7c8;
    FUN_00423834(param_4);
  }
  piVar3 = local_24;
  *in_FS_OFFSET = piStack_2c;
  local_24 = (int *)&LAB_0064e90b;
  local_28 = (int *)0x64e8db;
  FUN_00407300(&local_3c,piStack_2c,piVar3);
  local_28 = (int *)0x64e8e3;
  FUN_0041b448(&local_38);
  local_28 = (int *)0x64e8eb;
  FUN_00407300(&local_28);
  local_28 = (int *)0x64e8f3;
  FUN_00407300(&local_24);
  local_28 = (int *)0x64e8fb;
  FUN_0041b448(&local_20);
  local_28 = (int *)0x64e903;
  FUN_00407300(&local_10);
  return;
}

