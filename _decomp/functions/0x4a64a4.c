// rea decompile_all
// name: FUN_004a64a4
// address: 0x4a64a4
// body: available
// range: 0x4a64a4-0x4a66f2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a64d6 (push 0x4a66f3 followed by fs-segment stack chaining); handler 0x4a66f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a64a4(char *param_1,undefined1 *param_2)

{
  char cVar1;
  int *piVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 *puVar9;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_19;
  undefined4 local_18;
  undefined1 local_14 [8];
  int local_c;
  undefined4 local_8;
  
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_18 = 0;
  puStack_3c = (undefined1 *)0x4a64cb;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_40 = &LAB_004a66f3;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = local_14 + 0x10;
  while( true ) {
    cVar1 = *local_8;
    uVar8 = true;
    if ((cVar1 == '-') || (uVar8 = cVar1 == ':', (byte)(cVar1 - 0x30U) < 10)) break;
    iVar4 = FUN_0040559c(local_8);
    uVar8 = iVar4 == 1;
    if (iVar4 < 2) break;
    FUN_0040583c(&local_8,1,1);
  }
  FUN_004057fc(local_8,1,1,&local_20);
  FUN_004056e8(local_20,&DAT_004a670c);
  if ((bool)uVar8) {
    local_19 = 0;
    FUN_0040583c(&local_8,1,1);
  }
  else {
    local_19 = 1;
  }
  while( true ) {
    iVar4 = FUN_0040559c(local_8);
    uVar8 = iVar4 == 1;
    if (iVar4 < 2) break;
    FUN_004057fc(local_8,1,1,&local_24);
    FUN_004056e8(local_24,&DAT_004a6718);
    if (!(bool)uVar8) break;
    FUN_0040583c(&local_8,1,1);
  }
  iVar4 = FUN_0040559c(local_8);
  local_c = iVar4 / 9;
  iVar4 = FUN_0040559c(local_8,iVar4 % 9);
  if (iVar4 % 9 != 0) {
    local_c = local_c + 1;
  }
  FUN_00406a34(param_2 + 4,PTR_DAT_004a5cf0,1,local_c + 1);
  piVar2 = *(int **)(param_2 + 4);
  *piVar2 = local_c;
  piVar2[1] = local_c >> 0x1f;
  iVar4 = local_c + -1;
  if (0 < iVar4) {
    iVar7 = 1;
    do {
      puVar9 = &local_28;
      iVar5 = FUN_0040559c(local_8);
      FUN_004057fc(local_8,iVar5 + -8,9,puVar9);
      iVar6 = FUN_0040d214(local_28);
      iVar5 = *(int *)(param_2 + 4);
      *(int *)(iVar5 + iVar7 * 8) = iVar6;
      *(int *)(iVar5 + 4 + iVar7 * 8) = iVar6 >> 0x1f;
      iVar5 = FUN_0040559c(local_8);
      FUN_0040583c(&local_8,iVar5 + -8,9);
      iVar7 = iVar7 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar7 = FUN_0040d214(local_8);
  iVar4 = *(int *)(param_2 + 4);
  *(int *)(iVar4 + local_c * 8) = iVar7;
  *(int *)(iVar4 + 4 + local_c * 8) = iVar7 >> 0x1f;
  FUN_004052dc(&local_18);
  while (((((*(int **)(param_2 + 4))[1] != 0 || (**(int **)(param_2 + 4) != 1)) ||
          (*(int *)(*(int *)(param_2 + 4) + 0xc) != 0)) ||
         (*(int *)(*(int *)(param_2 + 4) + 8) != 0))) {
    FUN_004a63a4(param_2,local_14);
    FUN_0040d194(&local_2c);
    FUN_004055e8(&local_18,local_2c,local_18);
  }
  FUN_004055e8(&local_18,&DAT_004a6718,local_18);
  FUN_004a671c(param_2);
  FUN_004a7438(local_18,param_2);
  puVar3 = puStack_3c;
  *param_2 = local_19;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004a66fa;
  puStack_40 = (undefined1 *)0x4a66e2;
  FUN_00405300(&local_2c,4,puVar3);
  puStack_40 = (undefined1 *)0x4a66ea;
  FUN_004052dc(&local_18);
  puStack_40 = (undefined1 *)0x4a66f2;
  FUN_004052dc(&local_8);
  return;
}

