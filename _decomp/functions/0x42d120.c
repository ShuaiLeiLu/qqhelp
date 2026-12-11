// rea decompile_all
// name: FUN_0042d120
// address: 0x42d120
// body: available
// range: 0x42d120-0x42d210 inclusive
// range: 0x42d218-0x42d22d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d13c (push 0x42d22e followed by fs-segment stack chaining); handler 0x42d22e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d158 (push 0x42d211 followed by fs-segment stack chaining); handler 0x42d211 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042d120(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_24 = &LAB_0042d22e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar7 = param_1[0xc];
  local_8 = param_1;
  if (iVar7 == 0) {
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_0042d235;
    puStack_24 = (undefined1 *)0x42d22d;
    FUN_004052dc(&local_c,uStack_28,(int)register0x00000010 + -4);
    return;
  }
  puStack_30 = &LAB_0042d211;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  iVar7 = *(int *)(iVar7 + 8);
  if (-1 < iVar7 + -1) {
    iVar6 = 0;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      puVar3 = (undefined4 *)FUN_00428d5c(local_8[0xc],iVar6);
      FUN_00405374(&local_c,puVar3[5]);
      (**(code **)(*local_8 + 0x20))(local_8,&local_c);
      iVar4 = FUN_0042c9f8(puVar3[2],local_c);
      FUN_00428d5c(local_8[0xc],iVar6);
      FUN_0042d0a4();
      if (iVar4 == 0) {
        cVar2 = FUN_0042c908(puVar3);
        if (cVar2 == '\0') goto LAB_0042d1ea;
        uVar5 = FUN_00428d5c(local_8[0xc],iVar6);
        FUN_004291a4(DAT_0078ac18,uVar5);
        FUN_00428ec0(local_8[0xc],iVar6,0);
      }
      else {
LAB_0042d1ea:
        (**(code **)*puVar3)(puVar3,iVar4);
      }
      iVar6 = iVar6 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x42d218;
  puStack_30 = (undefined1 *)0x42d210;
  FUN_0042d260(local_8,uStack_34,puVar1);
  return;
}

