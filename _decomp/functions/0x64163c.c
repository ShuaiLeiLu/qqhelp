// rea decompile_all
// name: FUN_0064163c
// address: 0x64163c
// body: available
// range: 0x64163c-0x6417cf inclusive
// range: 0x6417d7-0x6417ec inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x641659 (push 0x6417ed followed by fs-segment stack chaining); handler 0x6417ed lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x641784 (push 0x6417d0 followed by fs-segment stack chaining); handler 0x6417d0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064163c(int *param_1,byte param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_1c = &LAB_006417ed;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_9 = param_2;
  local_8 = param_1;
  if ((char)param_1[0x22] != '\0') {
LAB_006417d7:
    puStack_18 = puVar1;
    puVar1 = puStack_18;
    *in_FS_OFFSET = uStack_20;
    puStack_18 = &LAB_006417f4;
    puStack_1c = (undefined1 *)0x6417ec;
    FUN_004052dc(&local_10,uStack_20,puVar1);
    return;
  }
  if ((param_2 & 1) == 0) {
    uStack_24 = 0;
    puStack_28 = (undefined1 *)0x6416db;
    cVar2 = (**(code **)(*param_1 + 0x1f0))
                      (param_1,*(undefined4 *)(param_1[0x17] + param_1[0x14] * 4),0);
    if (cVar2 != '\0') {
      puStack_28 = (undefined1 *)0x0;
      puStack_2c = (undefined1 *)0x6416fd;
      cVar2 = (**(code **)(*local_8 + 0x1f0))
                        (local_8,*(undefined4 *)(local_8[0x17] + local_8[0x14] * 4),1);
      if (cVar2 != '\0') {
        puStack_28 = (undefined1 *)0x0;
        puStack_2c = (undefined1 *)0x64171f;
        cVar2 = (**(code **)(*local_8 + 0x1f0))
                          (local_8,*(undefined4 *)(local_8[0x17] + local_8[0x14] * 4),2);
        if (cVar2 != '\0') {
          puStack_28 = (undefined1 *)0x64172e;
          (**(code **)(*local_8 + 0x90))();
          puStack_28 = (undefined1 *)0x64173d;
          (**(code **)(*local_8 + 0xac))(local_8,2,0);
          puVar1 = puStack_18;
          goto LAB_006417d7;
        }
      }
    }
  }
  else {
    uStack_24 = 0x64167a;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_006418e4(param_1);
    uStack_24 = 1;
    puStack_28 = (undefined1 *)0x641698;
    cVar2 = (**(code **)(*local_8 + 0x1f0))
                      (local_8,*(undefined4 *)(local_8[0x17] + local_8[0x14] * 4),0);
    if (cVar2 != '\0') {
      puStack_28 = (undefined1 *)0x6416ad;
      FUN_004077e0(PTR_PTR_007869e4,&local_10);
      puStack_28 = (undefined1 *)0x6416b8;
      FUN_00634134(local_10,local_8);
    }
  }
  if ((local_9 & 2) == 0) {
    iVar3 = local_8[0x15];
  }
  else {
    iVar3 = (int)(local_8[0x13] - 1U) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_8[0x13] - 1U & 1) != 0);
    }
  }
  puStack_28 = (undefined1 *)0x64176e;
  FUN_006417fc(local_8,local_8[0x14],0);
  puStack_28 = (undefined1 *)0x641779;
  (**(code **)(*local_8 + 0x118))();
  puStack_2c = &LAB_006417d0;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  for (; 0 < iVar3; iVar3 = iVar3 + -1) {
    cVar2 = (**(code **)(*local_8 + 0x148))();
    if (cVar2 == '\0') break;
  }
  (**(code **)(*local_8 + 0x13c))();
  (**(code **)(*local_8 + 0x144))();
  *in_FS_OFFSET = uStack_30;
  puStack_28 = (undefined1 *)0x6417d7;
  puStack_2c = (undefined1 *)0x6417cf;
  (**(code **)(*local_8 + 0xac))(local_8,2,0);
  return;
}

