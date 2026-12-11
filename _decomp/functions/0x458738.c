// rea decompile_all
// name: FUN_00458738
// address: 0x458738
// body: available
// range: 0x458738-0x458991 inclusive
// range: 0x458a0b-0x458a0f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45876f (push 0x458a04 followed by fs-segment stack chaining); handler 0x458a04 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x458787 (push 0x458992 followed by fs-segment stack chaining); handler 0x458992 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00458738(char param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_e;
  undefined4 local_a;
  undefined1 local_6 [2];
  
  puStack_18 = local_6 + 2;
  puStack_24 = local_6 + 2;
  piVar5 = (int *)0x0;
  if ((DAT_0078aeac == (undefined4 *)0x0) || (*(char *)(DAT_0078aeac + 0xc) != '\0')) {
    return;
  }
  puStack_1c = &LAB_00458a04;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  DAT_0078aed8 = DAT_0078aeac;
  puStack_28 = &LAB_00458992;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  *(undefined1 *)(DAT_0078aeac + 0xc) = 1;
  *(char *)(DAT_0078aeac + 7) = param_1;
  FUN_004575f0(DAT_0078aeac,DAT_0078aeb4);
  if (DAT_0078aec8 == '\x02') {
    piVar5 = (int *)FUN_00404568(DAT_0078aeac,PTR_PTR_00454b0c);
    (**(code **)(*piVar5 + 0x34))();
    *(bool *)(piVar5 + 0x1b) = piVar5[1] == 0;
  }
  if (DAT_0078aeac[1] == 0) {
LAB_0045880f:
    local_e = DAT_0078aeac[3];
    local_a = DAT_0078aeac[4];
  }
  else {
    cVar2 = FUN_00404544(DAT_0078aeac[1],PTR_PTR_0045583c);
    if (cVar2 == '\0') goto LAB_0045880f;
    local_e = DAT_0078aeac[5];
    local_a = DAT_0078aeac[6];
  }
  cVar2 = FUN_004586c4();
  if (cVar2 != '\0') {
    if ((DAT_0078aec8 == '\x02') && ((char)piVar5[0x1b] != '\0')) {
LAB_0045884e:
      if (param_1 != '\0') {
        cVar2 = '\x01';
        goto LAB_0045885a;
      }
    }
    else if (DAT_0078aec8 != '\0') {
      cVar2 = FUN_00457fe4(1);
      if (cVar2 != '\0') goto LAB_0045884e;
    }
  }
  cVar2 = '\0';
LAB_0045885a:
  if (DAT_0078aec8 == '\x02') {
    if ((cVar2 != '\0') && ((char)piVar5[0x1b] != '\0')) {
      iVar3 = FUN_00471a10(piVar5[0xe]);
      if ((iVar3 != 0) && (*(int *)(iVar3 + 0x220) == piVar5[0xe])) {
        FUN_00475694(iVar3,0);
      }
      FUN_0045b388(DAT_0078aea8,0xb03a,0,DAT_0078aeac);
    }
  }
  else if (DAT_0078aecc == 0) {
    SetCursor(DAT_0078aec0);
  }
  else {
    FUN_0046279c(DAT_0078aecc);
  }
  DAT_0078aea8 = 0;
  DAT_0078aeac = (undefined4 *)0x0;
  if ((DAT_0078aed8 != (undefined4 *)0x0) && (DAT_0078aed8[1] != 0)) {
    uVar4 = 3;
    if (cVar2 == '\0') {
      uVar4 = 4;
      DAT_0078aed8[3] = 0;
      DAT_0078aed8[4] = 0;
      local_e = 0;
      local_a = 0;
    }
    FUN_00457ea8(DAT_0078aed8[2],uVar4,DAT_0078aed8,DAT_0078aed8 + 3,DAT_0078aed8[1]);
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00458999;
  puStack_28 = (undefined1 *)0x458955;
  FUN_004043ac(DAT_0078aed4,uStack_2c,puVar1);
  DAT_0078aed4 = 0;
  if (DAT_0078aed8 != (undefined4 *)0x0) {
    *(undefined1 *)(DAT_0078aed8 + 0xc) = 0;
    puStack_28 = (undefined1 *)local_a;
    uStack_2c = CONCAT31((int3)((uint)local_a >> 8),cVar2);
    (**(code **)*DAT_0078aed8)(DAT_0078aed8,DAT_0078aed8[1],local_e);
  }
  DAT_0078aeac = (undefined4 *)0x0;
  return;
}

