// rea decompile_all
// name: FUN_0042e0d4
// address: 0x42e0d4
// body: available
// range: 0x42e0d4-0x42e237 inclusive
// range: 0x42e255-0x42e25e inclusive
// range: 0x42e294-0x42e2a9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e0f3 (push 0x42e2aa followed by fs-segment stack chaining); handler 0x42e2aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e101 (push 0x42e25f followed by fs-segment stack chaining); handler 0x42e25f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e11a (push 0x42e238 followed by fs-segment stack chaining); handler 0x42e238 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042e0d4(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_18;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_30 = &LAB_0042e2aa;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  puStack_3c = &LAB_0042e25f;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  puStack_44 = (undefined1 *)0x42e10f;
  local_8 = param_2;
  FUN_0042ebe4(param_1,&local_c);
  puStack_48 = &LAB_0042e238;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  iVar7 = 1;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_0040559c(local_c);
  local_18 = local_8;
  *(undefined1 *)(param_1 + 0x78) = 1;
  iVar6 = iVar7;
  while( true ) {
    for (; (iVar7 <= iVar3 && (*(char *)(local_c + -1 + iVar7) != '.')); iVar7 = iVar7 + 1) {
    }
    FUN_004057fc(local_c,iVar6,iVar7 - iVar6,param_1 + 0x70);
    if (iVar3 < iVar7) break;
    uVar4 = FUN_004045f8(*local_18);
    puVar5 = (undefined4 *)FUN_004246a4(uVar4,*(undefined4 *)(param_1 + 0x70));
    if (puVar5 == (undefined4 *)0x0) {
      FUN_0042d358(param_1,*(undefined4 *)(param_1 + 0x70));
    }
    piVar8 = (int *)0x0;
    if (**(char **)*puVar5 == '\a') {
      piVar8 = (int *)FUN_004247ec(local_18,puVar5);
    }
    cVar2 = FUN_00404544(piVar8,PTR_PTR_004261f0);
    if (cVar2 == '\0') {
      FUN_0042e0b8();
    }
    iVar7 = iVar7 + 1;
    local_18 = piVar8;
    iVar6 = iVar7;
  }
  uVar4 = FUN_004045f8(*local_18);
  iVar6 = FUN_004246a4(uVar4,*(undefined4 *)(param_1 + 0x70));
  if (iVar6 == 0) {
    *(undefined1 *)(param_1 + 0x78) = 0;
    (**(code **)(*local_18 + 4))(local_18,param_1);
    *(undefined1 *)(param_1 + 0x78) = 1;
    if (*(int *)(param_1 + 0x70) != 0) {
      FUN_0042d358(param_1,*(undefined4 *)(param_1 + 0x70));
    }
  }
  else {
    FUN_0042e45c(param_1,local_18,iVar6);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_4c;
  *in_FS_OFFSET = local_40;
  *in_FS_OFFSET = local_34;
  puStack_2c = &LAB_0042e2b1;
  puStack_30 = (undefined1 *)0x42e2a9;
  FUN_004052dc(&local_c,local_34,puVar1);
  return;
}

