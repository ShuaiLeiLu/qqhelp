// rea decompile_all
// name: FUN_0064c3d0
// address: 0x64c3d0
// body: available
// range: 0x64c3d0-0x64c53b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64c3ec (push 0x64c53c followed by fs-segment stack chaining); handler 0x64c53c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064c3d0(void)

{
  undefined1 *puVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  int in_stack_00000004;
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
  piVar5 = (int *)(in_stack_00000004 + -4);
  puStack_24 = &LAB_0064c53c;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar4 = FUN_00651bd4(*piVar5);
  if (iVar4 == 0) {
    bVar2 = FUN_00651e98(*piVar5);
    if (DAT_0064c550 != (bVar2 & DAT_0064c54c)) {
      FUN_004077e0(PTR_PTR_00786500,&local_8);
      FUN_00634134(local_8,0);
    }
  }
  *(undefined1 *)(*piVar5 + 0x1ee) = 0;
  FUN_0041b874(in_stack_00000004 + -0x18,PTR_DAT_0078679c);
  cVar3 = FUN_00651b64(*piVar5);
  if ((byte)(cVar3 - 4U) < 2) {
    iVar4 = FUN_00651bd4(*piVar5);
    if (iVar4 == 0) {
      FUN_00651cb4(*piVar5,&local_c);
      bVar6 = true;
      FUN_00405cb0(local_c);
      if (!bVar6) {
        FUN_00651cb4(*piVar5,&local_10);
        FUN_0041fc18(in_stack_00000004 + -0x18,local_10);
      }
    }
    else {
      FUN_00651bd4(*piVar5);
      FUN_006344ac();
      iVar4 = FUN_00651bd4(*piVar5);
      FUN_0041fc7c(in_stack_00000004 + -0x18,*(undefined4 *)(iVar4 + 0x6c));
    }
    FUN_0064b714(*(undefined4 *)(*piVar5 + 0x1a0));
    FUN_00651ac0(*piVar5,&local_14);
    FUN_0041fc18(in_stack_00000004 + -0x28,local_14);
  }
  else {
    (**(code **)(*(int *)*piVar5 + 0x270))((int *)*piVar5,1,1);
    (**(code **)(**(int **)(*piVar5 + 0x1a0) + 0x30))(*(int **)(*piVar5 + 0x1a0),1);
    FUN_0064c070(*piVar5);
    FUN_0041fc7c(in_stack_00000004 + -0x28,*(undefined4 *)(*(int *)(*piVar5 + 0x1a0) + 0x30));
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0064c543;
  puStack_24 = (undefined1 *)0x64c533;
  FUN_00405a00(&local_14,3,puVar1);
  puStack_24 = (undefined1 *)0x64c53b;
  FUN_004052dc(&local_8);
  return;
}

