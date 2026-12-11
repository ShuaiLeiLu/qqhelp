// rea decompile_all
// name: FUN_00578b8c
// address: 0x578b8c
// body: available
// range: 0x578b8c-0x578cf7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x578c65 (push 0x578cf8 followed by fs-segment stack chaining); handler 0x578cf8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00578b8c(int *param_1,int *param_2)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int *piVar6;
  undefined1 *puVar7;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined1 local_38 [16];
  undefined1 local_28 [16];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_18 = *param_2;
  local_14 = param_2[1];
  local_10 = param_2[2];
  local_c = param_2[3];
  iVar4 = local_10 - local_18;
  iVar5 = local_c - local_14;
  puStack_4c = local_28;
  puStack_50 = (undefined1 *)0x578bbc;
  puStack_48 = (undefined1 *)iVar5;
  FUN_0042742c(0,0,iVar4);
  if (((char)param_1[0x9d] == '\x04') && ((char)param_1[0x99] == '\x03')) {
    puStack_4c = local_38;
    puStack_50 = (undefined1 *)0x578be2;
    puStack_48 = (undefined1 *)iVar5;
    FUN_0042742c(iVar4 * 3,0,iVar4 * 4);
  }
  else if ((*(byte *)(param_1 + 0x9d) < 3) ||
          (((char)param_1[0x99] != '\x02' && ((char)param_1[0x91] == '\0')))) {
    if (1 < *(byte *)(param_1 + 0x9d)) {
      puStack_48 = (undefined1 *)0x578c24;
      cVar1 = (**(code **)(*param_1 + 0x50))();
      if (cVar1 == '\0') {
        puStack_4c = local_38;
        puStack_50 = (undefined1 *)0x578c39;
        puStack_48 = (undefined1 *)iVar5;
        FUN_0042742c(iVar4,0,iVar4 * 2);
        goto LAB_00578c4b;
      }
    }
    puStack_4c = local_38;
    puStack_50 = (undefined1 *)0x578c4b;
    puStack_48 = (undefined1 *)iVar5;
    FUN_0042742c(0,0,iVar4);
  }
  else {
    puStack_4c = local_38;
    puStack_50 = (undefined1 *)0x578c12;
    puStack_48 = (undefined1 *)iVar5;
    FUN_0042742c(iVar4 * 2,0,iVar4 * 3);
  }
LAB_00578c4b:
  puStack_48 = (undefined1 *)0x578c57;
  local_8 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_4c = &LAB_00578cf8;
  puStack_50 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_50;
  puStack_48 = local_28 + 0x24;
  (**(code **)(*local_8 + 0x40))(local_8,iVar4);
  (**(code **)(*local_8 + 0x34))(local_8,iVar5);
  iVar4 = FUN_0043b8dc(local_8);
  FUN_0043652c(*(undefined4 *)(iVar4 + 0x14),param_1[0x1c]);
  piVar6 = &local_18;
  uVar2 = FUN_0043b8dc(local_8);
  FUN_0043679c(uVar2,local_28,param_1[0x82],piVar6);
  puVar7 = local_38;
  iVar4 = param_1[0x9a];
  uVar2 = FUN_0043bab4(iVar4);
  uVar3 = FUN_0043b8dc(local_8);
  FUN_0057183c(uVar3,iVar4,local_28,uVar2,puVar7);
  FUN_00436824(param_1[0x82],local_18,local_14,local_8);
  puVar7 = puStack_50;
  *in_FS_OFFSET = uVar2;
  puStack_50 = &LAB_00578cff;
  FUN_004043ac(local_8,uVar2,puVar7);
  return;
}

