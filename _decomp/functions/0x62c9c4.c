// rea decompile_all
// name: FUN_0062c9c4
// address: 0x62c9c4
// body: available
// range: 0x62c9c4-0x62caf9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62c9fb (push 0x62cafa followed by fs-segment stack chaining); handler 0x62cafa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0062cacc) */

void FUN_0062c9c4(undefined4 param_1,int param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char *pcVar2;
  int iVar3;
  byte bVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  byte bVar8;
  int *piVar9;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_3c [9];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  bVar8 = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  puStack_4c = (undefined1 *)0x62c9e8;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_4c = (undefined1 *)0x62c9f0;
  FUN_0040578c(local_c);
  bVar7 = true;
  puStack_50 = &LAB_0062cafa;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = (undefined1 *)(local_3c + 0xe);
  FUN_004056e8(local_c,&DAT_0062cb10);
  if ((bVar7) || (local_c == 0)) {
    FUN_004077e0(PTR_PTR_00787548,&local_14);
    FUN_00629a0c(local_14);
  }
  bVar4 = *(byte *)((int)param_3 + 1) & 0x3f;
  if (bVar4 == 0) {
    bVar4 = 10;
  }
  pcVar2 = (char *)FUN_0040579c(local_8);
  bVar7 = *pcVar2 == '-';
  if (bVar7) {
    puVar5 = &local_8;
    iVar3 = FUN_0040559c(local_8);
    FUN_004057fc(local_8,2,iVar3 + -1,puVar5);
  }
  pcVar2 = (char *)FUN_0040579c(local_c);
  if (*pcVar2 == '-') {
    bVar7 = !bVar7;
    piVar9 = &local_c;
    iVar3 = FUN_0040559c(local_c);
    FUN_004057fc(local_c,2,iVar3 + -1,piVar9);
  }
  FUN_0062bb2c(local_8,local_c,&local_18);
  FUN_0062a5e8(local_18,bVar4,&local_10);
  FUN_0062a35c(local_10,local_3c);
  puVar1 = puStack_4c;
  puVar5 = local_3c;
  puVar6 = param_3;
  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = *puVar5;
    puVar5 = puVar5 + (uint)bVar8 * -2 + 1;
    puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
  }
  *(undefined2 *)puVar6 = *(undefined2 *)puVar5;
  if (bVar7) {
    *(byte *)((int)param_3 + 1) = *(byte *)((int)param_3 + 1) & 0x3f | 0x80;
  }
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_0062cb01;
  puStack_50 = (undefined1 *)0x62caf9;
  FUN_00405300(&local_18,5,puVar1);
  return;
}

