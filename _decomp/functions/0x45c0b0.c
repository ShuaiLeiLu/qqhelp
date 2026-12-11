// rea decompile_all
// name: FUN_0045c0b0
// address: 0x45c0b0
// body: available
// range: 0x45c0b0-0x45c19d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45c0cb (push 0x45c19e followed by fs-segment stack chaining); handler 0x45c19e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045c0b0(int *param_1,int param_2,char param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_20 = &LAB_0045c19e;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  cVar2 = FUN_00404544(param_2,PTR_PTR_00466004);
  if (cVar2 == '\0') goto LAB_0045c183;
  if (param_3 == '\0') {
LAB_0045c10e:
    FUN_0045a1e0(param_1,*(undefined4 *)(param_2 + 100));
  }
  else {
    FUN_0045a1b0(param_1,&local_8);
    uVar3 = local_8 == 0;
    if ((bool)uVar3) goto LAB_0045c10e;
    FUN_0045a1b0(param_1,&local_c);
    FUN_004056e8(local_c,param_1[2]);
    if ((bool)uVar3) goto LAB_0045c10e;
  }
  if (param_3 == '\0') {
LAB_0045c127:
    (**(code **)(*param_1 + 100))(param_1,*(undefined1 *)(param_2 + 0x6a));
  }
  else {
    cVar2 = (**(code **)(*param_1 + 0x50))();
    if (cVar2 == '\x01') goto LAB_0045c127;
  }
  if ((param_3 == '\0') || (param_1[0x20] == 0)) {
    FUN_00405330(param_1 + 0x20,*(undefined4 *)(param_2 + 0x7c));
  }
  if ((param_3 == '\0') || (*(char *)((int)param_1 + 0x57) == '\x01')) {
    FUN_0045a0d0(param_1,*(undefined1 *)(param_2 + 0x86));
  }
  if ((param_3 == '\0') || (*(short *)((int)param_1 + 0x122) == 0)) {
    param_1[0x48] = *(int *)(param_2 + 0x40);
    param_1[0x49] = *(int *)(param_2 + 0x44);
  }
LAB_0045c183:
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0045c1a5;
  puStack_20 = (undefined1 *)0x45c19d;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

