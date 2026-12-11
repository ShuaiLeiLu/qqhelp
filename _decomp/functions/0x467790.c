// rea decompile_all
// name: FUN_00467790
// address: 0x467790
// body: available
// range: 0x467790-0x467850 inclusive
// range: 0x467858-0x46788e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4677b9 (push 0x46788f followed by fs-segment stack chaining); handler 0x46788f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4677ec (push 0x467851 followed by fs-segment stack chaining); handler 0x467851 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00467790(int param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 uVar3;
  HBITMAP pHVar4;
  HBITMAP pHVar5;
  HIMAGELIST himl;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined1 *puVar7;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puVar7 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = (undefined1 *)0x4677ab;
  uVar1 = FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_24 = &LAB_0046788f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if ((*(char *)(param_1 + 0x41) == '\0') || (param_3 == -1)) {
    pHVar5 = (HBITMAP)0x0;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    pHVar4 = (HBITMAP)FUN_00467598(param_1,param_2,uVar1);
    himl = (HIMAGELIST)FUN_00467588(param_1);
    ImageList_Add(himl,pHVar4,pHVar5);
    puVar7 = puStack_20;
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_00467896;
    puStack_24 = (undefined1 *)0x46788e;
    FUN_004043ac(uVar1,uStack_28,puVar7);
    return;
  }
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  uVar6 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)register0x00000010 + -0x34;
  (**(code **)(*piVar2 + 8))(piVar2,param_2);
  FUN_0043ca54(piVar2,param_3);
  FUN_004673bc(param_1);
  uVar3 = (**(code **)(*piVar2 + 0x68))();
  pHVar4 = (HBITMAP)FUN_00467578(param_1,uVar3);
  pHVar5 = (HBITMAP)FUN_00467598(param_1,param_2,uVar1);
  ImageList_Add(*(HIMAGELIST *)(param_1 + 0x3c),pHVar5,pHVar4);
  *in_FS_OFFSET = uVar6;
  FUN_004043ac(piVar2,uVar6,puVar7);
  return;
}

