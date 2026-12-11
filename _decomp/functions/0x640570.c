// rea decompile_all
// name: FUN_00640570
// address: 0x640570
// body: available
// range: 0x640570-0x64061b inclusive
// range: 0x640623-0x64064b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x640591 (push 0x64064c followed by fs-segment stack chaining); handler 0x64064c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6405be (push 0x64061c followed by fs-segment stack chaining); handler 0x64061c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00640570(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  uStack_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_0064064c;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x6405a0;
  iVar2 = FUN_004058e0(&DAT_00640664,param_2);
  if (iVar2 == 0) {
    puStack_34 = (undefined1 *)0x64062c;
    piVar3 = (int *)FUN_00640668(param_1,param_2);
    puStack_34 = (undefined1 *)0x640636;
    (**(code **)(*piVar3 + 0xb4))(piVar3,param_3);
    puVar1 = puStack_28;
    *in_FS_OFFSET = uStack_30;
    puStack_28 = &LAB_00640653;
    puStack_2c = (undefined1 *)0x64064b;
    FUN_0041b448(&local_18,uStack_30,puVar1);
    return;
  }
  puStack_34 = (undefined1 *)0x6405b0;
  local_8 = FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_38 = &LAB_0064061c;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00642660(param_1,local_8,param_2);
  iVar2 = *(int *)(local_8 + 8);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      piVar3 = (int *)FUN_00428d5c(local_8,iVar4);
      FUN_00421ee0();
      (**(code **)(*piVar3 + 0xb4))(piVar3,&local_18);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = (undefined1 *)0x640636;
  puStack_38 = (undefined1 *)0x64061b;
  FUN_004043ac(local_8,uStack_3c,puVar1);
  return;
}

