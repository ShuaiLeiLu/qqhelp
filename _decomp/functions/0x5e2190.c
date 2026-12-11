// rea decompile_all
// name: FUN_005e2190
// address: 0x5e2190
// body: available
// range: 0x5e2190-0x5e2602 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e21b2 (push 0x5e2625 followed by fs-segment stack chaining); handler 0x5e2625 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e21d5 (push 0x5e2603 followed by fs-segment stack chaining); handler 0x5e2603 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e2190(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  int iStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 5;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_005e2625;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_2c = (undefined1 *)0x5e21c7;
  local_8 = FUN_005c37c0(PTR_PTR_005c36ac,1,*(undefined4 *)(param_2 + 0xcc));
  local_30 = &LAB_005e2603;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_0040559c(*(undefined4 *)(local_8 + 0x20));
  if (0 < iVar3) {
    FUN_00405330(param_2 + 0xac,*(undefined4 *)(local_8 + 0x20));
    FUN_00405330(param_2 + 0xa0,*(undefined4 *)(local_8 + 0x24));
  }
  FUN_00405330(*(int *)(param_1 + 0x13c) + 0x20,*(undefined4 *)(param_2 + 0xac));
  FUN_00405330(*(int *)(param_1 + 0x13c) + 0x24,*(undefined4 *)(param_2 + 0xa0));
  FUN_005bd578(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 0x14),*(undefined4 *)(local_8 + 0x14),
               &DAT_005e263c);
  FUN_00405330(*(int *)(param_1 + 0x13c) + 0x14,local_10);
  FUN_00405330(*(int *)(param_1 + 0x13c) + 4,*(undefined4 *)(local_8 + 4));
  FUN_00405330(*(int *)(param_1 + 0x13c) + 0x28,*(undefined4 *)(local_8 + 0x28));
  iVar3 = FUN_0040559c(*(undefined4 *)(local_8 + 0x18));
  if (0 < iVar3) {
    FUN_00405330(*(int *)(param_1 + 0x13c) + 0x18,*(undefined4 *)(local_8 + 0x18));
  }
  iVar3 = FUN_0040559c(*(undefined4 *)(local_8 + 8));
  if (iVar3 < 1) {
    cVar2 = FUN_0059a348(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 8),s_https_005e2648);
    if (cVar2 == '\0') {
      FUN_00405330(*(int *)(param_1 + 0x13c) + 8,&DAT_005e2658);
    }
    else {
      FUN_00405330(*(int *)(param_1 + 0x13c) + 8,s_https_005e2648);
    }
  }
  else {
    FUN_00405330(*(int *)(param_1 + 0x13c) + 8,*(undefined4 *)(local_8 + 8));
  }
  iVar3 = FUN_0040559c(*(undefined4 *)(local_8 + 0x10));
  if (iVar3 < 1) {
    cVar2 = FUN_0059a348(*(undefined4 *)(local_8 + 8),&DAT_005e2658);
    if (cVar2 == '\0') {
      cVar2 = FUN_0059a348(*(undefined4 *)(local_8 + 8),s_https_005e2648);
      if (cVar2 == '\0') {
        iVar3 = FUN_0040559c(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 0x10));
        if (iVar3 == 0) {
          FUN_004077e0(PTR_PTR_00787438,(int)register0x00000010 + -0x1c);
          FUN_00594e4c(PTR_PTR_005e0218,1,unaff_EDI);
          FUN_00404c50();
        }
      }
      else {
        FUN_0040d0a8(0x1bb,(int)register0x00000010 + -0x18);
        FUN_00405330(*(int *)(param_1 + 0x13c) + 0x10,unaff_ESI);
      }
    }
    else {
      FUN_0040d0a8(0x50,(int)register0x00000010 + -0x14);
      FUN_00405330(*(int *)(param_1 + 0x13c) + 0x10,unaff_EBX);
    }
  }
  else {
    FUN_00405330(*(int *)(param_1 + 0x13c) + 0x10,*(undefined4 *)(local_8 + 0x10));
  }
  cVar2 = FUN_0059a348(*(undefined4 *)(param_2 + 0xd0),s_OPTIONS_005e2668);
  if (cVar2 == '\0') {
    cVar2 = FUN_0059a348(*(undefined4 *)(param_2 + 0xc4),s_OPTIONS_005e2668);
    if (cVar2 != '\0') goto LAB_005e23fb;
LAB_005e2422:
    FUN_005c4154(*(undefined4 *)(param_1 + 0x13c),&local_20);
    FUN_00405330(param_2 + 0xcc,local_20);
  }
  else {
LAB_005e23fb:
    cVar2 = FUN_0059a348(*(undefined4 *)(local_8 + 4),&DAT_005e2678);
    if (cVar2 == '\0') goto LAB_005e2422;
    FUN_00405330(param_2 + 0xcc,*(undefined4 *)(local_8 + 4));
  }
  uVar5 = *(undefined1 *)(local_8 + 0x2c);
  *(undefined1 *)(param_2 + 0xd9) = uVar5;
  *(undefined1 *)(*(int *)(param_1 + 0x13c) + 0x2c) = uVar5;
  uVar4 = FUN_0059766c(*(undefined4 *)(param_2 + 0xd0),&PTR_s_TRACE_007828fc,4,0);
  if (uVar4 < 0x80000000) {
LAB_005e2487:
    if (*(char *)(param_1 + 300) != '\x01') {
      FUN_004077e0(PTR_PTR_0078651c,&local_24);
      FUN_00594e4c(PTR_PTR_00594a40,1,local_24);
      FUN_00404c50();
    }
  }
  else {
    iVar3 = FUN_0059766c(*(undefined4 *)(param_2 + 0xc4),&PTR_s_TRACE_007828fc,4,0);
    if (-1 < iVar3) goto LAB_005e2487;
  }
  if (*(undefined4 **)(param_2 + 0xd4) == (undefined4 *)0x0) {
    iVar3 = FUN_0059766c(*(undefined4 *)(param_2 + 0xd0),&PTR_DAT_00782910,1,0);
    if (iVar3 < 0) {
      FUN_005ca868(param_2);
    }
    else {
      FUN_005ca868(param_2);
    }
  }
  else {
    (**(code **)**(undefined4 **)(param_2 + 0xd4))();
    FUN_005ca868(param_2);
  }
  if (*(char *)(*(int *)(param_1 + 0x13c) + 0x2c) == '\x01') {
    FUN_00597fa0(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 0x18),&local_28);
    if (local_28 == 0) goto LAB_005e253d;
    FUN_0040565c(&local_c,3);
  }
  else {
LAB_005e253d:
    FUN_00405374(&local_c,*(undefined4 *)(*(int *)(param_1 + 0x13c) + 0x18));
  }
  cVar2 = FUN_0059a348(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 8),&DAT_005e2658);
  uVar5 = cVar2 == '\0';
  if ((bool)uVar5) {
LAB_005e2585:
    cVar2 = FUN_0059a348(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 8),s_https_005e2648);
    uVar5 = cVar2 == '\0';
    if (!(bool)uVar5) {
      FUN_0040d0a8(0x1bb,&local_30);
      FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 0x10),local_30);
      if ((bool)uVar5) goto LAB_005e25bc;
    }
    FUN_0040565c(param_2 + 0xb0,3);
  }
  else {
    FUN_0040d0a8(0x50,&local_2c);
    FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x13c) + 0x10),local_2c);
    if (!(bool)uVar5) goto LAB_005e2585;
LAB_005e25bc:
    FUN_00405330(param_2 + 0xb0,local_c);
  }
  puVar1 = local_30;
  *in_FS_OFFSET = (int)&local_10;
  local_30 = &LAB_005e260a;
  iStack_34 = 0x5e2602;
  FUN_00414340(&local_8,&local_10,puVar1);
  return;
}

