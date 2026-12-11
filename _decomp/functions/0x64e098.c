// rea decompile_all
// name: FUN_0064e098
// address: 0x64e098
// body: available
// range: 0x64e098-0x64e180 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64e0b5 (push 0x64e181 followed by fs-segment stack chaining); handler 0x64e181 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064e098(int *param_1,undefined4 param_2)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_0064e181;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if ((*(char *)((int)param_1 + 0x9d) != '\x05') &&
     (puVar2 = (undefined1 *)((int)register0x00000010 + -4), 0 < param_1[0x19])) {
    (**(code **)(*(int *)param_1[0x5e] + 0x34))();
    FUN_00407410();
    if ((short)local_8 == 0) {
      (**(code **)(*(int *)param_1[0x5e] + 0x50))();
      FUN_00407410();
      uVar5 = (short)local_c == 0;
      if ((bool)uVar5) {
        FUN_0041b448(&local_1c);
        (**(code **)(*(int *)param_1[0x5e] + 0x38))();
        FUN_00407410();
        FUN_00423858(&local_1c,param_2);
        puVar2 = puStack_2c;
        if ((bool)uVar5) goto LAB_0064e16b;
      }
    }
    if (param_1[0x79] != 0) {
      cVar3 = FUN_0063f670(param_1[0x79]);
      if (cVar3 != '\0') {
        iVar1 = param_1[0x79];
        uVar4 = FUN_00641864(iVar1);
        FUN_0064e098(iVar1,uVar4);
      }
    }
    (**(code **)(*param_1 + 0x1dc))(param_1,param_2);
    FUN_006418e4(param_1);
    puVar2 = puStack_2c;
  }
LAB_0064e16b:
  puStack_2c = puVar2;
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0064e188;
  puStack_30 = (undefined1 *)0x64e180;
  FUN_0041b448(&local_1c,uStack_34,puVar2);
  return;
}

