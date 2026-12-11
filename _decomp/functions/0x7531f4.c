// rea decompile_all
// name: FUN_007531f4
// address: 0x7531f4
// body: available
// range: 0x7531f4-0x7532e9 inclusive
// range: 0x7532f4-0x75333c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75321e (push 0x75333d followed by fs-segment stack chaining); handler 0x75333d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x753230 (push 0x7532ea followed by fs-segment stack chaining); handler 0x7532ea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007531f4(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int extraout_EDX;
  int *unaff_ESI;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 5;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_24 = (int *)&LAB_0075333d;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_007532ea;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  FUN_0040d0a8(param_2,&local_20);
  FUN_00405b74((int)register0x00000010 + -0x1c,local_20);
  (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
            (*(int **)(param_1 + 0x69c),unaff_EDI,(int)register0x00000010 + -0x18);
  iVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_likeItems_00753354);
  iVar4 = *(int *)(iVar4 + 8);
  if (-1 < iVar4 + -1) {
    iVar5 = 0;
    do {
      FUN_0040d0a8(param_2,&local_30);
      FUN_00405b74(&local_2c,local_30);
      (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                (*(int **)(param_1 + 0x69c),local_2c,&local_28);
      uVar2 = (**(code **)(*local_28 + 0x5c))(local_28,u_likeItems_00753354);
      FUN_005ecadc(uVar2,iVar5,&local_24);
      iVar3 = (**(code **)(*local_24 + 0x34))(local_24,&DAT_0075336c);
      if (extraout_EDX == 0 && iVar3 == 0) break;
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  puVar1 = local_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_00753344;
  local_24 = (int *)0x753309;
  FUN_004052dc(&local_30,local_28,puVar1);
  local_24 = (int *)0x753311;
  FUN_004059e8(&local_2c);
  local_24 = (int *)0x753324;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x75332c;
  FUN_004052dc(&local_20);
  local_24 = (int *)0x753334;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (int *)0x75333c;
  FUN_00407300((int)register0x00000010 + -0x18);
  return;
}

