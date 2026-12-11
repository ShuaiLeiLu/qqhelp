// rea decompile_all
// name: FUN_0042cb54
// address: 0x42cb54
// body: available
// range: 0x42cb54-0x42cc60 inclusive
// range: 0x42ccba-0x42ccd1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42cb72 (push 0x42ccf1 followed by fs-segment stack chaining); handler 0x42ccf1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42cb8c (push 0x42ccd2 followed by fs-segment stack chaining); handler 0x42ccd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42cbb3 (push 0x42ccb3 followed by fs-segment stack chaining); handler 0x42ccb3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42cbd0 (push 0x42cc61 followed by fs-segment stack chaining); handler 0x42cc61 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042cb54(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  
  puStack_24 = (undefined1 *)0x42cb67;
  (**(code **)(*DAT_0078abfc + 0x14))();
  puStack_28 = &LAB_0042ccf1;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x42cb7f;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_0042922c(DAT_0078ac18);
  puStack_34 = &LAB_0042ccd2;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  if (*(int *)(iVar2 + 8) < 1) {
    *in_FS_OFFSET = uStack_38;
    puStack_30 = &LAB_0042ccd9;
    puStack_34 = (undefined1 *)0x42ccd1;
    FUN_00429290(DAT_0078ac18,uStack_38,(int)register0x00000010 + -4);
    return;
  }
  puStack_3c = (undefined1 *)0x42cba5;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_40 = &LAB_0042ccb3;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x42cbc2;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_4c = &LAB_0042cc61;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  iVar8 = 0;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    while( true ) {
      puVar1 = puStack_48;
      if (*(int *)(iVar2 + 8) <= iVar8) {
        *in_FS_OFFSET = uStack_50;
        puStack_48 = &LAB_0042cc68;
        puStack_4c = (undefined1 *)0x42cc60;
        FUN_004043ac(uVar3,uStack_50,puVar1);
        return;
      }
      puVar4 = (undefined4 *)FUN_00428d5c(iVar2,iVar8);
      iVar5 = FUN_00428444(puVar4[4]);
      if (iVar5 == 0) break;
LAB_0042cc02:
      if (iVar5 != 0) {
        uVar7 = FUN_0042c9f8(iVar5,puVar4[5]);
        (**(code **)*puVar4)(puVar4,uVar7);
      }
      FUN_0042cad4(puVar4[1]);
      FUN_00428be0(iVar2,iVar8,(int)register0x00000010 + -4);
      FUN_004043ac(puVar4);
    }
    iVar6 = FUN_004247ec(puVar4[1],puVar4[3]);
    if (iVar6 != 0) goto LAB_0042cc02;
    FUN_0042cb0c(puVar4[1]);
    iVar8 = iVar8 + 1;
  } while( true );
}

