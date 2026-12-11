// rea decompile_all
// name: FUN_0062c860
// address: 0x62c860
// body: available
// range: 0x62c860-0x62c948 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62c891 (push 0x62c949 followed by fs-segment stack chaining); handler 0x62c949 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0062c91b) */

void FUN_0062c860(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  byte bVar7;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34 [9];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  local_10 = 0;
  puStack_44 = (undefined1 *)0x62c87e;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_44 = (undefined1 *)0x62c886;
  FUN_0040578c(local_c);
  puStack_48 = &LAB_0062c949;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)(local_34 + 0xc);
  pcVar2 = (char *)FUN_0040579c(local_8);
  bVar6 = *pcVar2 == '-';
  if (bVar6) {
    puVar4 = &local_8;
    iVar3 = FUN_0040559c(local_8);
    FUN_004057fc(local_8,2,iVar3 + -1,puVar4);
  }
  pcVar2 = (char *)FUN_0040579c(local_c);
  if (*pcVar2 == '-') {
    bVar6 = !bVar6;
    puVar4 = &local_c;
    iVar3 = FUN_0040559c(local_c);
    FUN_004057fc(local_c,2,iVar3 + -1,puVar4);
  }
  FUN_0062b44c(local_8,local_c,&local_10);
  FUN_0062a35c(local_10,local_34);
  puVar1 = puStack_44;
  puVar4 = local_34;
  puVar5 = param_3;
  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + (uint)bVar7 * -2 + 1;
    puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
  }
  *(undefined2 *)puVar5 = *(undefined2 *)puVar4;
  if (bVar6) {
    *(byte *)((int)param_3 + 1) = *(byte *)((int)param_3 + 1) & 0x3f | 0x80;
  }
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_0062c950;
  puStack_48 = (undefined1 *)0x62c948;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

