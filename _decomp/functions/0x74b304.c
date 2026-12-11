// rea decompile_all
// name: FUN_0074b304
// address: 0x74b304
// body: available
// range: 0x74b304-0x74b421 inclusive
// range: 0x74b42c-0x74b449 inclusive
// range: 0x74b451-0x74b457 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74b334 (push 0x74b44a followed by fs-segment stack chaining); handler 0x74b44a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74b342 (push 0x74b422 followed by fs-segment stack chaining); handler 0x74b422 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074b304(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x74b317;
  iVar3 = FUN_006ebd64();
  puStack_20 = (undefined1 *)0x74b326;
  uVar4 = FUN_006549a0(PTR_DAT_006542d8,1);
  puStack_24 = &LAB_0074b44a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_30 = &LAB_0074b422;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (*(char *)(iVar3 + 6) == '\0') {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = (undefined1 *)0x74b35b;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc(0,uStack_34,(int)register0x00000010 + -4);
  }
  else {
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshTimeExp_0074b45c);
    puVar1 = puStack_2c;
    if (cVar2 == '\0') {
      if ((*(char *)(*(int *)PTR_DAT_00786710 + 0x825) == '\0') &&
         (*(char *)(DAT_0078dc08 + 0x140) == '\0')) {
        *(undefined1 *)(*(int *)PTR_DAT_00786710 + 0x825) = 1;
        if ((*(char *)(iVar3 + 6) == '\0') || (param_2 < 0)) {
          uVar5 = FUN_0074b294();
          *(undefined4 *)(*(int *)PTR_DAT_00786710 + 0x82c) = uVar5;
        }
        else {
          *(int *)(*(int *)PTR_DAT_00786710 + 0x82c) = param_2;
        }
        FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,1);
        puVar1 = puStack_20;
        *in_FS_OFFSET = uStack_34;
        *in_FS_OFFSET = uStack_28;
        puStack_20 = (undefined1 *)0x74b451;
        puStack_24 = (undefined1 *)0x74b441;
        FUN_004043ac(uVar4,uStack_28,puVar1);
        puStack_24 = (undefined1 *)0x74b449;
        FUN_004043ac(iVar3);
        return;
      }
      *in_FS_OFFSET = uStack_34;
      puStack_2c = (undefined1 *)0x74b3b5;
      FUN_00404cfc(0,uStack_34,puVar1);
    }
    else {
      *in_FS_OFFSET = uStack_34;
      puStack_2c = (undefined1 *)0x74b385;
      FUN_00404cfc(0,uStack_34,puVar1);
    }
  }
  return;
}

