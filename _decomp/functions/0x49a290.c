// rea decompile_all
// name: FUN_0049a290
// address: 0x49a290
// body: available
// range: 0x49a290-0x49a3f6 inclusive
// range: 0x49a3fe-0x49a413 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x49a2b6 (push 0x49a414 followed by fs-segment stack chaining); handler 0x49a414 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x49a334 (push 0x49a3f7 followed by fs-segment stack chaining); handler 0x49a3f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049a290(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_10;
  undefined1 local_c [8];
  
  puStack_28 = (undefined1 *)0x49a2a8;
  iVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_2c = &LAB_0049a414;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x49a2c1;
  puStack_28 = local_c + 8;
  local_10 = FUN_00459bb4(param_1);
  puStack_34 = (undefined1 *)0x49a2d2;
  iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
  if (-1 < iVar3 + -1) {
    iVar7 = 0;
    do {
      puStack_34 = (undefined1 *)0x49a2ec;
      iVar4 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar7);
      if (*(char *)(iVar4 + 0xd) == '\0') {
        puStack_34 = (undefined1 *)0x49a307;
        iVar4 = FUN_0049564c(iVar4);
        local_10 = local_10 - iVar4;
      }
      else {
        puStack_34 = (undefined1 *)0x49a2fe;
        FUN_00428b94(iVar2,iVar4);
      }
      iVar7 = iVar7 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = puStack_28;
  if (*(int *)(iVar2 + 8) < 1) {
    *in_FS_OFFSET = uStack_30;
    puStack_28 = &LAB_0049a41b;
    puStack_2c = (undefined1 *)0x49a413;
    FUN_004043ac(iVar2,uStack_30,puVar1);
    return;
  }
  puStack_34 = (undefined1 *)0x49a329;
  (**(code **)(**(int **)(param_1 + 0x23c) + 0x20))();
  puStack_38 = &LAB_0049a3f7;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = local_c + 8;
  do {
    iVar3 = *(int *)(iVar2 + 8);
    iVar4 = local_10 % iVar3;
    iVar7 = local_10 / iVar3;
    iVar8 = iVar3 + -1;
    if (-1 < iVar8) {
      do {
        uVar5 = FUN_00428d5c(iVar2,iVar8);
        if (iVar8 == 0) {
          iVar7 = iVar7 + iVar4;
        }
        FUN_00495680(uVar5,iVar7);
        iVar8 = iVar8 + -1;
      } while (iVar8 != -1);
    }
    iVar7 = local_10 / iVar3;
    iVar8 = iVar3 + -1;
    if (-1 < iVar8) {
      do {
        uVar5 = FUN_00428d5c(iVar2,iVar8);
        if (iVar8 == 0) {
          iVar7 = iVar7 + iVar4;
        }
        iVar6 = FUN_0049564c(uVar5);
        if (iVar7 != iVar6) {
          FUN_00428be0(iVar2,iVar8);
          iVar6 = FUN_0049564c(uVar5);
          local_10 = local_10 - iVar6;
        }
        iVar8 = iVar8 + -1;
      } while (iVar8 != -1);
    }
    puVar1 = puStack_34;
  } while ((*(int *)(iVar2 + 8) != 0) && (*(int *)(iVar2 + 8) != iVar3));
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = (undefined1 *)0x49a3fe;
  iVar2 = **(int **)(param_1 + 0x23c);
  puStack_38 = (undefined1 *)0x49a3f6;
  (**(code **)(iVar2 + 0x24))(*(int **)(param_1 + 0x23c),iVar2,puVar1);
  return;
}

