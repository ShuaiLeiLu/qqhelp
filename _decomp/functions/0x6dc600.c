// rea decompile_all
// name: FUN_006dc600
// address: 0x6dc600
// body: available
// range: 0x6dc600-0x6dc711 inclusive
// range: 0x6dc71c-0x6dc774 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc629 (push 0x6dc775 followed by fs-segment stack chaining); handler 0x6dc775 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc637 (push 0x6dc712 followed by fs-segment stack chaining); handler 0x6dc712 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dc600(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  int iVar4;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = 4;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (int *)0x6dc61e;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = &LAB_006dc775;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_006dc712;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_10,local_8);
  FUN_005e5b04(local_10,&local_c);
  (**(code **)(*local_c + 0x24))(local_c,u_hero_006dc788,(int)register0x00000010 + -0x14);
  FUN_00407318(&local_c,unaff_EBX);
  FUN_005e5b04(&DAT_006dc798,(int)register0x00000010 + -0x18);
  FUN_00407318(&DAT_0078dbd4,unaff_ESI);
  iVar2 = (**(code **)(*local_c + 0x90))();
  iVar2 = *(int *)(iVar2 + 8);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_20);
      (**(code **)(*local_20 + 0x4c))(local_20,u_name_006dc7a4,(int)register0x00000010 + -0x1c);
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_28);
      (**(code **)(*local_28 + 0x4c))(local_28,&DAT_006dc7b4,&local_24);
      FUN_00405ba0(&local_24,u__name_006dc7c0);
      (**(code **)(*DAT_0078dbd4 + 0x50))(DAT_0078dbd4,local_24,unaff_EDI);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  piVar1 = local_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006dc77c;
  local_24 = (undefined1 *)0x6dc731;
  FUN_00407300(&local_28,local_28,piVar1);
  local_24 = (undefined1 *)0x6dc739;
  FUN_004059e8(&local_24);
  local_24 = (undefined1 *)0x6dc741;
  FUN_00407300(&local_20);
  local_24 = (undefined1 *)0x6dc749;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (undefined1 *)0x6dc75c;
  FUN_00405f54((int)register0x00000010 + -0x18,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6dc764;
  FUN_004059e8(&local_10);
  local_24 = (undefined1 *)0x6dc76c;
  FUN_00407300(&local_c);
  local_24 = (undefined1 *)0x6dc774;
  FUN_004052dc(&local_8);
  return;
}

