// rea decompile_all
// name: FUN_004c5948
// address: 0x4c5948
// body: available
// range: 0x4c5948-0x4c5b5b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c5972 (push 0x4c5b5c followed by fs-segment stack chaining); handler 0x4c5b5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c5948(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int *piVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_18 = 0;
  puStack_28 = (undefined1 *)0x4c5961;
  local_8 = param_1;
  FUN_0040578c(param_1);
  piVar7 = (int *)(param_4 + -4);
  puStack_2c = &LAB_004c5b5c;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_0055ace0(local_8,&DAT_004c5b6c);
  local_14 = 0;
  if (0 < iVar2) {
    local_c = 1;
    do {
      FUN_0055ac5c(local_c,local_8,&DAT_004c5b6c,&local_18);
      uVar3 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 8));
      iVar4 = FUN_00436d0c(uVar3,local_18);
      uVar3 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 8));
      local_10 = FUN_00436d28(uVar3,&DAT_004c5b94);
      iVar5 = FUN_0055aa54(*piVar7 + 0x24,0);
      if (iVar5 < iVar4) {
        *(undefined4 *)(*piVar7 + 0xc) = *(undefined4 *)(*piVar7 + 0x24);
        if (*(char *)(*piVar7 + 4) == '\0') {
          uVar3 = local_18;
          uVar6 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 8));
          FUN_00436b9c(uVar6,*(undefined4 *)(*piVar7 + 0xc),*(undefined4 *)(*piVar7 + 0x10),uVar3);
        }
        iVar2 = FUN_0043db50(*(undefined4 *)(*piVar7 + 0x44),local_10);
        *(int *)(*piVar7 + 0x44) = iVar2;
        *(int *)(*piVar7 + 0x10) = *(int *)(*piVar7 + 0x10) + iVar2;
        local_14 = FUN_0040559c(local_18);
        if (0 < local_14) {
          FUN_0040583c(&local_8,1,local_14);
        }
        FUN_004c5948(local_8);
        uVar3 = FUN_0043db50(*(undefined4 *)(*piVar7 + 0x40),iVar4,param_4);
        *(undefined4 *)(*piVar7 + 0x40) = uVar3;
        break;
      }
      if (*(int *)(*piVar7 + 0x2c) < *(int *)(*piVar7 + 0xc) + iVar4) {
        *(undefined4 *)(*piVar7 + 0xc) = *(undefined4 *)(*piVar7 + 0x24);
        iVar2 = FUN_0043db50(*(undefined4 *)(*piVar7 + 0x44),local_10);
        *(int *)(*piVar7 + 0x44) = iVar2;
        *(int *)(*piVar7 + 0x10) = *(int *)(*piVar7 + 0x10) + iVar2;
        if (0 < local_14) {
          FUN_0040583c(&local_8,1,local_14);
        }
        FUN_004c5948(local_8);
        break;
      }
      if (*(char *)(*piVar7 + 4) == '\0') {
        uVar3 = local_18;
        uVar6 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 8));
        FUN_00436b9c(uVar6,*(undefined4 *)(*piVar7 + 0xc),*(undefined4 *)(*piVar7 + 0x10),uVar3);
      }
      *(int *)(*piVar7 + 0xc) = iVar4 + *(int *)(*piVar7 + 0xc) + *(int *)(param_4 + -8);
      iVar4 = FUN_0040559c(local_18);
      local_14 = local_14 + iVar4 + 1;
      uVar3 = FUN_0043db50(*(undefined4 *)(*piVar7 + 0x40),*(undefined4 *)(*piVar7 + 0xc));
      *(undefined4 *)(*piVar7 + 0x40) = uVar3;
      uVar3 = FUN_0043db50(*(undefined4 *)(*piVar7 + 0x44),local_10);
      *(undefined4 *)(*piVar7 + 0x44) = uVar3;
      local_c = local_c + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004c5b63;
  puStack_2c = (undefined1 *)0x4c5b53;
  FUN_004052dc(&local_18,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x4c5b5b;
  FUN_004052dc(&local_8);
  return;
}

