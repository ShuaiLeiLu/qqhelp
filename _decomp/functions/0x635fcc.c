// rea decompile_all
// name: FUN_00635fcc
// address: 0x635fcc
// body: available
// range: 0x635fcc-0x63608a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x635fea (push 0x63608b followed by fs-segment stack chaining); handler 0x63608b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00635fcc(int *param_1)

{
  undefined4 ****ppppuVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 local_44 [16];
  undefined1 local_34 [8];
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined4 ****local_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = local_34 + 0x30;
  iVar4 = 8;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  puStack_1c = &LAB_0063608b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((char)param_1[0x1d] == '\0') {
    if (param_1[0x19] != 0) {
      local_24 = (undefined4 ****)0x636032;
      cVar2 = FUN_0063f670(param_1[0x19]);
      if (cVar2 != '\0') {
        local_24 = (undefined4 ****)param_1[0x1c];
        puStack_28 = local_34;
        uStack_2c = 0x63604c;
        FUN_00640458(param_1[0xd],param_1[0x1a],local_44);
        uStack_2c = 0x63605d;
        (**(code **)(*(int *)param_1[0x19] + 0x248))((int *)param_1[0x19],param_1[0x1b],local_44);
        uStack_2c = 0x63606a;
        (**(code **)(*param_1 + 0xb4))(param_1,local_34);
      }
    }
  }
  else {
    local_24 = (undefined4 ****)0x636001;
    uStack_18 = local_34 + 0x30;
    FUN_00640458(param_1[0xd],param_1[0x1a],&local_24);
    local_24 = &local_24;
    puStack_28 = (undefined1 *)0x63600c;
    uVar3 = FUN_00636874(param_1);
    ppppuVar1 = local_24;
    local_24 = (undefined4 ****)0x636015;
    FUN_00635394(uVar3,ppppuVar1,local_34 + 0x20);
    local_24 = (undefined4 ****)0x636022;
    (**(code **)(*param_1 + 0xb4))(param_1,local_34 + 0x20);
  }
  *in_FS_OFFSET = uStack_20;
  uStack_18 = &LAB_00636092;
  puStack_1c = (undefined1 *)0x63608a;
  FUN_00405f54(local_44,PTR_DAT_00401160,4);
  return;
}

